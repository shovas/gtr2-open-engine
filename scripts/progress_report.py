#!/usr/bin/env python3
"""Validate and render the Open-GTR2 structured progress snapshot."""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path
from typing import Any


ROOT = Path(__file__).resolve().parents[1]
LEDGER_PATH = ROOT / "progress" / "ledger.json"
SCOPES = ("all", "goal", "scenarios", "gates", "milestones", "capabilities", "coverage", "tasks")
GATE_STATUSES = {"met", "not_met", "external_blocked", "review_required"}
MILESTONE_STATUSES = {"met", "not_met", "blocked", "review_required"}
CAPABILITY_STATUSES = {"V-O", "V-I", "INH", "INH/PART", "PART", "MISS", "BLK"}
TASK_STATUSES = {"planned", "in_progress", "blocked", "completed", "deferred"}
SCENARIO_STAGES = {
    "not_assessed", "missing", "inherited_unverified", "implemented", "component_verified",
    "port_verified", "player_flow_verified", "original_compared", "accepted",
    "blocked", "external_blocked", "deferred",
}
SCENARIO_PARITY = {"untested", "match", "partial", "mismatch", "unresolved", "not_applicable"}
SCENARIO_SCOPE = {"required", "conditional", "not_defined", "out_of_scope"}


def _fail(errors: list[str], where: str, message: str) -> None:
    errors.append(f"{where}: {message}")


def _validate_records(
    records: Any,
    *,
    name: str,
    statuses: set[str],
    status_key: str,
    errors: list[str],
) -> None:
    if not isinstance(records, list):
        _fail(errors, name, "must be a list")
        return
    ids: set[str] = set()
    for index, item in enumerate(records):
        where = f"{name}[{index}]"
        if not isinstance(item, dict):
            _fail(errors, where, "must be an object")
            continue
        item_id = item.get("id")
        if not isinstance(item_id, str) or not item_id.strip():
            _fail(errors, where, "requires a non-empty string id")
        elif item_id in ids:
            _fail(errors, where, f"duplicate id {item_id!r}")
        else:
            ids.add(item_id)
        if not isinstance(item.get("label"), str) or not item["label"].strip():
            _fail(errors, where, "requires a non-empty string label")
        status = item.get(status_key)
        if not isinstance(status, str) or status not in statuses:
            _fail(errors, where, f"{status_key} must be one of {sorted(statuses)}")
        evidence = item.get("evidence")
        completed = status in {"met", "completed"}
        if completed and (not isinstance(evidence, list) or not evidence):
            _fail(errors, where, "completed records require at least one evidence reference")
        if evidence is not None:
            if not isinstance(evidence, list) or any(not isinstance(ref, str) for ref in evidence):
                _fail(errors, where, "evidence must be a list of strings")


