# AM2 port coast-down baseline (TVR T400R NGT, 2026-12-20, 4Monza)

Port-only breadth (4th car). In-gear coast.

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 605 --mode coast --coast-gear ingear --track 4Monza --veh 04154_SP2_TVR_T400R.car`
- Runs: 605-607 (n=3). Gear 3, thr=0, brk=0. All surf 0.0 in selected windows.
- Peak speed ~165.9 km/h (lower than GT3/F360); 165->145 is marginal (starts at peak edge) but sample-crossing is clean.

## 165->145 km/h (script-interpolated)

| run | peak | dt | decel |
|---|---:|---:|---:|
| 605 | 165.9 km/h @20.43s | 1.613 s | 3.444 m/s² |
| 606 | 165.9 km/h @20.40s | 1.607 s | 3.457 m/s² |
| 607 | 165.9 km/h @20.45s | 1.606 s | 3.459 m/s² |
| **mean** | 165.9 | **1.609 s** | **3.453 m/s²** |
| **spread** | 0.0 | **0.007 s** | **0.015 m/s²** |

## Clean-surface windows (sample-crossing, surf 0.0)

| window | run605 | run606 | run607 | mean dt | spread dt | mean decel | spread decel |
|---|---:|---:|---:|---:|---:|---:|---:|
| 165->145 (marginal peak) | 1.583s / 3.424 | 1.616s / 3.447 | 1.617s / 3.451 | 1.605s | 0.034s | 3.440 | 0.027 |
| 160->140 | 1.650s / 3.333 | 1.633s / 3.325 | 1.717s / 3.326 | 1.667s | 0.084s | 3.328 | 0.008 |
| 155->135 | 1.700s / 3.206 | 1.750s / 3.206 | 1.667s / 3.209 | 1.706s | 0.083s | 3.207 | 0.004 |
| 150->130 | 1.783s / 3.085 | 1.750s / 3.080 | 1.850s / 3.081 | 1.794s | 0.100s | 3.082 | 0.005 |

Notes:
- All windows surf 0.0 (bad 0). 165->145 is peak-edge; prefer 160->140/155->135 as clean below-peak windows.
- Original-side comparison blocked.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run605-607/`.
