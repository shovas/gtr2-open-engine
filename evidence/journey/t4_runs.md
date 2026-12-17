# T4 (AN2/M3) journey runs — evidence log

The card: a complete race weekend through the player-facing UI — abbreviated sessions, limited
field, practice → qualifying → race → finish → persisted results → menu, every failure triaged
engine-deficiency vs harness. Assertion tool: `scripts/m3_journey_check.py` (the card's five
checks as one command). Autotest: `dist/rfpc/run/m3_journey/autotest.txt`
(`track=`, `veh=`, `journey`, `sesmins=0.5`, `laps=1`, `opponents=6`, `carlog`).

Host clock for all runs: 2026-12-17, `-0500`. Raw logs: the run dir (mirrored by
`scripts/sync_evidence_backup.sh`); summaries here.

## Run 1 (v1 journey, direct `track=` load, RFPC_RC=124) — triaged, all HARNESS/spec-faithful

| # | Finding | Evidence | Classification |
|---|---------|----------|----------------|
| 1 | Weekend was the race alone (`session: Race begins (type 7, 15 AI)`) | a direct load is QUICK RACE: `build_sessions` gates `w->run[]` on `nav_game_mode() != GAME_MODE_QUICKRACE` (`main_session.c:124`) | harness — the card needs the Race Weekend page (v2 rides `k_gtr2nav`) |
| 2 | Zero `journey:` lines: all cars finished (`reloc: … ai0 why=garage-finished` t=262, field to 106 m/s) yet the session ran to timeout | `No AI Control=1`: spec_seances 3.4 "nothing takes it out; it drives as long as it wants" — the engine matches the spec | harness — v2 adds the in-car AI takeover + Escape→Exit To Monitor |
| 3 | No results XML | spec_menus_seance_options 3.1: written at Next Session / LEAVE TRACK; nothing left the track | expected — v2 ends with LEAVE TRACK |

## Run 2 (v2, gtr2nav click-through, RFPC_RC=124) — triaged, all HARNESS

| # | Finding | Evidence | Classification |
|---|---------|----------|----------------|
| 1 | Still type 7 first despite the click-through working (mode 3 = `GAME_MODE_GRANDPRIX`, `SUMMARY_GRANDPRIX` reached, navtest 1–6) | the inherited profile carries `Run Practice1/Qualify/Warmup="0"` (the install's saved race-only weekend) | harness — v3 ticks the boxes in the UI |
| 2 | 15 AI despite `opponents=6` | the apply lived in `autotest_start`, held while a nav script runs; the count path is `apps_ai_count → mode_opponents → APP_SPINBOX_GAMEOPT_OPPONENTS = "QUICK Opponents"` | harness — v3 applies at parse time |
| 3 | In-car half never ran (cars at 0 m/s from t=360, no AI/exit lines) | `autotest_monitor_frame` is called from `requests_frame` (menu path), not the driving frame | harness — v3 moves the half into `driving_tests` |

## Run 3 (v3, RFPC_RC=143 = the agent's kill after DONE) — race path VALIDATED

```
journey: the weekend's "Run Practice1" ticked for the journey        (v3's fn — but apps_button
journey: the weekend's "Run Qualify" ticked for the journey          is a BUTTON dispatcher: the
journey: the weekend's "Run Warmup" ticked for the journey           setting did not change)
session: Race begins (type 7, 6 AI)                                  (opponents=6 applied at parse ✓)
journey: driving session kind 7
journey: the AI takes the car of session kind 7 at 5.03 s            (driving_tests half ✓)
journey: the race finished, results written, back to the main menu   (g_over + player done → Exit
journey: DONE at the main menu                                        To Monitor → LEAVE TRACK ✓)
```

Results: `2026_12_17_03_43_43-64SR.xml` (8,826 B, spec 3.2 naming, SR = race) +
`BatchTemplateSR.ini`. Checker:

```
race XML 2026_12_17_03_43_43-64SR.xml: 7 drivers, player at P6, grid present
M3 JOURNEY CHECK: FAIL (1)
  [ENGINE] no 'journey: session F -> T' transition lines (hook never fired)
```

XML assertions **pass** (7 drivers = 6 AI + player, contiguous positions, player classified,
GridPos present); the single failure is the race-only weekend (no sessions to transition
between). Fix committed `ad49643`: the ticks press through `apps_click` — the handler a tap
reaches (`settings_step` for `SET_CHECK`).

## Run 4 (v4 = `ad49643`, RFPC_RC=143 = the agent's kill after diagnosis) — ticks FIXED, loop found

```
journey: the weekend's "Run Practice1" ticked for the journey", now 1      ← apps_click works:
journey: the weekend's "Run Qualify" ticked for the journey", now 1          the setting changed
journey: the weekend's "Run Warmup" ticked for the journey", now 1
session: Practice 1 begins (type 1, 6 AI)                                   ← the full weekend's
journey: driving session kind 1                                             first session ✓
journey: the AI takes the car of session kind 1 at 5.02 s
journey: session kind 1 ended, next pressed                                 ← then the LOOP:
journey: driving session kind 1                                             same kind, over and
… (60 journey lines: Drive → ended → next pressed, never advancing)        over (60 lines)
```

Triage (HARNESS): `apps_button` does not dispatch `APP_BUTTON_NEXTSESSION` outside a career —
`session_button` handles only multiplayer, and `apps_button` returns at `if (!rs) return 0`
(no season). The press did nothing; the journey re-drove the ended practice. Fix `c4565f7`:
`menu_test_press()` = the tap's own path (`shown_gizmo` + `gizmo_box` + `apps_click`, whose
apps_input.c:229 handles NEXTSESSION → `race_next_session`), a loud stop if the box is hidden,
and a stuck guard (same kind driven 3× without a transition → `STUCK …` + stop).

## Run 5 (v5 = c4565f7, full card) — in flight

Expected: practice `1 → 5 → 6 → 7` transitions, four XMLs (S1/SQ/SW/SR), `DONE at the main menu`.
Judge with `python3 scripts/m3_journey_check.py dist/rfpc/run/m3_journey`.
