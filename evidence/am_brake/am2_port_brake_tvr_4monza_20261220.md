# AM2 port brake 100->0 baseline (TVR T400R NGT, 2026-12-20, 4Monza)

Port-only breadth (4th car). Original comparison blocked.

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 600 --mode brake --track 4Monza --veh 04154_SP2_TVR_T400R.car`
- Accel 8+7s, brake 15.5+6s, explicit Shift_Up taps (10.0/12.5/15.0). 20 Hz telemetry.

| run | peak | t100 | t0 | 100->0 |
|---|---:|---:|---:|---:|
| 600 | 113.5 km/h @15.62s | 16.310 | 19.004 | 2.694 s |
| 601 | 112.9 km/h @15.60s | 16.271 | 18.960 | 2.689 s |
| 602 | 112.7 km/h @15.62s | 16.239 | 18.928 | 2.689 s |

**n=3 mean=2.691 s spread=0.005 s** (1197 samples). Surf 0.0 clean in brake window (89-90 samples checked).

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run600-602/`.
