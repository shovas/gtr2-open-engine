# AM2 port coast ingear vs neutral (clean-surface windows, 2026-12-20)

4Monza, 03064_NGT_PORSCHE_GT3, same harness (`am_brake.sh --mode coast`, accel 8+12s release 20s). Port-only.

## Clean-surface windows (all surf_fl/fr/rl/rr == 0.0)

### 175->155 km/h

| condition | run | peak | dt | decel | surf bad/total |
|---|---|---:|---:|---:|---:|
| ingear (gear3) | 500 | 181.4 | 1.400 s | 3.957 m/s² | 0/29 |
| ingear (gear3) | 502 | 182.6 | 1.450 s | 3.924 m/s² | 0/30 |
| ingear (gear3) | 530 | 183.0 | 1.400 s | 3.936 m/s² | 0/30 |
| **ingear mean** |  | 182.3 | **1.417 s** (spread 0.050) | **3.939 m/s²** (spread 0.033) |  |
| neutral (gear0) | 545 | 178.5 | 4.033 s | 1.376 m/s² | 0/81 |
| neutral (gear0) | 546 | 178.3 | 3.984 s | 1.378 m/s² | 0/81 |
| neutral (gear0) | 547 | 178.5 | 4.083 s | 1.379 m/s² | 0/82 |
| **neutral mean** |  | 178.4 | **4.033 s** (spread 0.099) | **1.378 m/s²** (spread 0.003) |  |

### 170->150 km/h

| condition | run | peak | dt | decel | surf bad/total |
|---|---|---:|---:|---:|---:|
| ingear (gear3) | 500 | 181.4 | 1.433 s | 3.775 m/s² | 0/30 |
| ingear (gear3) | 502 | 182.6 | 1.550 s | 3.774 m/s² | 0/32 |
| ingear (gear3) | 530 | 183.0 | 1.483 s | 3.783 m/s² | 0/30 |
| **ingear mean** |  | 182.3 | **1.489 s** (spread 0.117) | **3.777 m/s²** (spread 0.009) |  |
| neutral (gear0) | 545 | 178.5 | 4.117 s | 1.331 m/s² | 0/83 |
| neutral (gear0) | 546 | 178.3 | 4.150 s | 1.330 m/s² | 0/84 |
| neutral (gear0) | 547 | 178.5 | 4.183 s | 1.334 m/s² | 0/85 |
| **neutral mean** |  | 178.4 | **4.150 s** (spread 0.066) | **1.332 m/s²** (spread 0.004) |  |

## Notes
- Both windows selected to be fully surf-0.0 clean (verified per-sample). Resolves surf-mixed caveat of earlier 165->145 neutral comparison.
- Neutral decel is ~0.35x ingear in both windows => large drivetrain-drag component in ingear coast. Directionally consistent with T24.
- Sample-crossing extraction (same method across runs). Not script-interpolated.
- Original-side comparison blocked (original harness flake). Port-only.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run500,502,530,545,546,547/`.
