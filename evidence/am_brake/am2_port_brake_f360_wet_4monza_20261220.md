# AM2/AO4 port brake 100->0 in wet (Ferrari 360, wcond=1.0, 2026-12-20, 4Monza)

Port-only, second car for the wet brake measurement (GT3: `am2_port_brake_gt3_wet_4monza_20261220.md`).

`scripts/am_brake.sh --engine port --n 3 --start 660 --mode brake --track 4Monza --veh 03058_NGT_FERRARI_360.car --wcond 1.0 --hold 12 --brake-at 20.5`

## Results (surf 0.0 clean in the brake window, 20 Hz)

| run | peak | t100 | t0 | 100->0 | surf bad/total |
|---|---:|---:|---:|---:|---:|
| 660 | 141.0 km/h | 22.337 | 25.383 | 3.047 s | 0/149 |
| 661 | 141.0 km/h | 22.327 | 25.377 | 3.050 s | 0/148 |
| 662 | 141.6 km/h | 22.348 | 25.424 | 3.077 s | 0/150 |

**n=3 mean=3.058 s spread=0.030 s**

## Wet vs dry

| car | dry mean | wet mean | wet/dry |
|---|---:|---:|---:|
| GT3 (03064) | 2.757 s | 3.070 s | **1.114** |
| Ferrari 360 | 2.751 s | 3.058 s | **1.112** |

The ~1.11x wet-brake factor replicates on a second car (spreads 0.029-0.032 s). Port-only; original-side comparison blocked.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run660-662/`.
