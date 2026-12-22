# T9 pre-registration — the Monza green-stall reproduction

Recorded 2026-12-17 09:09 host, **before the reproduction run** (analysis earlier review note).
The evidence being reproduced: `dist/rfpc/run/m5_wet4/log.txt` (2026-12-17, the T8 run 4).

## What is being reproduced (the observed facts, both from run 4)

1. The session loads and runs: `session: Race begins (type 7, 6 AI); start standing, start
   location 0, walkthrough 1, reconnaissance 0`.
2. The start procedure BEGINS and its presentation ENDS: `phase 2: the pre-race presentation`
   → `phase 2: over` (identical markers to the working Imola control, `m5_wet`).
3. **The lights sequence never starts or completes**: `t 5 laps lights 0 lit 0` /
   `t -:--:-- lights 0 lit 0` at t=710; the session clock runs to 710+; **zero laps for
   every car**; the field parked idling (`ai0…ai4 v=0.0 rpm≈1673`).
4. The player's AI bot **oscillates at the grid** for 10+ s (`aitoggle:` t=5.08–15.10 —
   `brk=1.00`, `lat` drifting 13→−5, `wp=1225/1226`, speeds 2–30 km/h) and later sits at
   (-302,-293), never on its slot (322,-363).
5. Control: the SAME config at Imola greens at session t≈14–30 every run (`m5_wet`,
   `m3_journey`, `m4_pits`, …).

## The reproduction (the bounded experiment)

- **Config A (must reproduce):** the run-4 autotest verbatim — `dist/rfpc/run/m5_wet4/autotest.txt`
  (`track=4Monza`, SafetyCar, `journey`, `sesmins=0.2`, `laps=5`, `opponents=6`, `weather=3`,
  `wseed=0x20261217`, `timescale=10`, `tyrelist`, `carlog`), one run, 900 s cap.
- **Config B (port-specificity):** the same at Imola (`track=4Imol`, otherwise identical) —
  expected to GREEN (the control already exists: `m5_wet`); a green here isolates the track.
- **Config C (config-driven?):** Config A with `weather=0` (dry) — isolates weather from track.
- **Config D (walkthrough?):** Config A with the `Grid Walkthrough` setting off — isolates
  the presentation hand-off (`procedure_go`'s formation vs lights path).

## Judged by (in order)

1. Does the lights sequence COMPLETE (any `lights N lit M` with N>0, or a green)?
2. Where exactly does it stop: `procedure_go` → formation (phase 3) or lights (phase 4)?
   (code reading of `race_start.c` + the phase debug lines)
3. Is the stall port-specific (B greens) or config-driven (C/D)?
4. The wait condition identified in code (candidate: the formation waiting for the player's
   bot to settle — the oscillation in fact 4) — with the file:line.

## Outcomes

- Root cause named with file:line + a fix (if engine-side) → T9 DONE, M5's completing run
  unblocked; or
- Precise incompatibility recorded (if config/content-driven) → T9 DONE with the record and
  the M5 follow-up config noted.
