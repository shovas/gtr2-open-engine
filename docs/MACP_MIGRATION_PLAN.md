# MACP migration plan

**Purpose:** migrate Open-GTR2's cooperation protocol to the supplied MACP version while preserving this repository's mission, safety, resource, test and Git rules.

**Status:** execution in progress. The supplied source set currently lacks its standalone `docs/multi-agent-protocol.md`; the repository's existing v1 protocol is not a substitute for that version. Implementations that depend on details beyond the adoption prompt's stated invariants must wait for the authoritative source file or be explicitly recorded as a local adaptation.

## Guardrails

- Preserve the project instructions, `docs/MISSION.md`, six acceptance gates, `docs/AGENT_EXECUTION_DISCIPLINE.md`, `WISDOM.md`, clean-room and read-only-install rules, scratch limits, test budgets, and fresh explicit push authorization.
- Do not copy the supplied live JSON board, sessions, work units, locks, budgets, reservations, history, or source-project G088–G110 guidance.
- Preserve this repository's existing Markdown board as an archive before replacing it with a pointer. Do not silently discard any current project claim, handoff, or actionable guidance.
- Keep every helper commit path-scoped. No migration step grants permission to push, run `--mode full`, tag, or change `VERSION`.

## Work plan and acceptance

1. **Inventory and constraints — complete.** Review the supplied files, current MACP, project instructions, mission/knowledge index, branch/worktree, and test/push/resource policies.
   - Finding: this checkout is on `main`, currently a single worktree. The supplied helper hardcodes `master`, uses POSIX `fcntl`, and supports only `TEST`, `RUNTIME`, and `ARCHIVE` locks. Open-GTR2 also needs conversion, release, evidence-mirror, scratch, Wine-target, and project-wide runtime/job coordination.
   - Finding: the supplied adoption prompt requires a binding protocol file, but that file is absent from the supplied source directory. The current repository protocol is v1 and does not define the explicit Worker–Planner bump lifecycle.
2. **Persist the plan — complete.** This file is the durable migration checklist and status record.
3. **Protocol and project pointer — pending source review.** Adapt the binding protocol to preserve the existing authority hierarchy and add versioned Planner guidance, Worker acknowledgement/application/deviation, and the blocker-report ↔ responsive-bump exchange. Keep bump exchanges separate from work-unit completion and review. Update only the MACP pointer in `AGENTS.md`.
4. **Structured board and helper — pending.** Adapt the schema/helper for `main`, the actual primary-worktree and lock model, Open-GTR2 claims/resources/budgets, and the lifecycle defined by the authoritative protocol. Keep updates durable, validated, revision-bound, and path-scoped. Initialize a fresh schema-3 board only after preserving the old Markdown board and reconciling any live state.
5. **Guidance index and board pointer — pending.** Create a fresh guidance index; do not import source-project prompts. Review this repository's latest planner material and migrate only guidance still applicable to the current mission. Make `agent-board.md` a pointer to the JSON board/helper and relevant project mission/guidance.
6. **Experiment records — pending.** Adopt the README's bounded, preregistered experiment practice selectively because it fits differential gameplay research. Adapt paths and resource limits; do not create records for every exploratory thought or invent retrospective ceilings.
7. **Tests and checks — pending.** Adapt helper/guidance tests only where needed to validate the adopted lifecycle. Do not copy the project-specific docs-consistency test. Run only permitted targeted validation; no full test tier without explicit authorization. Check schema, helper behavior, links, paths, and consistency; report anything blocked or unrun.
8. **Finish — pending.** Update this checklist, relevant knowledge index, board status, and commit only related files in logical slices. Do not push.

## Migration decisions

- Keep the old append-mostly Markdown board in a dated archive so its project history remains auditable. The new JSON board starts empty only after current live claims and handoffs are checked; historical notes remain in the archive, not re-created as active JSON state.
- Use `main` as the primary branch. Retain cross-worktree serialization only if it is compatible with the repository's linked-worktree workflow and shared `.git` layout.
- Extend resource coordination to cover the actual project resource classes and Wine slot isolation. Retain the hard project limits and never auto-escalate jobs or test tiers.
- Keep experiment records optional and evidence-focused. Their per-file ownership and resource ceiling complement, but do not replace, board claims, formal review, or mission status.
- Keep `tests/test_docs_consistency.py` project-specific. No source-project live state or machine-local absolute paths enter tracked files.

## Open dependency

The source directory does not currently contain the referenced binding `docs/multi-agent-protocol.md`. The adoption prompt and helper establish some requirements, but exact responsibilities, transition rules, and validation semantics for the bump loop must be checked against that file before claiming a complete migration.