def validate(data: Any) -> list[str]:
    errors: list[str] = []
    if not isinstance(data, dict):
        return ["ledger root must be an object"]
    if data.get("schema_version") != 2:
        _fail(errors, "schema_version", "must be 2")
    if not isinstance(data.get("goal"), str) or not data["goal"].strip():
        _fail(errors, "goal", "must be a non-empty string")
    _validate_records(data.get("gates"), name="gates", statuses=GATE_STATUSES,
                      status_key="status", errors=errors)
    _validate_records(data.get("milestones"), name="milestones", statuses=MILESTONE_STATUSES,
                      status_key="status", errors=errors)
    _validate_records(data.get("capabilities"), name="capabilities", statuses=CAPABILITY_STATUSES,
                      status_key="classification", errors=errors)
    _validate_records(data.get("active_tasks"), name="active_tasks", statuses=TASK_STATUSES,
                      status_key="status", errors=errors)

    areas = data.get("goal_areas")
    area_ids: set[str] = set()
    if not isinstance(areas, list):
        _fail(errors, "goal_areas", "must be a list")
    else:
        for index, area in enumerate(areas):
            where = f"goal_areas[{index}]"
            if not isinstance(area, dict):
                _fail(errors, where, "must be an object")
                continue
            area_id = area.get("id")
            if not isinstance(area_id, str) or not area_id:
                _fail(errors, where, "requires a non-empty string id")
            elif area_id in area_ids:
                _fail(errors, where, f"duplicate id {area_id!r}")
            else:
                area_ids.add(area_id)
            for field in ("label", "question", "scope_note"):
                if not isinstance(area.get(field), str) or not area[field].strip():
                    _fail(errors, where, f"requires a non-empty string {field}")
            if not isinstance(area.get("inventory_status"), str) or area.get("inventory_status") not in {"initial", "partial", "bounded"}:
                _fail(errors, where, "inventory_status must be initial, partial, or bounded")
            if not isinstance(area.get("capability_ids"), list):
                _fail(errors, where, "capability_ids must be a list")

    capability_ids: set[str] = set()
    for index, capability in enumerate(data.get("capabilities", [])):
        if isinstance(capability, dict):
            capability_id = capability.get("id")
            if isinstance(capability_id, str):
                capability_ids.add(capability_id)
            area_id = capability.get("area_id")
            if not isinstance(area_id, str) or area_id not in area_ids:
                _fail(errors, f"capabilities[{index}]", "area_id must refer to a known goal area")
    if isinstance(areas, list):
        assigned: list[str] = []
        for index, area in enumerate(areas):
            if not isinstance(area, dict) or not isinstance(area.get("capability_ids"), list):
                continue
            for capability_id in area["capability_ids"]:
                if not isinstance(capability_id, str) or capability_id not in capability_ids:
                    _fail(errors, f"goal_areas[{index}]", f"unknown capability id {capability_id!r}")
                else:
                    assigned.append(capability_id)
        if len(assigned) != len(set(assigned)):
            _fail(errors, "goal_areas", "a capability may belong to only one primary area")
        if set(assigned) != capability_ids:
            _fail(errors, "goal_areas", "every capability must belong to exactly one primary area")

    scenarios = data.get("goal_scenarios")
    scenario_ids: set[str] = set()
    coverage_records = data.get("coverage", [])
    coverage_ids = {
        item.get("id") for item in data.get("coverage", [])
        if isinstance(item, dict) and isinstance(item.get("id"), str)
    } if isinstance(coverage_records, list) else set()
    if not isinstance(scenarios, list):
        _fail(errors, "goal_scenarios", "must be a list")
    else:
        for index, scenario in enumerate(scenarios):
            where = f"goal_scenarios[{index}]"
            if not isinstance(scenario, dict):
                _fail(errors, where, "must be an object")
                continue
            scenario_id = scenario.get("id")
            if not isinstance(scenario_id, str) or not scenario_id:
                _fail(errors, where, "requires a non-empty string id")
            elif scenario_id in scenario_ids:
                _fail(errors, where, f"duplicate id {scenario_id!r}")
            else:
                scenario_ids.add(scenario_id)
            if not isinstance(scenario.get("area_id"), str) or scenario.get("area_id") not in area_ids:
                _fail(errors, where, "area_id must refer to a known goal area")
            if not isinstance(scenario.get("label"), str) or not scenario["label"].strip():
                _fail(errors, where, "requires a non-empty string label")
            if not isinstance(scenario.get("stage"), str) or scenario.get("stage") not in SCENARIO_STAGES:
                _fail(errors, where, f"stage must be one of {sorted(SCENARIO_STAGES)}")
            if not isinstance(scenario.get("parity"), str) or scenario.get("parity") not in SCENARIO_PARITY:
                _fail(errors, where, f"parity must be one of {sorted(SCENARIO_PARITY)}")
            if not isinstance(scenario.get("scope"), str) or scenario.get("scope") not in SCENARIO_SCOPE:
                _fail(errors, where, f"scope must be one of {sorted(SCENARIO_SCOPE)}")
            evidence = scenario.get("evidence")
            if evidence is not None and (not isinstance(evidence, list) or any(not isinstance(ref, str) for ref in evidence)):
                _fail(errors, where, "evidence must be a list of strings")
            if isinstance(scenario.get("scope"), str) and scenario.get("scope") in {"required", "conditional"} and isinstance(scenario.get("stage"), str) and scenario.get("stage") in {"component_verified", "accepted", "port_verified", "player_flow_verified", "original_compared"}:
                if not isinstance(evidence, list) or not evidence:
                    _fail(errors, where, "verified scenarios require evidence references")
            coverage_id = scenario.get("coverage_id")
            if coverage_id is not None and (not isinstance(coverage_id, str) or coverage_id not in coverage_ids):
                _fail(errors, where, "coverage_id must refer to a known coverage set")
            if not isinstance(scenario.get("note"), str) or not scenario["note"].strip():
                _fail(errors, where, "requires a non-empty scope/evidence note")

    capabilities = data.get("capabilities", [])
    coverage = data.get("coverage")
    if not isinstance(coverage, list):
        _fail(errors, "coverage", "must be a list")
    else:
        seen: set[str] = set()
        for index, item in enumerate(coverage):
            where = f"coverage[{index}]"
            if not isinstance(item, dict):
                _fail(errors, where, "must be an object")
                continue
            item_id = item.get("id")
            if not isinstance(item_id, str) or not item_id:
                _fail(errors, where, "requires a non-empty string id")
            elif item_id in seen:
                _fail(errors, where, f"duplicate id {item_id!r}")
            else:
                seen.add(item_id)
            if not isinstance(item.get("capability_id"), str) or item.get("capability_id") not in capability_ids:
                _fail(errors, where, "capability_id must refer to a known capability")
            if not isinstance(item.get("area_id"), str) or item.get("area_id") not in area_ids:
                _fail(errors, where, "area_id must refer to a known goal area")
            done, total = item.get("completed"), item.get("total")
            if not isinstance(done, int) or isinstance(done, bool) or not isinstance(total, int) or isinstance(total, bool):
                _fail(errors, where, "completed and total must be integers")
            elif total <= 0 or done < 0 or done > total:
                _fail(errors, where, "requires 0 <= completed <= total and total > 0")
            if not isinstance(item.get("label"), str) or not item["label"].strip():
                _fail(errors, where, "requires a non-empty string label")
            evidence = item.get("evidence")
            if not isinstance(evidence, list) or not evidence:
                _fail(errors, where, "requires at least one evidence reference")
    return errors


