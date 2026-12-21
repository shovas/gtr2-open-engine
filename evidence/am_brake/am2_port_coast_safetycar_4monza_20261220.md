# AM2 port coast-down baseline (SafetyCar, 2026-12-20, 4Monza)

Port-only breadth (different car). In-gear coast.

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 560 --mode coast --coast-gear ingear --track 4Monza --veh SafetyCar.car`
- Runs: 560, 561, 562 (n=3). Peak 155.0 km/h in all runs (165->145 BAND_MISSING, expected for this car/setup).
- Gear 3, thr=0, brk=0. All surf 0.0 in selected windows.

| window | run560 | run561 | run562 | mean | spread |
|---|---:|---:|---:|---:|---:|
| 152->142 km/h | 0.883s / 3.160 m/s² | 0.833s / 3.157 m/s² | 0.850s / 3.153 m/s² | 0.855s / 3.157 m/s² | 0.050s / 0.007 m/s² |
| 150->142 km/h | 0.667s / 3.118 m/s² | 0.700s / 3.129 m/s² | 0.700s / 3.129 m/s² | 0.689s / 3.125 m/s² | 0.033s / 0.011 m/s² |
| 154->145 km/h | 0.816s / 3.211 m/s² | 0.767s / 3.220 m/s² | 0.767s / 3.220 m/s² | 0.783s / 3.217 m/s² | 0.049s / 0.009 m/s² |

Notes:
- 154->145 is tight to peak (155.0) but surf-clean and consistent.
- Different car than GT3 baselines; window differs because peak speed differs. Not directly comparable to GT3 165->145.
- Original-side comparison blocked.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run560-562/`.
