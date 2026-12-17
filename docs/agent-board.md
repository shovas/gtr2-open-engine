# Agent Board (Open-GTR2)

The live claim/lock register for concurrent agent sessions in this checkout. The binding rules are in [`multi-agent-protocol.md`](multi-agent-protocol.md); read that first.

**How to use it**

- Append one section per role-session at the bottom; never rewrite or reorder old sections. Each section starts with `Status:` so the last sections are the live state.
- Edit **only your own section** (the sole exception: marking another's claim stale, with a dated note and evidence).
- Timestamps are `YYYY-MM-DD HH:MM:SS ±HHMM`. Claims are advisory; the dirty-tree check (`git status`) is the real signal.
- Update at claim, lock acquire/release, handoff and turn end. A 30-second accurate entry beats a stale elaborate one.
- Board commits are path-scoped and never include another agent's board edits.

## Template (copy, fill, append at the bottom)

```markdown
## <Role> session <YYYY-MM-DD HH:MM:SS ±HHMM>

- Role:
- Prompt classification: <explicit role / implied by request type / role-neutral (no switch)>
- Previous hat: <role closed out how (commits / parked files) — or "none (session start)">
- Sole-agent mode: <none / ACTIVE from <timestamp>>
- Task:
- Claimed files:
- Locks (TEST/RUNTIME/CONVERSION/RELEASE/EVIDENCE/none):
- Started:
- Status: ACTIVE / DONE (commits: <hashes>) / BLOCKED (needs: <exact decision>)
- Notes / handoff:
```

---

## Reviewer session 2026-12-16 23:01:54 −0500

- Role: Reviewer (planning/setup of the multi-agent cooperation protocol)
- Prompt classification: plan/assess + land process docs → Reviewer (direct user prompt; no implementation work taken)
- Previous hat: none (session start)
- Sole-agent mode: ACTIVE from 2026-12-16 23:01:54 −0500 (no other ACTIVE claim observed; board was empty, working tree clean)
- Task: design the multi-agent cooperation setup for Open-GTR2 and land `docs/multi-agent-protocol.md`, this board, pointers in `AGENTS.md`/`WISDOM.md`, and `knowledge/INDEX.md` entries
- Claimed files: `docs/multi-agent-protocol.md`, `docs/agent-board.md`, `AGENTS.md`, `WISDOM.md`, `knowledge/INDEX.md`
- Locks: none (no test, runtime, conversion, release or evidence-mirror job)
- Started: 2026-12-16 23:01:54 −0500
- Status: DONE (commits: 73edf55; this board update is the following board-only commit)
- Notes / handoff: claims released, no locks held. Nothing else is running. Automations: none exist and none were created (a planner/worker timer loop needs two live sessions; see protocol §14). Next session: read `AGENTS.md` → protocol → this board, then append your own section.

## Planner session 2026-12-16 23:10:32 −0500

- Role: Planner (Reviewer/Planner hat)
- Prompt classification: explicit role assignment ("Adopt planner role") → Reviewer/Planner; no implementation taken
- Previous hat: Reviewer (closed DONE at `b8e6151`; no parked work)
- Sole-agent mode: ACTIVE from 2026-12-16 23:10:32 −0500 (no other ACTIVE claim observed; direct prompt, so the planner phase is one bounded pass, not a loop)
- Task: planner pass over the current queue: reconcile `docs/MISSION.md` with the 2026-12-16 handoff and issue one bounded guidance card for the next worker task
- Claimed files: `docs/agent-board.md` (this section only)
- Locks: none
- Started: 2026-12-16 23:10:32 −0500
- Status: DONE (guidance recorded; no worker WIP touched; board-only `[planner]` commit)
- Guidance (next worker task: **AN2/M3**, priority 1 in the MISSION handoff):
  - **Objective:** the first AN2 slice = M3: drive practice → qualifying → race → finish → persisted results through the player-facing GTR2 UI (CLI only as harness), abbreviated sessions and a limited field.
  - **Done-when (pre-registered):** (1) a regression test/scripted journey asserting real outcomes, not log lines: session transitions (kinds 1–4 practice, 5 qualifying, 7 race per `game/race.h`), the race finishing, a results XML written by `game/results.c` whose positions match the finishing order, and the return to the menu; (2) evidence: the XML path + parsed positions, transition log lines, screenshots where the harness captures them; (3) every failure triaged as real engine deficiency vs harness limitation (AGENTS' failure-class rule), real deficiencies fixed in the engine rather than worked around in the harness.
  - **Start points:** `game/results.c` (the rFactorXML RaceResults writer), `game/ai_field.c:270/1442` (session/finish, per AN1), `game/race.h` (`race_session_kind`, `race_mid_session`, `race_set_next_hook`), the `gtr2nav` harness in `scripts/smoke_gtr2_ui_wine.sh`, AN1's table at `${TMPDIR:-/tmp}/open-gtr2/evidence/an1_journeys.md`.
  - **Budget/locks:** `RUNTIME LOCK wine-gtr2` (one X display + one wine prefix slot, listed in the entry), `--jobs 1` for the GTR2 gate protocol; UI smoke at its normal tier; no `--mode full` without explicit authorization.
  - **Out of scope for this slice:** M4 pits, Driving School, telemetry (later priorities), harness-only workarounds.
- Notes / handoff: the priority order is unchanged (AN2/M3 > telemetry PoC > AM2 breadth > AO5/missing capabilities) and matches `docs/MISSION.md`'s handoff, so no plan edit was warranted. No locks held.
