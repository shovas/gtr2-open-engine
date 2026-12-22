# Review: cornering original corner arm — runs 116-119 / 123-125 are off-road (invalid), steer sign is opposite (2026-12-21)

Author: reviewer, read-only analysis of `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run{116,117,118,119,123,124,125,134}/telem.csv`
against `evidence/am_brake/t_cornering_original_result.md` and `t_cornering_original_arm_attempts.md`.
Also read: `game/stepin.c:285-320, 437` (port steering sign), `game/main_drive.c:332-337` (forced input),
`game/rfmap.c:215` (what the port writes as `unfilteredSteering`).

## 1. All seven "valid" original windows contain GRASS samples

The maneuver is full steering lock (the original's Left key gives `steer = -1.000`) from a ~100-105 km/h
start on a 4Imol straight. Full lock at that speed leaves the road within ~1.2-1.5 s: the `surf_*` columns
(the original plugin's per-wheel surface class, the same enum as the port's: 0 DRY, 2 GRASS) go from
`0000` to `2000/2225/2222` while the speed collapses (100 -> 60 km/h in ~0.5 s on the grass). Recomputed
over the exact windows quoted in `t_cornering_original_result.md`:

| run | window (s) | quoted a_lat / r | non-DRY samples | first non-DRY |
|---|---|---:|---:|---:|
| 116 | 80.16-81.15 | 1.315 g / 61.7 m | **4/21** | 80.99 |
| 117 | 80.26-81.25 | 1.203 g / 67.8 m | **6/21** | 81.00 |
| 118 | 80.12-81.07 | 1.071 g / 73.5 m | **6/21** | 80.83 |
| 119 | 82.17-83.16 | 0.850 g / 94.7 m | **9/22** | 82.85 |
| 123 | ~81.6-82.7 | 0.899 g / 69.3 m | **12/17** | ~82.0 |
| 124 | ~79.7-80.7 | 0.864 g / 77.6 m | **15/21** | 80.00 |
| 125 | ~80.1-81.1 | 1.106 g / 62.8 m | **13/21** | 80.48 |

Every accepted window straddles the road edge; most are majority grass. The Kasa fit of x,z over a
transition from tarmac to grass and sliding is not a lateral-grip number — the 0.24-0.47 g spread is
the surface transition. **Verdict: no valid original corner datum yet; the seven values are to be
withdrawn.** (Run 134, in flight at 15:17, shows the same pattern: `surf 2222` at steer +1.5 s.)

The parser gate in `am_diff.sh --mode corner` checked speed target and "spiral rejection" (vspan) but
**not the surface**. Add the same DRY gate the port arm already has (cornering §3): every sample in the fit
window must have all four wheels `surf == 0`, and exclude ±0.5 s around any class change; a window
failing it is invalid, not "adjust later". A path-distance bound (the port stops at 3 m off the AI
path; the AIW `wp_width` gives the real road edge) is a useful second gate for the original CSV too.

## 2. The two arms steered in opposite directions

- Original: the harness presses **Left**; the original CSV reads `steer = -1.000` → negative = left.
- Port: `game/stepin.c` builds the steering axis as right - left (`{SI_STEER_RIGHT, SI_STEER_LEFT}`,
  "The filtered steering is kept as right - left"), and a forced test input goes straight through
  (`main_drive.c:334 f.forced_v[0] = in->steer` → `stepin.c:437 g_u[R_STEER] = f->forced_v[0]` →
  `out->steer` = `g_steer_input` = `unfilteredSteering`). So `cornerdrive` **STEER = +0.35 is + right**,
  despite the comment in `main_drive_tests.c` saying "(signed, + left)".

The port arm therefore drove a right-hand arc where the original drove a left-hand full-lock turn (a
different corner, different road, different runoff). Fix the comment; and match the direction — either
the port uses negative STEER to match the original's Left key, or the original presses Right (and verify
the direction on the track, not just the sign).

## 3. The port arm itself is valid but is not a grip number either

`t_cornering_port_result.md`: n=3, 0.729 g, spread 0.011, DRY throughout, 50.0 -> 75.4 km/h, steer 0.35,
throttle 0.6, 2 s. This is a clean, pre-registered port-internal arc, but lateral g rises from 0.58 g to
0.83 g during the hold because the speed rises (v²/R at R ≈ 54 m): it is a kinematics trace of a
moderate-steer acceleration, not the car's grip limit, and has no counterpart on the original side.
Keep it as the port reference trace; do not call the row measured from it.

## 4. Comparability requirements for a real corner row

1. **Same input, same direction, same speed, same place.** The original's key is binary full lock, so
   the port should also use full lock (`STEER = -1.0` to match Left, if strict sign parity is wanted) —
   or, if the original uses a pulsed-steer duty cycle to hold an intermediate angle, the port replays
   the same pulse pattern. Entry speed and steer-onset point identical (anchor both to a live 100 km/h
   or 70-80 km/h crossing at the same path point).
2. **Same instrument.** The port cornering runs (measure_n1..3) saved no shared-map CSV (`measure_n1/`
   has only autotest/log/cache/UserData). Make the port cornering runs record `telem.csv` (the port's
   `rfmap` + `telemread` already does this for am_brake) and run **one** offline analysis on both 20 Hz
   CSVs (same smoothing, same DRY/path gates). Do not compare the port's 10 Hz `v·dψ/dt` log with a
   1 s Kasa circle fit on the original.
3. **A maneuver that stays on DRY.** Full lock from ~100 km/h cannot stay on the straight; reduce the
   speed (e.g. 70-80 km/h) and use a **step-steer transient**: both sides at the same start point and
   speed, all wheels DRY, full lock at the same path point; compare the lateral-g trace over the samples
   from steer onset until the first non-DRY sample (time-to-peak, peak |a_lat|, a_lat at +0.5 s / +1.0 s,
   speed loss) — computed identically from x,z + speed. If a sustained number is wanted, test a
   pulsed-steer duty cycle on the original (the implementation's pulsed throttle already held speed to ±0.03)
   and replay the same PWM in `cornerdrive`; or add a speed-hold to `cornerdrive` to sustain a steady
   arc on DRY.
4. **Same car:** original identity confirms `Porsche GT3-RS` = `03064_NGT_PORSCHE_GT3.CAR` (`run134`
   stdout) — the port arm uses the same file; keep the identity assert in every original run.
