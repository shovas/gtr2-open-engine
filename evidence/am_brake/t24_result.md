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

## Next step to unblock

Find a reliable way to keep the original in neutral for the coast window without breaking the accel phase: e.g. confirm the F7/Auto-Shifting DIK binding actually toggles on this original install (and why it didn't here), or bind a keyboard Shift-Down and script a counted downshift ladder into neutral after the accel, or use a gear-select strategy the original honors. Then re-run n>=3 original neutral coasts and compute (a)/(b)/(c).
