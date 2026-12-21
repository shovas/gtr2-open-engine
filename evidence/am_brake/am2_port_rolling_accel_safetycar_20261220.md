# AM2 port fixed-gear rolling accel (SafetyCar, 2026-12-20, 4Monza)

Port-only breadth (2nd car). Extracted from coast-harness accel phase (no new runs).

- Source: `scripts/am_brake.sh --engine port --mode coast --coast-gear ingear --track 4Monza --veh SafetyCar.car` runs 560-562 (n=3)
- Gear 2 stable in selected windows. Surf 0.0 clean.

| window | run560 | run561 | run562 | mean | spread |
|---|---:|---:|---:|---:|---:|
| 80->100 km/h | 0.700 s | 0.650 s | 0.683 s | 0.678 s | 0.050 s |
| 100->120 km/h | 0.817 s | 0.850 s | 0.783 s | 0.817 s | 0.067 s |
| 80->120 km/h | 1.517 s | 1.500 s | 1.466 s | 1.494 s | 0.051 s |

Notes:
- Fixed-gear (gear 2) rolling accel, no clutch/shift confound. surf 0.0.
- 100->130 crosses gear 2->3 (not fixed-gear): 1.417/1.467/1.400s mean 1.428s.
- Different car/window than GT3 baseline (GT3 used gear 3, 120->150). Port-only.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run560-562/telem.csv`.