def _git(*args: str) -> str:
    result = subprocess.run(
        ["git", *args], cwd=ROOT, text=True, stdout=subprocess.PIPE,
        stderr=subprocess.DEVNULL, check=False,
    )
    if result.returncode:
        return "unknown"
    return result.stdout.strip()


def _evidence_path(ref: str) -> Path:
    relative = ref.split("#", 1)[0]
    path = (ROOT / relative).resolve()
    return path if path == ROOT or ROOT in path.parents else ROOT / "__missing_evidence_path__"


def evidence_issues(data: dict[str, Any]) -> list[str]:
    issues: list[str] = []
    collections = ("gates", "milestones", "active_tasks", "coverage", "goal_scenarios")
    for collection in collections:
        for item in data.get(collection, []):
            if not isinstance(item, dict):
                continue
            for ref in item.get("evidence", []):
                path = _evidence_path(ref)
                if not path.exists():
                    issues.append(f"{item.get('id', collection)}: missing evidence path {ref}")
    return issues


def _count_status(records: list[dict[str, Any]], key: str, status: str) -> int:
    return sum(1 for item in records if item.get(key) == status)


def build_report(data: dict[str, Any]) -> dict[str, Any]:
    gates = data["gates"]
    milestones = data["milestones"]
    capabilities = data["capabilities"]
    tasks = data["active_tasks"]
    classifications: dict[str, int] = {}
    for item in capabilities:
        classification = item["classification"]
        classifications[classification] = classifications.get(classification, 0) + 1
    coverage = []
    for item in data["coverage"]:
        coverage.append({
            "id": item["id"],
            "label": item["label"],
            "area_id": item.get("area_id"),
            "completed": item["completed"],
            "total": item["total"],
            "percent": round(100 * item["completed"] / item["total"], 1),
        })
    areas = []
    for area in data["goal_areas"]:
        area_capabilities = [item for item in capabilities if item["id"] in area["capability_ids"]]
        area_scenarios = [item for item in data["goal_scenarios"] if item["area_id"] == area["id"]]
        reportable_scenarios = [item for item in area_scenarios if item["scope"] in {"required", "conditional"}]
        component_counts: dict[str, int] = {}
        for item in area_capabilities:
            component_counts[item["classification"]] = component_counts.get(item["classification"], 0) + 1
        stage_counts: dict[str, int] = {}
        parity_counts: dict[str, int] = {}
        for item in reportable_scenarios:
            stage_counts[item["stage"]] = stage_counts.get(item["stage"], 0) + 1
            parity_counts[item["parity"]] = parity_counts.get(item["parity"], 0) + 1
        areas.append({
            "id": area["id"],
            "label": area["label"],
            "question": area["question"],
            "inventory_status": area["inventory_status"],
            "scope_note": area["scope_note"],
            "components": {
                "total": len(area_capabilities),
                "classifications": dict(sorted(component_counts.items())),
                "ids": area["capability_ids"],
            },
            "scenarios": {
                "tracked": len(area_scenarios),
                "in_scope": len(reportable_scenarios),
                "required": sum(1 for item in area_scenarios if item["scope"] == "required"),
                "conditional": sum(1 for item in area_scenarios if item["scope"] == "conditional"),
                "not_defined": sum(1 for item in area_scenarios if item["scope"] == "not_defined"),
                "out_of_scope": sum(1 for item in area_scenarios if item["scope"] == "out_of_scope"),
                "stages": dict(sorted(stage_counts.items())),
                "parity": dict(sorted(parity_counts.items())),
                "ids": [item["id"] for item in area_scenarios],
            },
            "coverage": [item for item in coverage if item["area_id"] == area["id"]],
        })
    return {
        "goal": data["goal"],
        "revision": _git("rev-parse", "--short", "HEAD"),
        "working_tree": "clean" if not _git("status", "--porcelain") else "dirty",
        "goal_areas": areas,
        "goal_scenarios": data["goal_scenarios"],
        "gates": {
            "met": _count_status(gates, "status", "met"),
            "total": len(gates),
            "external_blocked": _count_status(gates, "status", "external_blocked"),
            "review_required": _count_status(gates, "status", "review_required"),
            "items": gates,
        },
        "milestones": {
            "met": _count_status(milestones, "status", "met"),
            "total": len(milestones),
            "review_required": _count_status(milestones, "status", "review_required"),
            "items": milestones,
        },
        "capabilities": {
            "total": len(capabilities),
            "classifications": dict(sorted(classifications.items())),
            "items": capabilities,
        },
        "coverage": coverage,
        "active_tasks": {
            "total": len(tasks),
            "statuses": {
                status: _count_status(tasks, "status", status)
                for status in sorted(TASK_STATUSES)
                if _count_status(tasks, "status", status)
            },
            "items": tasks,
        },
        "project_completion_percent": None,
    }


