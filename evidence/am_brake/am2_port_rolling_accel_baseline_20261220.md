# AM2 port fixed-gear rolling accel baseline (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3)

Port-only, extracted from existing coast-harness accel phases (no new runs). Fixed gear, no clutch, throttle held.

- Source runs: 500, 502 (`scripts/am_brake.sh --engine port --mode coast --coast-gear ingear --veh 03064_NGT_PORSCHE_GT3.car`, accel 8+12s)
- Gear 3 stable throughout selected windows (verified per sample).

| window | run500 | run502 | mean | spread |
|---|---:|---:|---:|---:|
| 120->140 km/h | 1.300 s | 1.283 s | 1.292 s | 0.017 s |
| 130->150 km/h | 1.316 s | 1.350 s | 1.333 s | 0.034 s |
| 140->160 km/h | 1.416 s | 1.400 s | 1.408 s | 0.016 s |
| 120->150 km/h | 1.966 s | 1.983 s | 1.975 s | 0.017 s |

Notes:
- Fixed-gear (gear 3) rolling accel, no clutch/shift confound in window.
- n=2 only (extracted from G001 road runs); sufficient as port baseline, not a stat claim.
- Original-side comparison blocked (original harness flake).
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run500/telem.csv`, `run502/telem.csv`.
