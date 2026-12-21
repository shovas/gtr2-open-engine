# AM2/AO4 wetness scaling of in-gear coast (GT3, 2026-12-20, 4Monza)

Companion to `am2_port_brake_wetness_scaling_gt3_20261220.md` (brake). Same car/track/recipe,
`wcond=0.85` -> rain strength 0.5 by the game's law `(C - 0.70) / 0.30` (`game/race.h`).

`scripts/am_brake.sh --engine port --n 3 --start 715 --mode coast --coast-gear ingear --track 4Monza --veh 03064_NGT_PORSCHE_GT3.car --wcond 0.85 --hold 12`

## Coast 165->145 (script-interpolated, n=3)

| condition | rain | peak | mean dt | spread | decel |
|---|---:|---:|---:|---:|---:|
| dry (runs 500/502/530) | 0 | ~182 km/h | 1.523 s | 0.004 | ~3.65 m/s² |
| wcond 0.85 (runs 715-717) | 0.5 | 176.4 km/h | 1.526 s | 0.010 | ~3.64 m/s² |
| wcond 1.0 | 1.0 | ~150 km/h (band missing) | - | - | lower windows ~0.98x dry |

Sample-crossing check of runs 715-717 (20 Hz is coarse here, spread ~0.1 s): 165->145 mean 1.533 s / 3.626 m/s²,
160->140 mean 1.567 s / 3.549 m/s²; all surf 0.0 (bad 0).

## Reading

- Coast-down is flat in wetness: dry ~= half-rain at 165->145 (1.523 vs 1.526 s), and full wet differs only ~1-2%
  in the lower windows (surf-0 comparisons in the GT3/F360 wet-vs-dry notes). Aero and drivetrain drag do not care
  about rain; tyre grip barely enters a gentle coast.
- Contrast with braking (same car, same recipe): dry 2.402 s -> half-rain 2.490 s -> full wet 3.070 s. Grip-limited
  braking is what scales with wetness.
- Port-only; original-side comparison blocked.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run715-717/`.
