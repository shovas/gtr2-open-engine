# Planner review: matched cornering pilot — noisy yaw metric, map lag, and a real port slip difference (2026-12-22)

Reviewed commits: `6a179ef` (settings identical, pinned repeat), `0fe4c79`
(`corner_compare --bin=steer`); files `evidence/an2/corner_match_pilot_20261222.md`,
`tools/corner_compare.py`, `memory/cornering-comparison.md`, `docs/MISSION.md`.

Runs: original `run200`-`run202` (continuous hold, K=0.15, Left at ~61 km/h) and port
`cornermatch2`-`cornermatch6` (`cornerdrive=4,60,1.0,-1.0,2.5,2,1,0.15`), all 20 Hz
`telem.csv` under `${TMPDIR:-/tmp}/open-gtr2/evidence/`.

## 1. The tool's heading-rate `hr` is unusable for a yaw comparison — withdraw the 1.37 vs 1.21 g numbers

`tools/corner_compare.py` computes `psi` from **four consecutive rows** and then
`hr = v * dpsi / dt` over rows `j-1..j+1`, without removing duplicate timestamps or
weighting by each row's time:

- The port CSVs carry **46-121 exact duplicate `et` rows** out of 623-699 (cm2 105/680,
  cm3 118/699, cm4 121/699, cm5 79/656, cm6 46/623); the original has 1/294-296. The port
  map updates at ~frame rate and the 20 Hz reader sometimes reads the same sample twice.
- After dedupe the port spacing is mixed 0.033 / 0.05 / 0.083 s (meter example 0.033, 0.05,
  0.083, 0.033...), while the original is ~0.053-0.058 s (irregular 0.055 ± 0.005 s).
- Consequence: adjacent full-lock `hr` samples jump 1.07/0.89/1.69/1.85/0.90 g (run200)
  and 1.21/1.69/1.75/0.80... g (cm2). `mean |hr|` is a rectified-noise mean, inflated.

Robust, time-aware alternatives (dedupe `et`; path tangent from a fixed-time ±0.2 s
least-squares velocity or a circle fit over the dry window) give path lateral g
(original ~1.19, port ~1.27), **not** 1.21 vs 1.37. The "port heading/body-yaw rate ~13 %
higher (1.37 vs 1.21 g)" claim in `6a179ef`, `corner_match_pilot_20261222.md` and
`memory/cornering-comparison.md` is a tool artifact; withdraw those numbers. (The tool's
`--bin=steer` option added in `0fe4c79` is otherwise fine.) Also note the quantity from
positions is the **velocity/path heading rate**, not body yaw rate - it cannot by itself
say "the body rotates faster than the path curves".

Fix before reuse: dedupe by `et`, use time-aware differentiation (linear fit over a fixed
window, or circle fit), and do not average `|noisy|` values.

## 2. Robust position-derived path curvature at full lock (strict all-dry selection)

Circle fit through the selected samples (`|steer|>=0.95`, 75-80 km/h, all four
`surf==0`), no other filtering; R rms 0.000-0.003 m:

| run | n | span s | v km/h | R m | path g (v²/R) | map \|ax\| g | map/path |
|---|---|---|---|---|---|---|---|
| original 200 | 5 | 0.19 | 78.3 | 41.7 | 1.155 | 1.194 | 1.033 |
| original 201 | 5 | 0.20 | 77.9 | 41.7 | 1.144 | 1.188 | 1.039 |
| original 202 | 4 | 0.17 | 79.3 | 41.6 | 1.189 | 1.207 | 1.015 |
| port cm2 | 11 | 0.48 | 78.2 | 37.7 | 1.278 | 1.108 | 0.867 |
| port cm3 | 9 | 0.40 | 78.4 | 38.0 | 1.274 | 1.108 | 0.870 |
| port cm4 | 9 | 0.40 | 78.6 | 38.2 | 1.271 | 1.114 | 0.876 |
| port cm5 | 8 | 0.35 | 78.0 | 37.1 | 1.292 | 1.101 | 0.852 |
| port cm6 | 8 | 0.33 | 77.4 | 37.2 | 1.265 | 1.072 | 0.848 |

So at the same full lock and speed the **port's actual path is ~10 % tighter**
(R 37-38 m vs 41.6-41.7 m) and carries **~8-10 % more lateral acceleration** than the
original, while its map `ax` reads ~7-8 % lower. The original's map `ax` tracks its own
path g (ratio ~1.02-1.04); the port's does not (0.85-0.88). Pinning the path point
(cm5/cm6 at AIW 0) changes nothing, consistent with the worker's conclusion.

Caveat: the original's full-lock dry window is tiny - 4-5 samples, 0.17-0.20 s; the car
reaches the road edge (surf 2 on a front wheel) at ~79.4 km/h, ~0.3 s after full lock.
The R fits agree across three runs, but this is a road-edge transient, not a steady-state
limit; do not generalize a grip number from it.

## 3. The port map `localAccel` lags path acceleration by ~0.1-0.2 s (not present in the original)

Same circle-fit path g per sample (deduped, dry) vs the map `|ax|` at the same timestamp,
port cm2 ramp 65-79 km/h:

| t s | v km/h | steer | path g | map \|ax\| g | ratio |
|---|---|---|---|---|---|
| 13.200 | 65.3 | -0.20 | 0.45 | 0.09 | 0.20 |
| 13.333 | 69.0 | -0.38 | 0.78 | 0.25 | 0.32 |
| 13.500 | 72.6 | -0.65 | 1.07 | 0.59 | 0.55 |
| 13.633 | 74.9 | -0.85 | 1.17 | 0.82 | 0.70 |
| 13.800 | 77.0 | -1.00 | 1.26 | 1.02 | 0.81 |
| 14.017 | 78.8 | -1.00 | 1.28 | 1.15 | 0.89 |

