# Planner guidance index

This is the discovery index for complete, versioned Planner → Worker guidance.
Binding lifecycle rules are in [`docs/multi-agent-protocol.md`](../multi-agent-protocol.md)
§5.2. Read this index at session start and each work-unit boundary. The board
helper reads the committed index and JSON board from the same primary-worktree
snapshot.

## Workflow

1. Finish the guidance document, including scope, source commit, verified and
   inferred evidence, done-when, files, resource budget, and response needed.
2. Validate the document and links. Add its index row and any knowledge-index
   entry in the same path-scoped commit. Only committed guidance is advertised.
3. Workers record `ACK`, then `APPLIED` with evidence, or `DEVIATION` with
   evidence in their own session notes or unit evidence. They retain judgment
   and follow newer evidence and higher-priority instructions. Do not make
   ack-only or empty commits, and do not repeat acknowledgements on routine
   checks when nothing changed.
4. The Planner updates status after reviewing the response: `ACTIVE`,
   `CONSUMED`, `SUPERSEDED`, or `WITHDRAWN`. Keep history; do not silently
   replace or delete prior guidance.

## Required metadata in every guidance file

Put these fields at the top of each file, before the body:

- **Guidance ID:** `GNNN` (globally increasing and never reused)
- **Status:** `ACTIVE` | `CONSUMED` | `SUPERSEDED` | `WITHDRAWN`
- **Published:** `YYYY-MM-DD HH:MM:SS ±HHMM`
- **Updated:** timestamp (same as Published initially)
- **Author:** Planner / Reviewer
- **Scope:** mission workstream, work unit, or phase
- **Source commit:** exact repository commit/range/date reviewed
- **Evidence base:** paths and commits, distinguishing verified evidence from inference
- **Supersedes:** `none` or the earlier guidance ID/file
- **Superseded by:** `none` or the replacement guidance ID

Use globally increasing IDs and filenames `G<NNN>-<YYYYMMDD>-<slug>.md`.
At most one `ACTIVE` guidance file should cover the same current mission focus
unless scopes are explicitly disjoint. No unchanged-state prompt or commit.
Workers do not edit files in this directory; they record acknowledgements,
application, or evidence-based deviations in their own session notes or unit
evidence.

## Guidance index

| ID | Status | Published | Scope | Source commit | Supersedes | File |
|---|---|---|---|---|---|---|
| G001 | **CONSUMED** | 2026-12-19 23:42:00 −0500 | AO2 fallback-terrain fidelity | `2129da5` | #43 (archive) | [G001-20261219-ao2-material-classification.md](G001-20261219-ao2-material-classification.md) |
| G002 | **ACTIVE** | 2026-12-20 18:20:00 -0500 | AM2 row 4 cornering grip | `bcd1720` | none | [G002-20261220-cornering-grip-row.md](G002-20261220-cornering-grip-row.md) |
| G003 | **CONSUMED** | 2026-12-20 20:55:00 -0500 | Original harness engine-start flake | `84aff56` | G001 §4 (offline stall pass) | [G003-20261220-original-harness-engine-start.md](G003-20261220-original-harness-engine-start.md) |
| G004 | **ACTIVE** | 2026-12-21 17:00:00 -0500 | AN2 results format (GTR2 INI vs RF1 XML) | `128dea3` | none | [G004-20261221-an2-results-format.md](G004-20261221-an2-results-format.md) |
