# T10 pre-registration — M5's completing run (leg 2), post-T9

Recorded 2026-12-17 11:07 host, **before the run**. T9's fix (Monza timing triggers) makes a
Monza completing run possible; T8's Imola blocker was the budget (the stop cycle ended at
session t≈438 + remaining wet laps > the cap).

## Config (the T8 Config with one change: laps 5 → 7)

    track=4Monza  veh=03064_NGT_PORSCHE_GT3.car  journey  sesmins=0.2  laps=7
    opponents=6  weather=3  wseed=0x20261217  timescale=10  tyrelist  carlog

**Why 7 laps:** `wx_pays` decides with `(R−1) × gain > cost`. Monza's observed operands
(m5_wet8, the veto at t=295.18): gain 21.23 s/lap, cost 78.1 s (Monza's pit lane is twice
Imola's 39 s) → execute needs R ≥ 5 laps left at the first scoring crossing (which, with the
grid at the AIW loop end, comes after the out-lap: R = laps−1). laps=5 gave R=4 → 63.7 < 78.1
→ veto (observed). laps=7 gives R=5 → 84.9 > 78.1 → execute, with gain margin (needs only
gain > 15.6 vs observed 21.23).

## Judged by (all three required for leg 2)

1. The EXECUTE line: `wxtyre: ... asks for its stop: ...` for the player's bot.
2. The stop executed: `at its stall: Wet Compound fitted` (T8's phrasing) + the compound change.
3. The RACE results XML exists with `<Pitstops>` entries (the session must COMPLETE — wall
   timeout 1800 s, well past the ~1400 s estimate; a timeout kill writes no race XML).

Outcomes: all three → **M5 leg 2 MET → M5 claimable** (legs 1/3/4 met in T8); otherwise the
missing piece recorded with the run's state.
