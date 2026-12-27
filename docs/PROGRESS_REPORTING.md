# Progress reporting

`progress/ledger.json` is the structured snapshot used by `scripts/progress_report.py`. The mission's acceptance criteria, rationale, and detailed evidence remain in [`MISSION.md`](MISSION.md); update the matching ledger record whenever its reportable status changes. The ledger must not weaken or redefine the six mission gates.

## Goal-oriented view

The report groups progress into seven player-facing areas:

1. **Install, configure, and start** — point at GTR2, establish a profile/options, and enter the game.
2. **Load GTR2 content** — stock assets, tracks, cars, archives, and their combinations.
3. **Complete core race workflows** — start a Race Weekend, progress through sessions, service the car, and get results.
4. **Use additional modes and progression** — Time Trial, Driving School, career, replay, and multiplayer.
5. **Match simulation and race behavior** — physics, AI, fuel, damage, weather, and race rules.
6. **Match presentation and interaction** — menus, HUD, graphics, sound, cameras, controls, and force feedback.
7. **Fit the GTR2 ecosystem and target platform** — mods, files, telemetry, plugins, server tools, and native Windows operation.

These categories come from the player outcomes required by the mission. Each capability has one primary category; related scenarios can cross-reference it but are counted once. Every category is currently marked `initial` or `partial` inventory, so its tracked scenario count is a drill-down list, not a claim that the category's full scope is known. The report does not turn these counts into area percentages until a bounded, reviewed scenario inventory exists.

Each goal scenario has three distinct facts:

- **Stage:** `not_assessed`, `missing`, `inherited_unverified`, `implemented`, `component_verified`, `port_verified`, `player_flow_verified`, `original_compared`, `accepted`, `blocked`, `external_blocked`, or `deferred`.
- **Comparison outcome:** `untested`, `match`, `partial`, `mismatch`, `unresolved`, or `not_applicable`. Reaching `original_compared` does not mean the behavior matched.
- **Scope:** required, conditional, not yet defined, or out of scope. Undeclared scope is shown explicitly rather than silently omitted from a denominator.

Stage meanings:

- `not_assessed`: no reliable implementation/evidence disposition yet; `missing`: known absent.
- `inherited_unverified`: upstream code exists but has not been validated for GTR2; `implemented`: port code exists but the scenario has not run.
- `component_verified`: a bounded logic/component check passed, but the whole player behavior has not been demonstrated.
- `port_verified`: a bounded port-side run passed its stated check; `player_flow_verified`: the named journey completed through player-facing UI with its outcome checked.
- `original_compared`: both engines were observed under a stated comparison; the separate parity outcome records whether they matched.
- `accepted`: the exact scenario's documented acceptance condition passed. It does not accept sibling scenarios or the whole category.
- `blocked`: implementation or evidence is constrained by an architectural/technical blocker; `external_blocked`: required evidence is unavailable because of an external condition; `deferred`: consciously postponed.

Run `--scope goal` for the area summary and `--scope scenarios` for the named outcomes and notes. The full report also retains gate, milestone, capability, coverage, and current-task context. Those are supporting views, not additive goal scores.

## What reports mean

- **Acceptance gates** report the count met out of six. `external_blocked` is shown separately and does not count as met.
- **Milestones M1–M7** report stage milestones reached. They are separate from acceptance gates and from completion of the full replacement-engine goal.
- **Capabilities** are classified using the mission's existing vocabulary: `V-O`, `V-I`, `INH`, `INH/PART`, `PART`, `MISS`, and `BLK`. These are evidence/maturity categories, not equal-sized units, so the report gives counts and does not calculate a capability percentage.
- **Coverage** reports bounded counts such as tracks or cars raced, including a percentage only within that explicitly named set.
- **Goal areas** show their tracked scenarios, evidence stages, comparison outcomes, and the related capability classifications. These are counts across the currently defined inventory; category inventories are incomplete and no category percentage is calculated.
- **Scenario coverage is different from scenario success.** A report can say there are five tracked scenarios and that two are accepted; this does not mean 40% of the entire goal is done. `accepted` applies only to that scenario's stated criterion.
- **Active tasks** report workflow states (`planned`, `in_progress`, `blocked`, `completed`, `deferred`). Their counts describe the current queue only, not overall project completion.

There is intentionally no aggregate “project completion” percentage. A gate, milestone, capability, and task can overlap in scope and have very different sizes.

## Run a report

```sh
python3 scripts/progress_report.py
python3 scripts/progress_report.py --scope goal
python3 scripts/progress_report.py --scope scenarios
python3 scripts/progress_report.py --scope gates
python3 scripts/progress_report.py --scope capabilities --format json
```

The tool is read-only. It validates the ledger before reporting, checks evidence paths in the checkout, and prints the current Git revision and whether the working tree is dirty. A dirty checkout means the report includes a work-in-progress warning; uncommitted edits do not themselves change ledger statuses. Gate statuses are the last recorded mission verdicts, and each gate shows the revision of its recorded evidence; the tool does not infer that old evidence is still valid after later changes.

## Updating the ledger

1. Keep IDs stable. Do not use display row numbers as IDs.
2. Change status only when the mission's stated acceptance condition is met or its recorded blocker/deferred decision changes.
3. Assign each capability exactly one primary goal area. Add cross-links in notes when a behavior touches another area; do not count it twice.
4. Give each scenario one primary area, a clear user outcome, a scope disposition, a stage, a comparison outcome, and durable evidence where available.
5. A completed gate, milestone, coverage record, or scenario must retain at least one evidence link. Link durable repository documentation; machine-local logs may be named by that documentation but should not be the only citation.
6. Do not mark a capability `V-O` without evidence against a running original GTR2. Keep inherited-but-unverified behavior as `INH`.
7. Keep denominators explicit. Track stock tracks and cars independently; do not imply full track/car combination coverage from the two roster counts. Do not calculate category percentages while the category inventory is marked `initial` or `partial`.
8. Update `docs/MISSION.md` with the substantive result and evidence as required by the mission instructions, then update the corresponding ledger row in the same change.

The initial ledger mirrors the mission status recorded on 2026-12-26. Evidence timestamps/commits are not automatically inferred from Git history; reviewers must confirm that evidence is still applicable when source or packaging changes. In particular, the release-package gate must be refreshed against the built source commit under the mission's existing rules.
