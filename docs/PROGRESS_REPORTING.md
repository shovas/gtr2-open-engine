# Progress reporting

`progress/ledger.json` is the structured snapshot used by `scripts/progress_report.py`. The mission's acceptance criteria, rationale, and detailed evidence remain in [`MISSION.md`](MISSION.md); update the matching ledger record whenever its reportable status changes. The ledger must not weaken or redefine the six mission gates.

## What reports mean

- **Acceptance gates** report the count met out of six. `external_blocked` is shown separately and does not count as met.
- **Milestones M1–M7** report stage milestones reached. They are separate from acceptance gates and from completion of the full replacement-engine goal.
- **Capabilities** are classified using the mission's existing vocabulary: `V-O`, `V-I`, `INH`, `INH/PART`, `PART`, `MISS`, and `BLK`. These are evidence/maturity categories, not equal-sized units, so the report gives counts and does not calculate a capability percentage.
- **Coverage** reports bounded counts such as tracks or cars raced, including a percentage only within that explicitly named set.
- **Active tasks** report workflow states (`planned`, `in_progress`, `blocked`, `completed`, `deferred`). Their counts describe the current queue only, not overall project completion.

There is intentionally no aggregate “project completion” percentage. A gate, milestone, capability, and task can overlap in scope and have very different sizes.

## Run a report

```sh
python3 scripts/progress_report.py
python3 scripts/progress_report.py --scope gates
python3 scripts/progress_report.py --scope capabilities --format json
```

The tool is read-only. It validates the ledger before reporting, checks evidence paths in the checkout, and prints the current Git revision and whether the working tree is dirty. A dirty checkout means the report includes a work-in-progress warning; uncommitted edits do not themselves change ledger statuses. Gate statuses are the last recorded mission verdicts, and each gate shows the revision of its recorded evidence; the tool does not infer that old evidence is still valid after later changes.

## Updating the ledger

1. Keep IDs stable. Do not use display row numbers as IDs.
2. Change status only when the mission's stated acceptance condition is met or its recorded blocker/deferred decision changes.
3. A completed gate, milestone, coverage record, or task must retain at least one evidence link. Link durable repository documentation; machine-local logs may be named by that documentation but should not be the only citation.
4. Do not mark a capability `V-O` without evidence against a running original GTR2. Keep inherited-but-unverified behavior as `INH`.
5. Keep the denominator of coverage explicit. Do not turn an open-ended capability area into a percentage.
6. Update `docs/MISSION.md` with the substantive result and evidence as required by the mission instructions, then update the corresponding ledger row in the same change.

The initial ledger mirrors the mission status recorded on 2026-12-26. Evidence timestamps/commits are not automatically inferred from Git history; reviewers must confirm that evidence is still applicable when source or packaging changes. In particular, the release-package gate must be refreshed against the built source commit under the mission's existing rules.