def select_scope(report: dict[str, Any], scope: str) -> dict[str, Any]:
    if scope == "all":
        return report
    selected = {
        "goal": report["goal"],
        "revision": report["revision"],
        "working_tree": report["working_tree"],
        "scope": scope,
        "project_completion_percent": None,
    }
    if scope == "goal":
        selected["goal_areas"] = report["goal_areas"]
    elif scope == "scenarios":
        selected["goal_scenarios"] = report["goal_scenarios"]
    elif scope in {"gates", "milestones", "capabilities", "coverage"}:
        selected[scope] = report[scope]
    elif scope == "tasks":
        selected["active_tasks"] = report["active_tasks"]
    return selected


def render_text(report: dict[str, Any], scope: str) -> str:
    lines = [
        "Open-GTR2 progress report",
        f"Revision: {report['revision']} (working tree {report['working_tree']})",
        "Goal: complete open-source 64-bit drop-in replacement engine for GTR2.",
        "No aggregate project-completion percentage is defined.",
        "Gate statuses reflect the last recorded verdict; evidence revisions are shown per gate.",
    ]
    if scope in ("all", "goal"):
        lines.extend(["", "Goal-oriented breakdown:",
                      "  Areas summarize currently tracked outcomes, not the whole project scope.",
                      "  Scenario counts are inventory counts, not completion fractions; area inventories are not yet closed."])
        for area in report["goal_areas"]:
            scenarios = area["scenarios"]
            components = area["components"]
            stage_summary = ", ".join(f"{key}={value}" for key, value in scenarios["stages"].items()) or "none assessed"
            parity_summary = ", ".join(f"{key}={value}" for key, value in scenarios["parity"].items()) or "none assessed"
            component_summary = ", ".join(f"{key}={value}" for key, value in components["classifications"].items()) or "none"
            lines.append(f"  {area['label']} [{area['inventory_status']} scope]")
            lines.append(f"    tracked outcomes: {scenarios['tracked']} (required={scenarios['required']}, conditional={scenarios['conditional']})")
            lines.append(f"    evidence stages: {stage_summary}")
            lines.append(f"    parity outcomes: {parity_summary}; capability footing: {component_summary}")
            for metric in area["coverage"]:
                lines.append(f"    {metric['label']}: {metric['completed']}/{metric['total']} ({metric['percent']:.1f}%)")
            if scenarios["not_defined"]:
                lines.append(f"    denominator not defined for {scenarios['not_defined']} tracked outcome(s)")
            if scenarios["out_of_scope"]:
                lines.append(f"    architecture/out-of-scope cases: {scenarios['out_of_scope']}")
            lines.append(f"    scope note: {area['scope_note']}")
    if scope == "scenarios":
        lines.extend(["", "Tracked goal outcomes:"])
        area_labels = {item["id"]: item["label"] for item in report["goal_areas"]}
        for item in report["goal_scenarios"]:
            lines.append(f"  {area_labels.get(item['area_id'], item['area_id'])}: [{item['stage']} / parity {item['parity']} / {item['scope']}] {item['label']}")
            lines.append(f"    {item['note']}")
    if scope in ("all", "gates"):
        gates = report["gates"]
        lines.extend(["", f"Acceptance gates: {gates['met']}/{gates['total']} met"])
        if gates["external_blocked"]:
            lines.append(f"External/manual blockers: {gates['external_blocked']}")
        if gates["review_required"]:
            lines.append(f"Needs evidence review: {gates['review_required']}")
        for item in gates["items"]:
            evidence_revision = item.get("evidence_revision")
            evidence_note = f" [evidence {evidence_revision}]" if evidence_revision else ""
            lines.append(f"  {item['status']:>16}  {item['label']}{evidence_note}")
    if scope in ("all", "milestones"):
        milestones = report["milestones"]
        lines.extend(["", f"Foundational milestones: {milestones['met']}/{milestones['total']} met"])
        for item in milestones["items"]:
            lines.append(f"  {item['status']:>16}  {item['id']}: {item['label']}")
    if scope in ("all", "capabilities"):
        caps = report["capabilities"]
        lines.extend(["", f"Capability inventory: {caps['total']} components"])
        for classification, count in caps["classifications"].items():
            lines.append(f"  {classification:>8}: {count}")
    if scope in ("all", "coverage"):
        lines.extend(["", "Bounded coverage:"])
        for item in report["coverage"]:
            lines.append(f"  {item['label']}: {item['completed']}/{item['total']} ({item['percent']:.1f}%)")
    if scope in ("all", "tasks"):
        tasks = report["active_tasks"]
        lines.extend(["", f"Current task queue: {tasks['total']} items"])
        if tasks["statuses"]:
            lines.append("  " + ", ".join(f"{key}={value}" for key, value in tasks["statuses"].items()))
        for item in tasks["items"]:
            lines.append(f"  {item['status']:>16}  {item['label']}")
    if report["working_tree"] == "dirty":
        lines.extend(["", "Note: uncommitted changes are present; they do not change tracked statuses by themselves."])
    return "\n".join(lines)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--scope", choices=SCOPES, default="all")
    parser.add_argument("--format", choices=("text", "json"), default="text")
    args = parser.parse_args()
    try:
        data = json.loads(LEDGER_PATH.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"error: cannot read {LEDGER_PATH.relative_to(ROOT)}: {exc}", file=sys.stderr)
        return 2
    errors = validate(data)
    if errors:
        print("Progress ledger is invalid:", file=sys.stderr)
        for error in errors:
            print(f"  - {error}", file=sys.stderr)
        return 2
    missing = evidence_issues(data)
    if missing:
        print("Progress ledger evidence references are invalid:", file=sys.stderr)
        for error in missing:
            print(f"  - {error}", file=sys.stderr)
        return 2
    report = build_report(data)
    if args.format == "json":
        print(json.dumps(select_scope(report, args.scope), indent=2, ensure_ascii=False))
    else:
        print(render_text(report, args.scope))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
