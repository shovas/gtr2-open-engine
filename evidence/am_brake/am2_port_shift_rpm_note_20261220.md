# AM2 port shift/RPM note (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3)

Source: run530 telemetry (`scripts/am_brake.sh --engine port --mode coast --coast-gear ingear --veh 03064_NGT_PORSCHE_GT3.car`, accel 8+12s, release 20s, 3 Shift_Up taps at 10.0/12.5/15.0).

## Observed gear transitions (run530)

| et (s) | transition | speed | rpm | thr |
|---:|---:|---:|---:|---:|
| 10.68 | 0->1 | 0.0 km/h | 7684 | 1.00 |
| 13.07 | 1->0 | 64.8 km/h | 6270 | 1.00 |
| 13.20 | 0->2 | 65.9 km/h | 4806 | 1.00 |
| 15.57 | 2->0 | 114.8 km/h | 6969 | 1.00 |
| 15.72 | 0->3 | 116.4 km/h | 5463 | 1.00 |
| 45.58+ | 3->0->2->0->1->0 | ~3->1 km/h | ~1191 | 0.00 (coastdown/idle) |

## Notes
- Car remained at speed 0 / gear 0 under full throttle until first Shift_Up took effect (~10.68s) despite throttle from 8.0s; confirms GT car needs explicit shift tap (explains earlier brake-mode no-motion when taps omitted; fixed in b70e503).
- Shift taps commanded at 10.0/12.5/15.0 show delayed engagement with brief gear-0 intermediate states.
- Gear 3 stable from 15.72s through coast (used by 120-160 km/h accel windows and 165->145/130->110/120->100 coast windows).
- Port-only observation; not an original comparison. No engine change.
