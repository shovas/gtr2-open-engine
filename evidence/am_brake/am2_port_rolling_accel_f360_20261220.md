# AM2 port fixed-gear rolling accel (NGT Ferrari 360, 2026-12-20, 4Monza)

Port-only breadth (3rd car). Extracted from coast-harness accel phase (no new runs).

- Source: `scripts/am_brake.sh --engine port --mode coast --coast-gear ingear --track 4Monza --veh 03058_NGT_FERRARI_360.car` runs 580-582 (n=3)
- Surf 0.0 clean.

| window | gear | run580 | run581 | run582 | mean | spread |
|---|---:|---:|---:|---:|---:|---:|
| 120->140 km/h | 3->3 | 1.234 s | 1.334 s | 1.300 s | 1.289 s | 0.100 s |
| 100->120 km/h | 2->3 (crosses shift) | 1.266 s | 1.183 s | 1.250 s | 1.233 s | 0.083 s |
| 100->140 km/h | 2->3 (crosses shift) | 2.500 s | 2.517 s | 2.550 s | 2.522 s | 0.050 s |

Notes:
- Only 120->140 is fixed-gear (gear 3) clean for no-shift comparison. Other windows include 2->3 shift.
- Different car than GT3/SafetyCar baselines. Port-only.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run580-582/telem.csv`.
