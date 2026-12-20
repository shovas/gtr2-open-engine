# AM2 port coast-down baseline (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3)

Source: clean road runs from G001 §3.4 (same harness/settings).

- Harness: `scripts/am_brake.sh --engine port --mode coast --coast-gear ingear --veh 03064_NGT_PORSCHE_GT3.car` (4Monza default, accel 8+12, release at 20)
- Runs: 500, 502 (n=2)

| run | peak | 165->145 dt | decel 165->145 | 130->110 dt | decel 130->110 | 120->100 dt | decel 120->100 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 500 | 181.4 km/h @20.53s | 1.520s | 3.655 m/s² | 2.067s | 2.695 m/s² | 2.233s | 2.472 m/s² |
| 502 | 182.6 km/h @20.58s | 1.524s | 3.645 m/s² | 2.017s | 2.712 m/s² | 2.233s | 2.441 m/s² |
| mean | 182.0 | 1.522s | 3.650 m/s² | 2.042s | 2.704 m/s² | 2.233s | 2.457 m/s² |

Notes:
- Gear 3, thr=0, brk=0 in all measured windows.
- 100->80 shows more variance (2.592 vs 3.006 m/s²) - noisy.
- Original-side comparison blocked (original harness start/input flake; see mission blockers).
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run500/`, `run502/`.