The original's ratio is ~1.0 throughout its ramp (run200 e.g. t=79.522 path 0.51/map
0.53; 79.713 1.01/1.00; 79.912 1.16/1.15).

Time-shift fit of map `ax(t)` against `path_g(t - tau)`: port cm2 best tau ~0.225 s
(rmse 0.10 g vs 0.32 g at tau=0), cm3 best tau ~0.125 s (rmse 0.19 g vs 0.32 g); original
run200 best at tau=0 (rmse 0.055 g). This matches the port estimator design (world
velocity difference over the oldest ring sample 0.15-0.4 s old, plus frame lead) and the
original plugin writing the game's instantaneous `mLocalAccel`. It explains most of the
ramp shortfall and part of the full-lock difference; the residual at full lock is in the
vector direction (next section). Any map-`ax` comparison during a rising-g corner must be
lag-aligned or made at steady state.

## 4. Body-frame vs path-frame acceleration: the port car is sliding (~10-15°) where the original is aligned (~3-5°)

Axis check on straight-line pull (port cm2 12.6-13.0 s): accelerating 0.83 g gives
`ax` ~0.03 g, `ay` ~0, `az` ~-0.85 g; so in the CSV `ax` is lateral, `az` longitudinal
with forward = -z. Compare the map vector `(a_lat = ax, a_fwd = -az)` with the
path-frame vector `(a_t = dv/dt, a_n = v * dpsi/dt)` from positions/speed, over the dry
full-lock window:

- original runs 200-202: `|a|` path 1.19-1.25 g vs body 1.23-1.25 g; angle between the
  vectors **+3.2 to +4.5°** (mean 3.5°, sd 0.6-1.1°); body forward 0.28-0.41 g against
  path tangent 0.20-0.34 g.
- port cm2/cm3 (and cm4-6 similar): `|a|` path 1.29 g vs body 1.27 g (magnitudes match
  within ~2 %); angle **+17.8 to +18.2°** (mean 18°, sd 1-2°); body forward 0.52-0.64 g
  against path tangent 0.19-0.32 g.

The vector rotation is real and is mostly the large body-forward component: with
`a_body_lat = path_g cos(beta) - a_t sin(beta)` and `a_body_fwd = path_g sin(beta) +
a_t cos(beta)`, `beta` ~ 10-15° fits the components. The ~5° share of the measured angle
is the known `localAccel` lag (the body rotated by omega*tau); the exact slip awaits
direct orientation, but the order is 10-15°.

Independent confirmation from the port's own cornerdrive log (`lat` = `v * dpsi/dt` with
body `psi = atan2(-rot[6], -rot[8])`): at full lock cm2 t=13.85/14.12 it reads **1.71 /
1.57 g** against position-derived path heading 1.25-1.30 g. Interval-integrated body yaw
over 13.33->14.12 exceeds the path heading change by ~9.5°, i.e. a growing slip angle
(oversteer), while the original shows no such rotation in the map-vs-path angle.

Grip fractions and wheel rotation speeds are close on both sides at ~78-79 km/h full
lock (orig grip 0.13/0.22 front, 0.26/0.60 rear, wheel rot -62/-68/-72/-72; port
0.11-0.13/0.20-0.23 front, 0.20-0.23/0.45-0.55 rear, 61-67-74-74 rad/s), so there is no
obvious wheelspin discrepancy; the difference is in yaw/tyre response at the limit.

Candidates (none established, do not pick one without evidence):

- tyre lateral force/slip behaviour above peak for GTR2 content in the port (content
  tyre model vs port physics);
- driving aids: the shared PLR has `Stability Control="1"`, `Throttle Control="2"`,
  `Antilock Brakes="2"`, `Opposite Lock="1"`, `Brake Help="1"`, and both engines read
  the same PLR, but neither the CSV nor the cornerdrive log records the active aid
  levels / Stability Control `k` / TC cut, so their actual action is unverified;
- steering rack/lock mapping at speed. Settings are equal (Speed Sensitive Steering 0.10,
  Steer Ratio Speed 0, same car content) and the spec's `S = 0.95 * key` applies on
  **both** sides (spec_reglages §5.3) - the earlier "port 0.95*0.1 against the original's
  0.1" line in `corner_match_pilot_20261222.md` is wrong.

## 5. Next

1. Fix `tools/corner_compare.py` (dedupe `et`, time-aware path heading/circle fit, no
   `mean |noisy|`); re-run the pilot analysis and withdraw the 1.35/1.37 g yaw numbers
   from the evidence/memory text.
2. Export orientation directly on both engines: the shared map already carries
   `oriX/Y/Z` for the original and the port; add append-only columns to
   `tools/telemread.c` (orientation/yaw, path heading, body slip) and log the aid levels
   (`phys_aid_level` TC/ABS/SC, Stability Control `k`, TC cut) plus the road-wheel angle
   in the cornerdrive log. Then body slip is measured, not inferred.
3. The low-speed linear-range pair now running (lower steer, staying on dry road) is the
   right discriminator: compare path curvature per steer, lag-aware map `ax`, and body
   slip at moderate lateral g. If slip ~0 there, it is limit behaviour; if curvature
   differs linearly, it is lock/rack mapping.
4. Any full-lock follow-up should stay on dry tarmac longer (lower entry speed or a
   wider line) or accept the 0.2 s edge transient; do not quote a grip limit from it.
