# AM2 port coast ingear vs neutral (SafetyCar, clean window, 2026-12-20)

4Monza, SafetyCar, same harness (`am_brake.sh --mode coast`, accel 8+12s release 20s). Port-only breadth (2nd car).

## Clean-surface window (all surf 0.0)

### 154->145 km/h

| condition | run | peak | dt | decel | surf bad/total |
|---|---|---:|---:|---:|---:|
| ingear (gear3) | 560 | 155.0 | 0.816 s | 3.211 m/s² | 0/18 |
| ingear (gear3) | 561 | 155.0 | 0.767 s | 3.220 m/s² | 0/16 |
| ingear (gear3) | 562 | 155.0 | 0.767 s | 3.220 m/s² | 0/17 |
| **ingear mean** |  | 155.0 | **0.783 s** (spread 0.049) | **3.217 m/s²** (spread 0.010) |  |
| neutral (gear0) | 570 | 154.9 | 1.250 s | 1.496 m/s² | 0/26 |
| neutral (gear0) | 571 | 154.9 | 1.200 s | 1.492 m/s² | 0/25 |
| neutral (gear0) | 572 | 154.9 | 1.184 s | 1.503 m/s² | 0/24 |
| **neutral mean** |  | 154.9 | **1.211 s** (spread 0.066) | **1.497 m/s²** (spread 0.012) |  |

## Notes
- Window selected for surf-0.0 cleanliness on both conditions. 152->142 and 150->142 were surf-clean for ingear but surf-mixed for neutral (9-10/31-37 samples bad) so not used for comparison.
- 154->145 is tight to peak (155.0) but clean and consistent across all 6 runs.
- Neutral decel is ~0.47x ingear in this window (same direction as GT3, where neutral ~0.35x ingear at 175->155/170->150). Different car/speed window — not directly comparable.
- Sample-crossing extraction. Port-only. Original-side comparison blocked.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run560-562,570-572/`.
