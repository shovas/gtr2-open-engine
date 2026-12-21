# AM2 port fixed-gear rolling accel baseline (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3)

Port-only, extracted from coast-harness accel phases (same harness/settings). Fixed gear, no clutch, throttle held.

- Harness: `scripts/am_brake.sh --engine port --mode coast --coast-gear ingear --veh 03064_NGT_PORSCHE_GT3.car` (4Monza, accel 8+12s)
- Gear 3 stable throughout selected windows (verified per sample).
- Runs: 500, 502, 530 (n=3)

| window | run500 | run502 | run530 | mean | spread |
|---|---:|---:|---:|---:|---:|
| 120->140 km/h | 1.300 s | 1.283 s | 1.234 s | 1.272 s | 0.066 s |
| 130->150 km/h | 1.316 s | 1.350 s | 1.317 s | 1.328 s | 0.034 s |
| 140->160 km/h | 1.416 s | 1.400 s | 1.366 s | 1.394 s | 0.050 s |
| 120->150 km/h | 1.966 s | 1.983 s | 1.917 s | 1.955 s | 0.066 s |

Notes:
- Fixed-gear (gear 3) rolling accel, no clutch/shift confound in window.
- n=3 confirmation (run530 added). Small spreads.
- Original-side comparison blocked (original harness flake).
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run500/telem.csv`, `run502/telem.csv`, `run530/telem.csv`.
