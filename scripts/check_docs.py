#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0

"""Doc/repo sanity checks.

Modes:
  quick  (<=60s target): required files + local markdown link targets.
  normal (<=5min target): quick + key consistency checks.
  full   (unrestricted):  normal + knowledge/index freshness hints and broader scans.

Applies nice/ionice defaults to itself (best-effort).
"""
from __future__ import annotations

import argparse
import os
import re
import resource
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
REQUIRED = [
    "README.md", "AGENTS.md", "CHANGES.md", "FEATURES.md", "CAPABILITIES.md", "DEPENDENCIES.md",
    "LICENSE", "NOTICE", ".gitignore", ".githooks/pre-push",
    "docs/OPEN_RFACTOR.md", "docs/AGENTSHARE.md", "docs/ISIMOTOR.md",
    "knowledge/INDEX.md", "knowledge/SUMMARY.md", "knowledge/SOURCES.md", "knowledge/CHANGELOG.md",
]
LINK_RE = re.compile(r"\[[^\]]+\]\(([^)]+)\)")

# The knowledge rules in AGENTS.md: "Keep AGENTS <=12 KiB, master indexes <=16 KiB". Enforced
# here (W6) because AGENTS.md sat one byte under its limit with nothing checking it.
# Size rules (user, 2026-12-15): ALL SOFT - warn only, never fail. AGENTS.md target 8 KiB,
# the knowledge master indexes target 16 KiB. Discoverability and detail outrank size; the
# hard tier below is kept empty for any future rule the user makes hard again.
SOFT_SIZE_LIMITS = [
    ("AGENTS.md", 8 * 1024),
    ("knowledge/INDEX.md", 16 * 1024),
    ("knowledge/SOURCES.md", 16 * 1024),
    ("knowledge/SUMMARY.md", 16 * 1024),
]
SIZE_LIMITS: list[tuple[str, int]] = []  # no hard tiers as of 2026-12-15


def check_sizes() -> list[str]:
    errs = []
    for rel, limit in SOFT_SIZE_LIMITS:
        p = ROOT / rel
        if p.is_file():
            n = p.stat().st_size
            if n > limit:
                print(f"size target (soft, warn only): {rel} is {n} bytes > {limit} bytes target")
    for rel, limit in SIZE_LIMITS:
        p = ROOT / rel
        if p.is_file():
            n = p.stat().st_size
            if n > limit:
                errs.append(f"size limit: {rel} is {n} bytes > {limit} bytes (hard rule)")
    return errs


def physical_cores() -> int:
    # Default to physical cores (no arbitrary max). Fallback to logical count.
    try:
        out = subprocess.check_output(["lscpu", "-p=CPU,CORE,SOCKET"], text=True)
        cores = set()
        for line in out.splitlines():
            if not line or line.startswith("#"):
                continue
            parts = line.split(",")
            if len(parts) >= 3:
                cores.add((parts[2], parts[1]))
        if cores:
            return len(cores)
    except Exception:
        pass
    try:
        out = subprocess.check_output(["nproc", "--all"], text=True).strip()
        n = int(out)
        if n > 0:
            return n
    except Exception:
        pass
    return os.cpu_count() or 1


def apply_priority(nice: int, ionice: int) -> list[str]:
    notes = []
    try:
        os.nice(nice)
        notes.append(f"nice={nice}")
    except Exception as e:
        notes.append(f"nice-unavailable:{e}")
    try:
        # ionice: class 3 (idle), level
        r = subprocess.run(["ionice", "-c", "3", "-n", str(ionice), "-p", str(os.getpid())],
                           capture_output=True, text=True)
        if r.returncode == 0:
            notes.append(f"ionice=idle/{ionice}")
        else:
            notes.append(f"ionice-unavailable:{r.stderr.strip() or r.returncode}")
    except Exception as e:
        notes.append(f"ionice-unavailable:{e}")
    return notes


class RateLogger:
    def __init__(self, interval: float = 1.0):
        self.interval = interval
        self._last = 0.0

    def log(self, msg: str, force: bool = False) -> None:
        now = time.monotonic()
        if force or (now - self._last) >= self.interval:
            print(msg, flush=True)
            self._last = now


def md_files() -> list[Path]:
    skip = {".git", "dist", "build"}
    return sorted(p for p in ROOT.rglob("*.md") if not (set(p.parts) & skip))


def check_required() -> list[str]:
    errs = []
    for rel in REQUIRED:
        if not (ROOT / rel).exists():
            errs.append(f"missing required file: {rel}")
    return errs


def looks_like_path(link: str) -> bool:
    # Heuristic: only validate links that look like repo-relative file paths.
    if link.startswith(("/", "\\")):
        return False
    if " " in link:
        return False
    if not link.isascii():
        return False
    if re.search(r"[()\[\]{}<>|*'`]", link):
        return False
    # require path-like shape: has slash or a known filename extension
    if "/" in link or re.search(r"\.(md|txt|html|png|jpg|jpeg|gif|svg|pdf|ps1|py|sh|c|h|cmake|yml|yaml|json|toml|ini|cfg|rst|csv)$", link, re.I):
        # avoid math-like tokens such as a/b
        if "/" in link and not re.search(r"\.[A-Za-z0-9]+($|#)", link) and not link.endswith("/"):
            # could be a dir link; allow only if it looks like a simple relative path segment
            if not re.fullmatch(r"[A-Za-z0-9_./+-]+", link):
                return False
        return True
    return False


