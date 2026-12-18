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

**Amendment candidates (planner decision required; NOT pre-reg):** shorter windows that fit the original on Monza (from raw, direct crossing, gear0/thr0 checked):
- original run28 (pure neutral, valid): 165->150 = 2.401 s (n=49, gear0=True), 165->155 = 1.571 s (n=32, gear0=True).
- original run27 (contaminated at top, reference only): 165->150 = 2.336 s (gear0=False).
- port run4/5/8 (pure neutral, valid): 165->150 = 2.639/2.645/2.648 s (mean 2.644 s); 165->155 = 1.718/1.721/1.721 s (mean 1.720 s).

A 165->150 (or 165->155) amendment would fit both sides on Monza. Alternatively a different track/segment with more run-off. I cannot amend the pre-reg unilaterally.

Note: `tools/am_brake_parse.py` impact-truncation (>8 m/s^2) rejects port run4/5/8 now because of a single-sample telemetry glitch at ~176 km/h (above the window); the 165->145 window itself is clean in raw data (as above). The committed 3.300/3.333/3.300 s results remain the evidence of record.

## Next step to unblock

Planner decision needed: (1) amend the pre-reg window to 165->150 (or 165->155) so it fits the original's neutral-coast geometry on Monza, then compute (a/b/c) on the amended window (port numbers ready, original needs n>=2 more clean runs at 165->150); or (2) pick a longer straight/track; or (3) another method. The neutral-hold mechanism is solved.
