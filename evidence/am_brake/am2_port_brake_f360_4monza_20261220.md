# AM2 port brake 100->0 baseline (NGT Ferrari 360, 2026-12-20, 4Monza)

Port-only breadth (3rd car). Original comparison blocked.

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 585 --mode brake --track 4Monza --veh 03058_NGT_FERRARI_360.car`
- Accel 8+7s, brake 15.5+6s, explicit Shift_Up taps (10.0/12.5/15.0). 20 Hz telemetry.

| run | peak | t100 | t0 | 100->0 |
|---|---:|---:|---:|---:|
| 585 | 112.4 km/h @15.65s | 16.335 | 19.084 | 2.748 s |
| 586 | 111.5 km/h @15.67s | 16.272 | 19.023 | 2.751 s |
| 587 | 110.2 km/h @15.62s | 16.211 | 18.966 | 2.755 s |

**n=3 mean=2.751 s spread=0.007 s** (1197 samples). Surf 0.0 clean in brake window (89-90 samples checked).

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run585-587/`.
