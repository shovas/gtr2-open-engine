# AM2 port coast-down baseline (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3)

Source: clean road runs (same harness/settings).

- Harness: `scripts/am_brake.sh --engine port --mode coast --coast-gear ingear --veh 03064_NGT_PORSCHE_GT3.car` (4Monza default, accel 8+12, release at 20)
- Runs: 500, 502, 530 (n=3)

## Primary window (all surf 0.0)

| run | peak | 165->145 dt | decel 165->145 |
|---|---:|---:|---:|
| 500 | 181.4 km/h @20.53s | 1.520s | 3.655 m/s² |
| 502 | 182.6 km/h @20.58s | 1.524s | 3.645 m/s² |
| 530 | 183.0 km/h @20.60s | 1.524s | 3.646 m/s² |
| **mean** | 182.3 | **1.523s** | **3.649 m/s²** |
| **spread** | 1.6 | **0.004s** | **0.010 m/s²** |

165->145 uses script's interpolated crossing (am_brake parser). Gear 3, thr=0, brk=0. Telemetry surf_fl/fr/rl/rr all 0.0 in this window.

## Lower windows (surf-mixed, not promoted)

130->110 and 120->100 sample extractions show mixed surf values (right-side surf==2.0 present in large fractions; e.g. run500 23/42 and 36/46 samples). Per G001, surf==2 is **not** material attribution (can occur on-track), so this is not proof of off-road excursion; but it means the windows are not clean-surface-confirmed. Lower-window decel numbers omitted as baseline.

100->80 also noisy.

Original-side comparison blocked (original harness start/input flake).
Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run500/`, `run502/`, `run530/`.
