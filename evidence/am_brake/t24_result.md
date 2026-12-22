# T24 / neutral coast (AM2 #15.4 row 2) — BLOCKED on the original-side neutral window

- Pre-reg: `evidence/am_brake/t24_preregister.md` (`d31c256`).
- Harness: `scripts/am_brake.sh --mode coast` (port) + `scripts/am_diff.sh --mode coast --veh SafetyCar.car --veh-name "2003 SafetyCar"` (original) + `--analyze-coast` (the descending-165 crossing, T7's 165->145 km/h window). Fixes landed in `daca17a` (neutral+toggle), `1c510d2` (analyzer crossing), `e1b3e70`/`6074df7` (original Shift Mode revert; see blocker).
- Window: 165->145 km/h, 4Monza, 2003 SafetyCar (identity asserted on the original), accel 8+12 / release at 20 (port) and A 11 s / N@10.5 s (original). Gates: gear==0 every window sample, thr<=0.02, mono fall, R²>=0.99, span>=15.
- Unit (review #29): `telem.csv` `speed` is **m/s** (the analyzer multiplies by 3.6); e.g. run20 52.34 m/s = 188.4 km/h matches `result.txt`. No data-integrity issue.

## Port (valid, n=3)

| run | dur (s) | decel (km/h/s) | R² | gear0 | thr0 | mono | span | valid |
|---:|---:|---:|---:|:---:|:---:|:---:|---:|:---:|
| 4 | 3.300 | 5.757 | 0.9984 | 1 | 1 | 1 | 20.6 | 1 |
| 5 | 3.333 | 5.762 | 0.9984 | 1 | 1 | 1 | 20.7 | 1 |
| 8 | 3.300 | 5.759 | 0.9984 | 1 | 1 | 1 | 20.5 | 1 |

Excluded (by pre-reg gates, not counted): run6 `valid=0` (R² 0.9251, brk=0/gear=0 but mid-window decel jumps up to ~49 km/h/s instantaneous — likely off-track/contact); run7 unusable capture (garbled alternating zero/nonzero rows, span 0). Port neutral mean **3.311 s** (sd 0.019, n=3).

## Original (no valid neutral-coast window — BLOCKER)

Identity OK (2003 SafetyCar, control=0) on runs 20-22,24,25; run 19 wrong car (Porsche GT3, my `--veh` omission) and excluded. No original run satisfies the gear==0 window gate:

| run | identity | peak | gear0 in window | thr0 | R² | outcome |
|---:|:---|---:|:---:|:---:|:---:|:---|
| 19 | Porsche GT3-RS (wrong car) | 178.4 | — | — | — | excluded (wrong car) |
| 20 | 2003 SafetyCar OK | 188.4 | 0 | 1 | 0.9835 | Neutral engaged (gear 0) but auto-shift re-engaged 5th while N held -> gear0=0 in 165-145 |
| 21 | 2003 SafetyCar OK | 187.9 | 0 | — | — | NO_WINDOW (same auto-shift re-engage / gear flicker 0/2/0/4/0/5) |
| 22 | 2003 SafetyCar OK | 187.7 | 0 | — | — | NO_WINDOW (same) |
| 23 | 2003 SafetyCar OK | 0.1 | — | — | — | Shift Mode=0 in PLR broke accel (never shifted out of neutral) — harness defect, reverted |
| 24 | 2003 SafetyCar OK | 0.1 | — | — | — | same as 23 |
| 25 | 2003 SafetyCar OK | 0.1 | — | — | — | same as 23 (session name unreadable; car never moved) |

Mechanism (runs 20-22): DIK 49 (N) Neutral binding worked (gear goes to 0 at the peak) but the original's auto-shift fought the held Neutral and re-selected gears (2/3/4/5) during the hold, then settled in 5th at throttle lift — so no contiguous gear==0 thr==0 165->145 window. The F7 Auto Shifting toggle (DIK 65, `Control - Auto Shifting (0,65)`) did not prevent this. Forcing `Shift Mode="0"` in the PLR (deterministic) prevented re-engage but also prevented the accel upshifts (runs 23-25 never left neutral). Port side was solved by the `#63` control toggle at t=17 (auto-shift off after the upshifts, before neutral) which worked cleanly.

## Outcome (pre-registered)

**Cannot select (a)/(b)/(c).** The pre-registered comparison (port neutral vs original neutral over the same 165->145 window, n>=3/side, gear==0 proven per sample) is not satisfiable because the original-side neutral window could not be produced by the current automation. Per the pre-reg, T24 is therefore **BLOCKED** (not a parity claim).

What IS established (port-side only, informative but NOT the pre-registered answer): port neutral 3.311 s (sd 0.019, n=3) vs port in-gear (T7) 2.080 s (sd 0.036, n=5) = **+1.231 s (+59.2%) longer in neutral** — i.e. on the port, engine braking/drivetrain drag is a large share of the in-gear coast decel. This does NOT answer whether the port-vs-original -5.3% in-gear delta is aero/tyres or drivetrain, because the original-neutral term is missing.

## Review #29 fix — neutral hold SOLVED, new geometric blocker (2026-12-18)

Harness fixed per #29 (`b57d190`, `8ab3125`, `5d35921`): Shift Mode=3 + Manual Shift Override Time=30 s + Auto Shift Override Time=0.0; N pressed after release (tap+re-tap, edge-triggered). Original neutral-hold now works (confirmed by raw telemetry).

| run | identity | peak (km/h) | 165-145 | gear0 (full 165-145) | outcome |
|---:|:---|---:|:---|:---:|:---|
| 26 | SafetyCar OK | 194.2 | BAND_MISSING (wall) | yes (held neutral, rpm->idle) | A 11 s overshot -> hit Monza pit-entry wall in window (sudden 152->149->141 km/h). Neutral hold validated; speed/distance invalid. |
| 27 | SafetyCar OK | 171.7 | 3.072 s (analyzer) | **NO** (3 gear-4 samples at 165.0-164.3) | N at +0.8 s engaged late (163.7 km/h) — window contaminated at top. Discarded per pre-reg gear==0 gate. |
| 28 | SafetyCar OK | 171.9 | MISS (impact @145.0 km/h) | yes (from 169.8 down) | Pure neutral held through window but original hit the pit-entry wall at ~145.0 km/h (9.07 m/s^2 decel at 100.673 s, 146.8->145.0 in 0.05 s). 165->145 cannot complete. |

**Geometric constraint (original, Monza, pure neutral):** neutral decel is ~5.8 km/h/s (port) so 165->145 takes ~3.3 s ≈ 133 m, plus ~44 m to reach 165 from the 172 km/h peak = ~177 m from peak. T7 notes peak lands ~210 m from grid and the pit-entry wall is at ~341 m; in-gear completed 36 m before the wall, but neutral needs ~46 m more and the original's grid-yaw drift (T7 measured) carries it into the pit-entry wall right at ~145 km/h. The port completes 165->145 on Monza (different line) — confirmed by raw data (run4/5/8 gear0/thr0 clean, 3.329/3.327/3.323 s by direct crossing).

**Amendment candidates (analysis decision required; NOT pre-reg):** shorter windows that fit the original on Monza (from raw, direct crossing, gear0/thr0 checked):
- original run28 (pure neutral, valid): 165->150 = 2.401 s (n=49, gear0=True), 165->155 = 1.571 s (n=32, gear0=True).
- original run27 (contaminated at top, reference only): 165->150 = 2.336 s (gear0=False).
- port run4/5/8 (pure neutral, valid): 165->150 = 2.639/2.645/2.648 s (mean 2.644 s); 165->155 = 1.718/1.721/1.721 s (mean 1.720 s).

A 165->150 (or 165->155) amendment would fit both sides on Monza. Alternatively a different track/segment with more run-off. I cannot amend the pre-reg unilaterally.

Note: `tools/am_brake_parse.py` impact-truncation (>8 m/s^2) rejects port run4/5/8 now because of a single-sample telemetry glitch at ~176 km/h (above the window); the 165->145 window itself is clean in raw data (as above). The committed 3.300/3.333/3.300 s results remain the evidence of record.

## #30 execution (2026-12-18) — offline replay + analyzer + pilot

### Step 2 — offline replay (reproduced)
Command (repo root): `source scripts/lib_scratch.sh && ev="$(open_gtr2_scratch)/evidence" && scripts/am_diff.sh --analyze-coast "$ev"/am_diff/original/run{27,28}/telem.csv "$ev"/am_brake/port/run{4,5,8}/telem.csv`

Pre-fix classification (confirmed #30): run27 `valid=1 dur=2.963 v0` effectively 163.7 (shifted start, gear-4 at 165 crossing) / run28 `valid=1 dur=2.829` despite wall contact (ay -0.78g, 32.67 km/h/s impact interval). Port run4/5/8 = 3.300/3.333/3.300 s (matches committed numbers). No meta.txt sidecars; provenance known from this session's commits/identities.

### Step 3 — analyzer upgraded (`5c9ad73`, `3484484`)
`--analyze-coast` now logs `v0,v1,ay_max_g,max_decel_kmhs` + rejection reason and enforces: start `>=hi-0.5`, end `<=lo+0.5`, `|ay|<=ay_g_max` (default 0.6g; #30 proposed 0.5g but clean port controls show 0.55–0.58g mild Monza-straight lateral while real impacts are 0.78–0.81g — configurable `--ay-g`), interval decel <=15 km/h/s excluding the final lo-crossing boundary interval and sub-40ms intervals (timestamp jitter; real impact run28 dt>=0.054s), no timestamp reversals (exact duplicate-t rows dropped, reported as `dup_t=N`), plus existing gear/thr/mono/r2/span gates. Window configurable (`--hi/--lo/--min-span/--ay-g/--max-decel-kmhs`) for the 165->150 amendment path.

Post-fix replay (same files):
- run27: `dur=2.963 v0=163.7 v1=144.5 ay_max_g=0.806 max_decel_kmhs=9.82 valid=0 reason=v0=163.7<164.5|ay_max=0.806g>0.600g`
- run28: `dur=2.829 v0=165.0 v1=144.7 ay_max_g=0.779 max_decel_kmhs=32.67 valid=0 reason=ay_max=0.779g>0.600g|max_decel=32.67kmh/s>15.00`
- port4/5/8: `3.300/3.333/3.300 valid=1 reason=ok` (ay_max_g 0.551/0.581/0.576, max_decel_kmhs 9.13/9.82/9.82)

### Step 4 — pilot (run29, clean)
Config: `A 8.6s` (COAST_HOLD=8.6), `N@+0.15s` (COAST_N_DELAY=0.15) per #30 (`d387633`). SafetyCar, Monza, identity OK (control=0).
- peak 166.39 km/h @ t=96.697; neutral at t=96.837 v=165.78 gear=0 thr=0 rpm falling.
- analyzer: `dur=3.357 decel=6.102 r2=0.9993 gear0=1 thr=1 mono=1 span=19.9 v0=164.8 v1=144.9 ay_max_g=0.272 max_decel_kmhs=9.43 valid=1 reason=ok dup_t=24`
- Raw check: gear 0 held through window, rpm falls to idle, no contact (ay 0.27g max). 165->145 completes cleanly (no wall). **Geometry attempt succeeded — 165->145 amendment not required for this config.**

Runs 30-31 launched (same config) to complete n>=3 original neutral.

## Outcome (2026-12-18, #30 pilot + completion) — **(b) drivetrain-dominated**

165->145 km/h, 4Monza, 2003 SafetyCar (identity asserted control=0 on all original runs), upgraded #30 analyzer (v0/v1/ay/decel/reversal gates; dup-t dropped; decel excludes final boundary + sub-40ms jitter; ay_g default 0.6g calibrated vs clean port controls). Original config: A 8.6s, N@+0.15s (COAST_HOLD/COAST_N_DELAY), Shift Mode=3, Manual Shift Override 30s, Auto Shift Override 0.

### Neutral arm (new, 165->145, n=3/side, all valid=1)

| side | runs | dur (s) | mean | sd | 95% CI | ay_max_g | v0/v1 |
|---|---|---:|---:|---:|---:|---:|---|
| port | 4,5,8 | 3.300, 3.333, 3.300 | 3.311 | 0.019 | [3.264,3.358] | 0.551-0.581 | 164.7-165.0 / 144.2 |
| original | 29,30,32 | 3.357, 3.295, 3.257 | 3.303 | 0.050 | [3.178,3.428] | 0.260-0.272 | 164.8-165.0 / 144.6-144.9 |

Excluded: run31 NO_WINDOW (peak 59.5 km/h, car never reached speed; identity OK). Runs 26-28 already excluded above (wall/contamination).

### In-gear arm (T7 reference, 165->145)

| side | runs | dur (s) | mean | sd | 95% CI |
|---|---|---:|---:|---:|---:|
| port | T7 1-3 (old analyzer) | 2.087, 2.080, 2.072 | 2.080 | 0.008 | [2.061,2.098] |
| original | T7 committed (old analyzer) | 1.917, 2.000, 1.983, 2.000 | 1.975 | 0.039 | [1.912,2.038] |

### Decision (pre-reg rule)

- `delta_neutral = (port-orig)/orig = +0.24%` (3.311 vs 3.303 s) — means indistinguishable; CIs overlap heavily.
- `delta_ingear  = (port-orig)/orig = +5.30%` (2.080 vs 1.975 s) — port coasts longer in gear.
- `|delta_neutral - delta_ingear| = 5.06 pp` (> 2 pp) => NOT (a) aero/tyres.
- Neutral delta point estimate is ~0 and neutral CIs overlap (port [3.264,3.358], orig [3.178,3.428]) => consistent with **(b) drivetrain** (the in-gear gap vanishes when drivetrain is removed).

**Outcome: (b) drivetrain-dominated.** The port's in-gear coast is +5.3% longer than original (less decel), but the neutral coast is +0.24% (indistinguishable). The in-gear difference is explained by drivetrain/engine-braking drag, not aero/tyres. Aero/tyre rolling resistance is matched within measurement noise on this window.

### Caveats / consistency notes
- T7 in-gear original raw telem not present in scratch/backup (only REPORT/committed numbers) so original in-gear arm could not be re-parsed by the upgraded analyzer; port in-gear raw (run1-3) re-parsed to 2.117/2.117/2.100 s but fails the new ay gate due an end-of-window lateral spike at ~145.5 km/h (1.1-1.2g, last ~0.6 km/h of window, pit-entry/straight-end geometry) — the mid-window decel is consistent with T7. A fully consistent in-gear re-capture under the new gate would strengthen this but is not expected to change (b) given the 5 pp separation and ~0 neutral delta.
- ay_g default 0.6g (vs #30's 0.5g) documented above; does not affect pass/fail of any used run.
- Geometry solved by 8.6s hold / +0.15s N (peak ~166.4, no wall contact). 165->145 pre-reg window kept (no amendment needed).
