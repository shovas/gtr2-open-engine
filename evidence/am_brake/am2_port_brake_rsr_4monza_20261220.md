# AM2 port brake 100->0 baseline (Porsche 996 GT3 RSR NGT, 2026-12-20, 4Monza)

Port-only breadth (5th car). Original comparison blocked.

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 610 --mode brake --track 4Monza --veh 04066_NGT_PORSCHE_GT3RSR.car`
- Accel 8+7s, brake 15.5+6s, explicit Shift_Up taps. 20 Hz telemetry.

| run | peak | t100 | t0 | 100->0 |
|---|---:|---:|---:|---:|
| 610 | 112.9 km/h @15.60s | 16.253 | 19.025 | 2.773 s |
| 611 | 114.1 km/h @15.62s | 16.301 | 19.066 | 2.765 s |
| 612 | 113.8 km/h @15.62s | 16.281 | 19.079 | 2.797 s |

**n=3 mean=2.778 s spread=0.032 s** (1194-1197 samples). Surf 0.0 clean in brake windows (telemetry pre-check run610 0/57, run611 0/57).

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run610-612/`.

## Cross-car brake 100->0 (port-only, 4Monza, n=3 each)

| car | mean | spread |
|---|---:|---:|
| TVR T400R | 2.691 s | 0.005 s |
| SafetyCar | 2.741 s | 0.024 s |
| Ferrari 360 | 2.751 s | 0.007 s |
| GT3 (03064) | 2.757 s | 0.018 s |
| GT3 RSR | 2.778 s | 0.032 s |

Brake stopping time varies only ~3% across these five cars (0.087 s band) - the brake model is mostly shared/global; car differences are small compared with coast-down differences (ingear 165->145: 1.38 s F360 vs 1.61 s TVR).
