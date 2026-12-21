# AM2/AO4 port in-gear coast in wet vs dry (GT3, 2026-12-20, 4Monza)

Port-only. Wet via `--wcond 1.0` (`3e584b1`); `--hold` override added (`8a1c9df`).

`scripts/am_brake.sh --engine port --n 3 --start 645 --mode coast --coast-gear ingear --track 4Monza --veh 03064_NGT_PORSCHE_GT3.car --wcond 1.0`

## Script band 165->145: BAND_MISSING in wet

Wet acceleration tops out ~150 km/h with the standard 12 s hold (grip limits acceleration): runs 645/646/647 peak 149.5/150.0/149.6 -> `BAND_MISSING`, NO VALID RUNS from the script. Lower windows analyzed from the same telemetry below.

## Lower surf-0 windows: wet (runs 645-647) vs dry (runs 500/502/530, pre-verified surf-clean)

| window | dry mean dt | wet mean dt | wet/dry dt | dry decel | wet decel | decel ratio |
|---|---:|---:|---:|---:|---:|---:|
| 145->135 | 0.878 s | 0.839 s (spread 0.067) | 0.956 | 3.269 m/s² | 3.226 m/s² | 0.987 |
| 140->130 | 0.889 s | 0.917 s (spread 0.033) | 1.032 | 3.135 m/s² | 3.084 m/s² | 0.984 |
| 135->125 | 0.906 s | 0.939 s (spread 0.051) | 1.036 | 3.003 m/s² | 2.937 m/s² | 0.978 |

All windows surf 0.0 clean on both sides (bad=0).

## Interpretation

- In-gear coast decel is essentially unchanged in wet (~1.5-2% lower decel); dt ratios scatter around 1.0 because of 20 Hz sampling. Coast-down at these speeds is aero + drivetrain drag dominated, not tire-grip limited.
- Contrast brake 100->0: wet/dry dt = **1.114** (`am2_port_brake_gt3_wet_4monza_20261220.md`) - braking is grip-limited and clearly slows in the wet; coasting is not.
- Port-only; original-side comparison blocked.

## Deviations recorded

- `--hold 18` wet coast probe (run 640): peak 171 km/h but overshot Monza's straight end - all-wheel surf 2.0 with a +42 m/s² impact spike before the window closed. Wet coasting needs much more runway than dry; high-band wet coast is not feasible on 4Monza. Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run640/` (excluded).
