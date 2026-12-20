# MACP migration plan

**Purpose:** migrate Open-GTR2's cooperation protocol to the supplied MACP version while preserving this repository's mission, safety, resource, test and Git rules.

**Status:** adoption implemented and validated against the supplied adoption prompt. A source-to-source comparison remains unavailable because the supplied set lacks its referenced standalone binding protocol.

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
3. **Protocol and project pointer — implemented from the adoption prompt.** Preserved the authority hierarchy and added versioned Planner guidance, Worker acknowledgement/application/deviation, and the blocker-report ↔ responsive-bump exchange. Bumps remain separate from work-unit completion/review. Updated the concise `AGENTS.md` pointer. Exact comparison to the absent source protocol remains unavailable.
4. **Structured board and helper — implemented and validated.** Adapted the schema/helper for `main`, linked worktrees, project resource locks and explicit Wine slots. Preserved the old Markdown board as an archive and initialized the exact fresh schema-3 empty shape. Helper lifecycle and concurrent-slot behavior are covered by targeted tests.
5. **Guidance index and board pointer — implemented and validated.** Created a fresh index with no source-project prompts. Historical project guidance remains in the archived board; no old entry was promoted without mission review. `agent-board.md` points to the JSON board/helper, mission, guidance, archive and plan. Quick docs validation found no broken links.
6. **Experiment records — implemented.** Adopted the bounded, preregistered practice selectively, adapted evidence paths and budgets, and made clear that records do not replace board claims, locks or review.
7. **Tests and checks — complete for the supplied prompt and follow-up review.** Adapted helper and guidance tests; did not copy the project-specific docs-consistency test. All 47 targeted MACP tests passed across `test_macp_board` and `test_planner_guidance`, covering helper budget roles/adjustments, concurrent scenario reservations, globally unique runtime slots, guidance metadata/index synchronization, and source experiment-record rules. `macp_board.py validate` passed; `pending` showed no reviews, handoffs, reservations, or stale locks; `doctor` reported healthy. `check_docs --mode quick` checked 210 files with zero errors; the tracked-asset guard passed. No full test tier or runtime job ran.
8. **Finish — implementation complete; source comparison remains blocked.** This checklist and the knowledge index/changelog are current. Related changes are committed in logical slices; no push was made. The live board records WU-1, WU-2, and WU-3 complete and accepted; WU-2/3 review evidence explicitly records sole-agent independence as limited.

## Migration decisions

- Keep the old append-mostly Markdown board in a dated archive so its project history remains auditable. The new JSON board starts empty only after current live claims and handoffs are checked; historical notes remain in the archive, not re-created as active JSON state.
- Use `main` as the primary branch. Retain cross-worktree serialization only if it is compatible with the repository's linked-worktree workflow and shared `.git` layout.
- Extend resource coordination to cover the actual project resource classes and Wine slot isolation. Retain the hard project limits and never auto-escalate jobs or test tiers.
- Keep experiment records optional and evidence-focused. Their per-file ownership and resource ceiling complement, but do not replace, board claims, formal review, or mission status.
- Keep `tests/test_docs_consistency.py` project-specific. No source-project live state or machine-local absolute paths enter tracked files.

## Remaining source limitation

The source directory still does not contain the referenced binding `docs/multi-agent-protocol.md`. The project protocol implements all explicit behavior stated in the adoption prompt. Exact source-specific clauses or additional constraints cannot be verified until that file is available; no source-to-source equivalence check is claimed.

## Follow-up review findings

The post-migration reviews found thirteen fixable gaps in the local adaptation:

1. The guidance README described required metadata but did not enumerate the
   exact source fields, and the adapted test checked only the empty index. The
   README now lists the metadata contract and the test validates any future
   guidance file against its index row and status.
2. The helper supported budget reservations but had no helper operation to add
   or adjust a budget on the required fresh empty board. The Planner/Reviewer-only
   `budget` operation now requires a source citation and refuses limits below
   used or reserved attempts. Tests cover role ownership, adjustment, and
   reservations across distinct scenarios. Budget accounting remains separate
   from user authorization.
3. The `AGENTS.md` MACP pointer did not name the current mission directly. It
   now links `docs/MISSION.md` in the shared-checkout instruction.
4. The adapted experiment README omitted the source filename convention,
   one-writer rule, and warning against overstating linked evidence. These are
   restored with the Open-GTR2 evidence-path and resource-budget adaptations.
5. The runtime lock table used different prefixes for GTR2 and RF1 even though
   both can target the same host display. It now uses globally unique
   `RUNTIME_SLOT_<slot>` keys and records engine, display, and Wine prefix.
   Scenario reservations may coexist across distinct scenarios; the helper
   still does not allocate the project-wide job cap.
6. The protocol listed `docs/agent-board.json` among files to claim, but the
   helper rejects claims for that path and serializes its own writes. The hot
   file list and claim instructions now exclude it explicitly.
7. The protocol required a different session for formal review, but neither
   that requirement nor the helper proves fresh reviewer context. It now uses
   the execution-discipline definition (separate agent or fresh-context
   session) and requires limited self-review to be labelled accurately.
8. The project map named an `automation.*` namespace and implied schedule
   management capabilities that are deployment-specific. It now directs
   sessions to inspect currently exposed tools and states the live-session
   fallback when automation management is unavailable.
9. The anti-pattern list prohibited all simultaneous runtime work, while the
   resource table allows distinct runtime slots under the project-wide job
   cap. It now prohibits conflicting locks and over-capacity work while
   retaining explicitly permitted parallel slots.
10. The evidence section required index/changelog/manifest updates after every
    verified change, including unrelated changes. It now calls for updates only
    to impacted records and scopes the docs check to documentation changes.
11. The helper accepts caller-supplied session IDs and roles, so its checks
    coordinate cooperative participants but cannot authenticate them or enforce
    security. The protocol now states this boundary and forbids relying on MACP
    state to protect secrets or access.
12. Sole-agent mode was keyed to the absence of file claims, despite the board
    separately tracking open sessions. It now treats any other open session as
    active and makes clear that stale sessions do not expire by age alone.
13. Dirty-WIP adoption was allowed when an owner's claim was merely absent or
    released, conflicting with the source rule against editing or committing
    another agent's unclaimed work. Adoption now requires explicit owner handoff
    or user-directed reassignment before the new owner claims the path.
