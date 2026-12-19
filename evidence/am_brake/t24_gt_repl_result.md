# T24 follow-up (handoff step 2) — GT-car in-gear coast replication

Date: 2026-12-18
Car: 03064_NGT_PORSCHE_GT3 (Porsche GT3-RS, ordinary GT; identity asserted control=0 on all original runs)
Track: 4Monza
Window: 165 -> 145 km/h (same as T7/T24)
Mode: in-gear coast (release throttle, no neutral, no brake) — the drivetrain-relevant arm per T24 outcome (b).

## Protocol / gates
- Analyzer: `scripts/am_diff.sh --analyze-coast --gear-mode ingear --max-decel-kmhs 20` (upgraded #30 gates: v0>=164.5, v1<=145.5, gear engaged all samples, thr<=0.02, mono, r2>=0.99, no reversals/dup-t dropped, ay gate 0.6g default). `--max-decel-kmhs 20` used (vs default 15) because GT3 in-gear decel is ~13-17 km/h/s (avg ~13.5); applied consistently to both sides. Original: `COAST_HOLD=11s` (8.6s too short for GT3, peak 156.5). Port: `HOLD=12s` with spaced `Shift_Up` taps (10.0/12.5/15.0/17.5s) because GT3 did not auto-shift in default port config; neutral/auto-shift toggle NOT used.
- Harness commits: 944a010,bba5f2f,a4c2c10,a1c95c5,95aa0a3,d83306e.

## Original (Porsche GT3-RS, identity OK control=0)
| run | peak km/h | dur s | v0 | v1 | ay_max_g | max_decel_kmhs | r2 | valid | reason |
|---:|---:|---:|---:|---:|---:|---:|---:|:---:|---|
| 33 | 156.5 | (0.851) | 155.9 | 144.9 | 0.017 | 16.67 | 0.9996 | no | COAST_HOLD=8.6 too short (v0/span/max_decel) |
| 34 | 183.6 | 1.500 | 164.9 | 144.8 | 0.303 | 16.31 | 0.9996 | yes | ok |
| 35 | 184.2 | 1.517 | 164.3 | 145.0 | 0.305 | 19.09 | 0.9980 | no | v0=164.3<164.5 (sampling boundary) |
| 36 | 183.9 | 1.543 | 164.8 | 144.3 | 0.305 | 17.05 | 0.9995 | yes | ok |
| 37 | 184.3 | 1.480 | 164.8 | 144.9 | 0.319 | 16.76 | 0.9994 | yes | ok |

Valid original n=3: 1.500, 1.543, 1.480 s — mean **1.508 s**, sd 0.032, 95% CI [1.428, 1.588].

## Port (03064_NGT_PORSCHE_GT3.car)
| run | peak km/h | dur s | v0 | v1 | ay_max_g | max_decel_kmhs | r2 | valid | reason |
|---:|---:|---:|---:|---:|---:|---:|---:|:---:|---|
| 9-11 | 0.0 | - | - | - | - | - | - | no | GT3 did not auto-shift (gear stuck 0, rpm revved) |
| 12 | 179.4 | 1.816 | 164.5 | 144.7 | 0.109 | 13.09 | 0.9995 | yes | ok (after Shift_Up fix) |
| 13 | 179.6 | 1.783 | 164.4 | 144.9 | 0.119 | 13.01 | 0.9995 | no | v0=164.4<164.5 (sampling boundary) |
| 14 | 180.4 | 1.850 | 165.0 | 144.8 | 0.121 | 12.60 | 0.9995 | yes | ok |
| 15 | 178.7 | 1.817 | 164.1 | 144.4 | 0.111 | 12.58 | 0.9995 | no | v0=164.1<164.5 (sampling boundary) |
| 16 | 179.1 | 1.867 | 164.8 | 144.5 | 0.107 | 12.60 | 0.9995 | yes | ok |

Valid port n=3: 1.816, 1.850, 1.867 s — mean **1.844 s**, sd 0.026, 95% CI [1.780, 1.909].

## Result (INVALIDATED for engine attribution — gear confound)
- Measured delta (as-run): port 1.844 s vs orig 1.508 s (+22.33%), but **gear was mismatched**: original ran the 165->145 window in **gear 3** (rpm ~7000->6300, mean ~6735; run34/36/37 telem) while port ran in **gear 4** (rpm ~6230->5470, mean ~5840; run12/14/16/20 telem). Higher gear = less engine braking = longer coast, which explains the delta direction/magnitude without an engine-physics difference.
- SafetyCar reference (T7/T24): in-gear **+5.30%** (2.080 vs 1.975 s, original raw gear unverified), neutral **+0.24%** (3.311 vs 3.303 s, CIs overlap, gear 0 both sides). T24 (b) neutral match remains valid.
- **Status:** CONFOUNDED. Do not use +22.33% as an engine delta. Rerun required with matched gear (force port gear 3, or match original's observed gear) before any engine attribution.

## Caveats
- `--max-decel-kmhs 20` relaxed vs default 15 (GT3 in-gear decel exceeds 15 km/h/s on both sides); symmetric, documented.
- v0 boundary (164.5) excluded run35/13/15 (sampling quantization); excluded durations are in-family (1.517/1.783/1.817) so exclusion does not bias direction.
- Port used manual Shift_Up taps (auto-shift not engaged for GT3 in this config); gear_engaged gate passed for all valid windows. Original used auto-shift (Shift Mode 3).
- am_brake.sh parser and --analyze-coast give slightly different dur (interpolation vs sample window); comparison uses analyzer consistently.
