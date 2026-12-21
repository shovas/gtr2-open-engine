# AM2 port coast ingear vs neutral (NGT Ferrari 360, clean windows, 2026-12-20)

4Monza, 03058_NGT_FERRARI_360.car, same harness (`am_brake.sh --mode coast`, accel 8+12s release 20s). Port-only breadth (3rd car).

## Clean-surface windows (all surf 0.0)

### 175->155 km/h

| condition | run | peak | dt | decel | surf bad/total |
|---|---|---:|---:|---:|---:|
| ingear (gear3) | 580 | 179.7 | 1.234 s | 4.408 m/s² | 0/26 |
| ingear (gear3) | 581 | 179.9 | 1.233 s | 4.412 m/s² | 0/26 |
| ingear (gear3) | 582 | 179.5 | 1.250 s | 4.392 m/s² | 0/26 |
| **ingear mean** |  | 179.7 | **1.239 s** (spread 0.017) | **4.404 m/s²** (spread 0.020) |  |
| neutral (gear0) | 590 | 174.0 | 3.066 s | 1.396 m/s² | 0/62 |
| neutral (gear0) | 591 | 173.2 | 2.983 s | 1.391 m/s² | 0/60 |
| neutral (gear0) | 592 | 172.7 | 2.850 s | 1.386 m/s² | 0/58 |
| **neutral mean** |  | 173.3 | **2.966 s** (spread 0.216) | **1.391 m/s²** (spread 0.010) |  |

### 170->150 km/h

| condition | run | peak | dt | decel | surf bad/total |
|---|---|---:|---:|---:|---:|
| ingear (gear3) | 580 | 179.7 | 1.284 s | 4.221 m/s² | 0/27 |
| ingear (gear3) | 581 | 179.9 | 1.266 s | 4.218 m/s² | 0/26 |
| ingear (gear3) | 582 | 179.5 | 1.267 s | 4.207 m/s² | 0/27 |
| **ingear mean** |  | 179.7 | **1.272 s** (spread 0.018) | **4.215 m/s²** (spread 0.014) |  |
| neutral (gear0) | 590 | 174.0 | 4.100 s | 1.366 m/s² | 0/82 |
| neutral (gear0) | 591 | 173.2 | 4.017 s | 1.364 m/s² | 0/81 |
| neutral (gear0) | 592 | 172.7 | 3.900 s | 1.362 m/s² | 0/79 |
| **neutral mean** |  | 173.3 | **4.006 s** (spread 0.200) | **1.364 m/s²** (spread 0.004) |  |

## Notes
- Both windows surf-0.0 clean for both conditions.
- 165->145: ingear surf-clean (bad 0) mean 1.394s/4.014 m/s² (sample-crossing); neutral surf-mixed (10-18/84-85 bad) mean 4.200s/1.324 m/s² — not promoted as clean comparison.
- Neutral decel ~0.32x ingear (175->155) / ~0.32x (170->150), consistent with GT3/SafetyCar direction (large drivetrain-drag component).
- Original-side comparison blocked. Port-only.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run580-582,590-592/`.
