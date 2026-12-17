# T10 runs — M5's completing run (leg 2), the verdict

Pre-registration: `t10_preregister.md` (committed `64072b3` before any result).
Config: `track=4Monza`, wet (`weather=3`, `wseed=0x20261217`), `laps=7`, `journey`,
`opponents=6`, `timescale=10` — the T8 Config with laps 5→7 (the `wx_pays` boundary:
Monza's stop costs 78.1 s vs Imola's 39 s, so execute needs R≥5).

## Attempt 1 — `m5_wet9` (11:07:36 → 11:37:45, rc=124): killed by the focus pause

- **Criterion 1 MET in this attempt**: `wxtyre: t=245.67 player lap 1 asks for its stop:
  Wet Compound for Medium Compound (line w 0.800), 6.0 laps left, 21.06 s a lap at most
  against the stop's 78.1 s` → (6−1)×21.06 = 105.3 > 78.1, exactly the pre-registered math.
- **The incident**: at session t≈289.3, while the player's bot was mid-pit-entry
  (`pit=1`, wp 344→349), the log shows `display: the focus is lost, the session is paused`
  and the sim froze (`100% of the frames without the focus`, `the steps 0.0 ms`, carlog
  stuck at t=289.30, the ai journal repeating byte-identical states) while frame-level
  logging continued. The freeze correlates to the second 11:17:11 (when the T9
  3Donington smoke finished); the thief was NOT identified (the smoke is slot-isolated on
  `:77` with its own prefixes — its `claim_display`/cleanup only touch its own Xvfb and
  `wineprefix-gtr2-cases/slotN`; the X input focus on `:90` read as the game window
  throughout, but SDL's `SDL_WINDOW_INPUT_FOCUS` stayed false — `xdotool windowfocus`,
  mouse motion, an XTEST shift and a click all failed to restore it). The run then hit
  its 1800 s cap.
- **Fix for automation**: `dist/rfpc/rfpc.ini` now carries `NoFocusPause=1`
  (`plat_focus_pause` caches the setting at first read, so it must exist before launch).

## Attempt 2 — `m5_wet10` (11:44:11, timeout 2400): ALL THREE CRITERIA MET

| # | Criterion (from `t10_preregister.md`) | Evidence |
|---|---|---|
| 1 | The EXECUTE line | `wxtyre: t=229.92 player lap 1 asks for its stop: Wet Compound for Medium Compound (line w 0.800), 6.0 laps left, 20.99 s a lap at most against the stop's 78.1 s` |
| 2 | The stop executed + compound change | `wxtyre: t=401.72 player lap 1 at its stall: Wet Compound fitted for Medium Compound (line w 0.800)` |
| 3 | The race XML with `<Pitstops>` (session COMPLETE) | `UserData/Log/Results/2026_12_17_12_04_09-61SR.xml`: **`<Pitstops>1</Pitstops>`**, `FinishStatus=Finished Normally`, `ControlAndAids startLap="1" endLap="7"`, Position 1 — the Porsche GT3-RS (the player's car) |

Run health: race greened at 14.50 s, laps counted to 7, **zero focus-pause events**,
`journey: DONE at the main menu` (a clean completion). Field result (honest note):
5 of 7 cars DNF'd (`Engine` ×1, `DNF` ×4; the Ferrari 360 `None` at lap 5) — attrition
NOT triaged here; it does not touch M5's legs (they are about the decision machinery, the
stop, the lap effect and the compound), but it is a candidate follow-up if it reproduces
in dry conditions.

## Verdict

**Leg 2 MET → M5 = 4/4 across T8 (legs 1, 3, 4) + T10 (leg 2). M5 claimable.**
The veto half of leg 1's causality in this config: `m5_wet8` (laps=5) at
`t=295.18 … stays out … 4.0 laps left, 21.23 s a lap against the stop's 78.1 s`
(63.7 < 78.1) — both outcomes now observed at Monza as well as at Imola (T8).
