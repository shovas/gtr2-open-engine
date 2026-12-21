# AM2 port coast-down baseline (GT3 RSR, 2026-12-20, 4Monza)

Port-only breadth (5th car for coast). In-gear coast, gear 3, thr=0/brk=0, all windows surf 0.0.

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 710 --mode coast --coast-gear ingear --track 4Monza --veh 04066_NGT_PORSCHE_GT3RSR.car`
- Runs: 710-712 (n=3), peaks 182.7/183.2/183.8 km/h.

## 165->145 km/h (script-interpolated)

| run | dt | decel |
|---|---:|---:|
| 710 | 1.514 s | 3.670 m/s² |
| 711 | 1.514 s | 3.670 m/s² |
| 712 | 1.518 s | 3.661 m/s² |
| **mean** | **1.515 s** | **3.667 m/s²** |
| **spread** | **0.004 s** | **0.009 m/s²** |

## Clean-surface windows (sample-crossing, surf 0.0)

| window | mean dt | spread dt | mean decel | spread decel |
|---|---:|---:|---:|---:|
| 165->145 | 1.516 s | 0.033 s | 3.662 m/s² | 0.012 |
| 160->140 | 1.567 s | 0.050 s | 3.528 m/s² | 0.052 |
| 155->135 | 1.606 s | 0.033 s | 3.415 m/s² | 0.025 |

Notes:
- Same car family as the GT3 (03064) but a different model: GT3 165->145 mean 1.523 s (spread 0.004) vs RSR 1.515 s (0.004) - nearly identical in-gear coast at this speed, as expected for closely related physics.
- Original-side comparison blocked. Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run710-712/`.
