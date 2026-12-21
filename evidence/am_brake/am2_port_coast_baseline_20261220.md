# AM2 port coast-down baseline (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3)

Source: clean road runs (same harness/settings).

- Harness: `scripts/am_brake.sh --engine port --mode coast --coast-gear ingear --veh 03064_NGT_PORSCHE_GT3.car` (4Monza default, accel 8+12, release at 20)
- Runs: 500, 502, 530 (n=3)

| run | peak | 165->145 dt | decel 165->145 | 130->110 dt | decel 130->110 | 120->100 dt | decel 120->100 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 500 | 181.4 km/h @20.53s | 1.520s | 3.655 m/s² | 2.067s | 2.695 m/s² | 2.233s | 2.472 m/s² |
| 502 | 182.6 km/h @20.58s | 1.524s | 3.645 m/s² | 2.017s | 2.712 m/s² | 2.233s | 2.441 m/s² |
| 530 | 183.0 km/h @20.60s | 1.524s | 3.646 m/s² | 2.000s | 2.765 m/s² | 2.183s | 2.451 m/s² |
| mean | 182.3 | 1.523s | 3.649 m/s² | 2.028s | 2.724 m/s² | 2.216s | 2.455 m/s² |
| spread | 1.6 | 0.004s | 0.010 m/s² | 0.067s | 0.070 m/s² | 0.050s | 0.031 m/s² |

Notes:
- Gear 3, thr=0, brk=0 in all measured windows.
- 165->145 uses script's interpolated crossing (am_brake parser); 130->110/120->100 use sample-crossing extraction (same method across runs).
- 100->80 shows more variance (noisier window) - not promoted as baseline.
- Original-side comparison blocked (original harness start/input flake; see mission blockers).
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run500/`, `run502/`, `run530/`.