def check_links_in_file(path: Path) -> list[str]:
    errs = []
    text = path.read_text(encoding="utf-8", errors="replace")
    for m in LINK_RE.finditer(text):
        link = m.group(1).strip()
        if not link or link.startswith(("http://", "https://", "mailto:", "#")):
            continue
        link = link.split("#", 1)[0]
        if not link:
            continue
        if not looks_like_path(link):
            continue
        target = (path.parent / link).resolve()
        if not target.exists():
            errs.append(f"{path.relative_to(ROOT)}: broken link -> {link}")
    return errs


def check_links(jobs: int, logger: RateLogger) -> list[str]:
    files = md_files()
    errs: list[str] = []
    done = 0
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as ex:
        futs = {ex.submit(check_links_in_file, p): p for p in files}
        for fut in as_completed(futs):
            errs.extend(fut.result())
            done += 1
            logger.log(f"[check] links {done}/{len(files)} files")
    logger.log(f"[check] links {done}/{len(files)} files", force=True)
    return errs


def check_consistency() -> list[str]:
    errs = []
    agents = (ROOT / "AGENTS.md").read_text(encoding="utf-8")
    readme = (ROOT / "README.md").read_text(encoding="utf-8")
    deps = (ROOT / "DEPENDENCIES.md").read_text(encoding="utf-8")
    for needle, name in [
        ("../Open-rFactor", "AGENTS.md"),
        ("/home/agentshare", "AGENTS.md"),
        ("../isimotor/GTR2Steam", "AGENTS.md"),
        ("../isimotor/RF1Vanilla", "AGENTS.md"),
    ]:
        if needle not in agents:
            errs.append(f"{name} missing expected reference: {needle}")
    for needle in ["LICENSE", "NOTICE"]:
        if needle not in readme:
            errs.append(f"README.md missing reference to {needle}")
    for needle in ["../Open-rFactor", "/home/agentshare", "../isimotor"]:
        if needle not in deps:
            errs.append(f"DEPENDENCIES.md missing reference to {needle}")
    # changelog newest-first basic check
    changes = (ROOT / "CHANGES.md").read_text(encoding="utf-8")
    dates = re.findall(r"^## (\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2} [+-]\d{4})", changes, re.M)
    if dates != sorted(dates, reverse=True):
        errs.append("CHANGES.md timestamps are not newest-first")
    return errs


def check_full() -> list[str]:
    errs = []
    # ensure knowledge index mentions key docs
    index = (ROOT / "knowledge/INDEX.md").read_text(encoding="utf-8")
    for needle in ["docs/OPEN_RFACTOR.md", "docs/AGENTSHARE.md", "docs/ISIMOTOR.md"]:
        if needle not in index:
            errs.append(f"knowledge/INDEX.md missing reference: {needle}")
    # every top-level docs/ page and knowledge topic must be discoverable from one of the four
    # root indexes (README, AGENTS, knowledge/INDEX, knowledge/SOURCES): link or be reported.
    # docs/specs/ and the rest are covered by their directory links in INDEX (measured 0 orphans
    # on 2026-12-15; the pass existed before as a no-op and was wired then).
    known = set()
    for p in [ROOT/"README.md", ROOT/"AGENTS.md", ROOT/"knowledge/INDEX.md", ROOT/"knowledge/SOURCES.md"]:
        for m in LINK_RE.finditer(p.read_text(encoding="utf-8")):
            link = m.group(1).split('#',1)[0]
            if link and not link.startswith(('http://','https://','mailto:')):
                known.add((p.parent / link).resolve())
    roots = sorted((ROOT/"docs").glob("*.md")) + sorted((ROOT/"knowledge"/"topics").glob("*.md"))
    for p in roots:
        rp = p.resolve()
        if rp.name in {"CHANGES.md", "FEATURES.md", "CAPABILITIES.md", "DEPENDENCIES.md", "SUMMARY.md", "CHANGELOG.md", "SOURCES.md"}:
            continue
        if rp not in known:
            errs.append(f"{p.relative_to(ROOT)} not linked from README/AGENTS/knowledge INDEX/SOURCES")
    # basic hook presence/executable
    hook = ROOT/".githooks/pre-push"
    if not os.access(hook, os.X_OK):
        errs.append(".githooks/pre-push is not executable")
    return errs


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--mode", choices=["quick", "normal", "full"], default="normal")
    ap.add_argument("--jobs", type=int, default=physical_cores())
    ap.add_argument("--nice", type=int, default=10)
    ap.add_argument("--ionice", type=int, default=3)
    args = ap.parse_args()

    logger = RateLogger(1.0)
    t0 = time.monotonic()
    prio = apply_priority(args.nice, args.ionice)
    logger.log(f"[start] mode={args.mode} jobs={args.jobs} {' '.join(prio)}", force=True)

    errs: list[str] = []
    errs.extend(check_required())
    logger.log("[check] required files done", force=True)
    errs.extend(check_sizes())
    errs.extend(check_links(args.jobs, logger))
    if args.mode in ("normal", "full"):
        errs.extend(check_consistency())
        logger.log("[check] consistency done", force=True)
    if args.mode == "full":
        errs.extend(check_full())
        logger.log("[check] full checks done", force=True)

    elapsed = time.monotonic() - t0
    maxrss = resource.getrusage(resource.RUSAGE_SELF).ru_maxrss
    # ru_maxrss is kB on Linux
    status = "OK" if not errs else "FAIL"
    for e in errs:
        print(f"ERROR: {e}", flush=True)
    print(f"[result] status={status} mode={args.mode} errors={len(errs)} elapsed_s={elapsed:.3f} maxrss_kb={maxrss} jobs={args.jobs}", flush=True)
    return 0 if not errs else 1


if __name__ == "__main__":
    raise SystemExit(main())
