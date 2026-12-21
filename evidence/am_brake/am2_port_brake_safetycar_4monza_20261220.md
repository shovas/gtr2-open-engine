# AM2 port brake 100->0 baseline (SafetyCar, 2026-12-20, 4Monza)

Port-only breadth (different car). Original comparison blocked.

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 565 --mode brake --track 4Monza --veh SafetyCar.car`
- Accel 8+7s, brake 15.5+6s, explicit Shift_Up taps (10.0/12.5/15.0). 20 Hz telemetry.

| run | peak | t100 | t0 | 100->0 |
|---|---:|---:|---:|---:|
| 565 | 121.3 km/h @15.52s | 16.575 | 19.331 | 2.756 s |
| 566 | 121.7 km/h @15.67s | 16.585 | 19.317 | 2.732 s |
| 567 | 121.6 km/h @15.55s | 16.584 | 19.319 | 2.735 s |

**n=3 mean=2.741 s spread=0.024 s** (1198 samples). Surf 0.0 clean in brake window.

Notes:
- Different car than GT3 baseline (GT3 100->0 mean 2.757s spread 0.018s, same track/harness).
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run565-567/`.
