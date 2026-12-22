# AN2: headlights at night - runtime check (2026-12-21, port)

The inventory correction (`an2_headlights_status_20261220.md`) showed the headlight code exists. This checks what actually happens at runtime.

Runs: `starttime=1320` (22:00), 4Monza, GT3, `cmd=Headlights@12+0.2`, then a `rec=night,13.5,13.8` frame capture (`recquit`).

## Observed

- **`starttime` does make it night**: the captured 640x480 frame is dark (a day frame is fully lit); the "sun Intensity 1.00" load line is not a darkness measure.
- **The Headlights control toggles**: `cmd state ... headlights 1` from t=12 on.
- **No beams are drawn**: `prof lights: 0.00 beams/frame ... receivers: track 0.0 draws 0 tris, cars 0.0 draws 0 tris` in both the parked and the "driving" run, and the captured frame shows no lit cone on the road ahead.
- **The driving attempt did not move the car** (0.0 km/h with Accelerate held 14-19 s), so the beams-while-driving case is NOT verified; the reason the car stayed put is not established (possibly the green came later than the command).

## Status

Runtime headlight beams at night are **not observed working**. The code exists (`game/lights.c`, `CTL_HEADLIGHTS`), the control toggles, but no beam geometry appears in these runs. This is an open question for a real driving run (not a tuning decision): either the parked car does not make beams (expected?) or the beam path has a gap. The driving half must be re-run with the car actually moving (e.g. after the race is green) before any conclusion.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/headlights_night{1,2,3}.stdout` and `headlights_night3/rec/night_0001.rgba` (frames converted for inspection).
