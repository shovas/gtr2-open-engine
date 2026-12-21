# AM2 port coast-down baseline (NGT Ferrari 360, 2026-12-20, 4Monza)

Port-only breadth (3rd car). In-gear coast.

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 580 --mode coast --coast-gear ingear --track 4Monza --veh 03058_NGT_FERRARI_360.car`
- Runs: 580, 581, 582 (n=3). Gear 3, thr=0, brk=0. All surf 0.0 in selected windows.

## 165->145 km/h (script-interpolated)

| run | peak | dt | decel |
|---|---:|---:|---:|
| 580 | 179.7 km/h @20.50s | 1.379 s | 4.030 m/s² |
| 581 | 179.9 km/h @20.50s | 1.376 s | 4.036 m/s² |
| 582 | 179.5 km/h @20.52s | 1.379 s | 4.028 m/s² |
| **mean** | 179.7 | **1.378 s** | **4.031 m/s²** |
| **spread** | 0.4 | **0.003 s** | **0.008 m/s²** |

## Clean-surface windows (sample-crossing, surf 0.0)

| window | run580 | run581 | run582 | mean dt | spread dt | mean decel | spread decel |
|---|---:|---:|---:|---:|---:|---:|---:|
| 165->145 | 1.417s / 4.008 m/s² | 1.350s / 4.022 m/s² | 1.416s / 4.011 m/s² | 1.394s | 0.067s | 4.014 m/s² | 0.014 |
| 170->150 | 1.284s / 4.221 m/s² | 1.266s / 4.218 m/s² | 1.267s / 4.207 m/s² | 1.272s | 0.018s | 4.215 m/s² | 0.014 |
| 175->155 | 1.234s / 4.408 m/s² | 1.233s / 4.412 m/s² | 1.250s / 4.392 m/s² | 1.239s | 0.017s | 4.404 m/s² | 0.020 |

Notes:
- 165->145 interpolated and sample-crossing differ slightly by method (both reported).
- Original-side comparison blocked.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run580-582/`.
