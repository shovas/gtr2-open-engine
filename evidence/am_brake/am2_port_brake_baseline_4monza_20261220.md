# AM2 port brake baseline (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3)

Port-only baseline (original comparison blocked by original harness flake).

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 520 --mode brake --track 4Monza --veh 03064_NGT_PORSCHE_GT3.car`
- Accel 8+7s, brake 15.5+6s, explicit Shift_Up taps (10.0/12.5/15.0). 20 Hz telemetry, shared csv-module parser.
- Track: 4Monza (long straight). Car: 03064_NGT_PORSCHE_GT3.

| run | peak | t100 | t0 | 100->0 |
|---|---:|---:|---:|---:|
| 520 | 114.2 km/h @15.68s | 16.391 | 19.140 | 2.748 s |
| 521 | 114.8 km/h @15.67s | 16.397 | 19.154 | 2.757 s |
| 522 | 114.5 km/h @15.72s | 16.371 | 19.137 | 2.766 s |

**n=3 mean=2.757 s spread=0.018 s** (1197-1198 samples).

Notes:
- n=1 sanity was run516 (2.746s) before this baseline; consistent.
- Brake mode previously produced no motion on GT car due to missing shift taps (fixed in b70e503).
- Original-side 100->0 not captured (original harness start/input flake; AM2/T25 blocked).
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run520-522/`, `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/am2_port_brake_baseline_4monza.stdout`.
