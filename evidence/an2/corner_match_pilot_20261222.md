# Matched corner pilot: original vs port with the continuous hold and the steer ramp (2026-12-22)

First matched corner run after the harness hold was restored (`scripts/am_diff.sh`: continuous
hold by default) and `cornerdrive` gained the `RAMP_K` steer ramp. One run per side; a pilot, not
a verdict.

## Design (same content, same maneuver)

- Original (run200, `--mode corner --veh 03064_NGT_PORSCHE_GT3.car --hz 20`,
  `ORIG_KEYBOARD_STEER=0.15 ORIG_CORNER_KMH=60 ORIG_CORNER_HOLD=2`): A held from the grid,
  Left key pressed at 60.8 km/h, held 2 s, brake. Profile edited to the same car the port runs
  (Porsche GT3-RS), field 0.
- Port (`cornerdrive=4,60,1.0,-1.0,2.5,2,1,0.15`): car placed at AI path point 4 (the original's
  ramp-start point, AIW 4 at (-286.7, 407.0)), full throttle in gear 1 to 60 km/h, then the
  10*0.15/s steer ramp to full lock, held.
- Analysis: `tools/corner_compare.py --hold=2.0 --vmin=60` on both 20 Hz CSVs - all-wheels-dry
  samples only, heading rate from x,z (0.2 s central difference) x speed.

## Result

- **The continuous hold works**: the original's steer ramps -0.04 / -0.21 / -0.49 / -0.78 / -1.00
  over ~0.7 s = the 10*0.15/s law, then holds -1.000. The port ramps -0.08 / -0.45 / -0.85 /
  -1.00 over 0.77 s. Both windows are all-dry (original ~0.9 s to 78.7 km/h, port ~1.1 s to
  80 km/h).
- **Speed bin 70-80 km/h** (mean |steer| / mean |heading-rate lat| / mean |map ax|):
  original 0.80 / 1.14 / **1.10 g**; port 0.85 / 1.25 / **0.99 g**.
- **At full lock, matched speed** (~78 km/h): map ax original 1.167 (77.2) / 1.183 (78.2) /
  1.207 (78.7) g; port 1.063 (77.4) / 1.135 (78.5) / 1.173 (79.1) g - the port reads ~4-9 %
  lower over that band.
- The old circle-fit gate still reports `valid=NO` for the original (vbar 52 km/h, vspan
  0.342): it was designed for the release-then-steer maneuver and counts the pre-ramp
  acceleration; the raw per-sample analysis above is the right instrument for this ramp design.

## n=3 per side (runs original 200-202, port cornermatch2-4)

Same recipe every run; original steer onset 60.8 / 61.6 / 60.9 km/h, port entry 60.3 / 60.8 /
60.8 km/h; every window all-dry.

At **full lock (|steer| >= 0.95), matched 75-80 km/h**, mean map ax:
original **1.196 g** (1.194 / 1.188 / 1.207, spread 0.010) vs port **1.110 g** (1.108 / 1.108 /
1.114, spread 0.003) - the port reads **7.2 % lower**. The same samples' heading-rate lateral g:
original ~1.21 g mean (1.278 / 1.278 / 1.073, noisy), port ~1.37 g (1.370 / 1.326 / 1.400).

So the three runs repeat the pilot's picture: the port's *map* lateral g is consistently a few
percent lower, while its *body-yaw* lateral g is consistently higher. Two recorded candidates,
not a verdict: (1) the port's map ax is a 0.15-0.4 s window average while the original's plugin
writes the game's instantaneous mLocalAccel, so a rising yaw under-reads in the port by
construction; (2) the port's car may rotate more than its path curves (slip/oversteer) or its
steering lock may differ - the lock settings were not compared. The earlier 0.729 g port arc
remains a moderate-steer number, not a limit number.

## Steering settings check and the pinned repeat (2026-12-22)

**Settings are identical by construction.** The port's `settings_load` reads the same
`UserData/<player>/<player>.plr` the original does (`game/settings.c:708`),
so both sides run Speed Sensitive Steering 0.1, Steer Ratio Speed 0 (disabled), and the
corner runs' Keyboard Steering 0.15 / Steering Help 0. The port's effective coefficient is
`0.95 * 0.1 = 0.095` against the original's 0.1, and the steering lock comes from the same
car content. The lock/sensitivity explanation for the yaw-rate gap is therefore closed.

**Pinned path point** (the port placed at AIW 0 so 60 km/h lands by point 4; corner entry
(-281.6, 409.5) against the original's ramp start (-286.2, 404.3)): 2 more port runs,
cornermatch5/6. At full lock, 75-80 km/h: map ax 1.101 / 1.072 g, heading-rate 1.362 / 1.321 g.
Over all five port runs the means are map ax ~1.10 g and heading rate ~1.35 g, against the
original's 1.196 g map and ~1.21 g heading rate. The picture is unchanged by pinning the point:
the port's map lateral g is ~8 % lower while its body-yaw rate is ~12 % higher.

The yaw gap is a candidate **real** difference (the port's body rotates faster than its path
curves at the limit - a growing slip angle / oversteer), not a map-estimator artefact (it comes
from positions, not from localAccel). It is not yet attributed: the next discriminator is a
lower-speed, linear-range steer where no tyre saturation is expected - a lock difference would
show there too, a grip/balance difference only at the limit.

## Linear-range discriminator (2026-12-22, re-analyzed with the fixed tool)

Partial lock, matched by the steer command, to separate a lock/geometry difference from a
limit-behaviour difference:

- Original runs 203-204: `ORIG_KEYBOARD_STEER=0.05`, Left pressed at 53.6 / 52.7 km/h, held 1.2 s
  (u reaches ~0.53).
- Port runs 7-8: `cornerdrive=0,53,1.0,-0.6,1.2,2,1,0.05` (both complete the hold, dry).
- Analysis: `tools/corner_compare.py` after the review's fix (dedupe `et`, local quadratic fit
  of x(t),z(t) over +-0.2 s of dry samples for path curvature, signed map mean, lag fit).

Steer-binned comparison (mean km/h / path g / mean map ax), bins 0.1-0.6:

| |steer| | original 203 / 204 | port 7 / 8 |
|---|---|---|
| 0.1-0.2 | 65/0.35/+0.33, 64/0.33/+0.32 | 64/0.35/+0.12, 63/0.30/+0.11 |
| 0.2-0.3 | 70/0.68/+0.68, 70/0.59/+0.62 | 70/0.62/+0.31, 69/0.61/+0.29 |
| 0.3-0.4 | 75/1.09/+0.96, 75/0.94/+0.95 | 75/1.01/+0.64, 74/0.97/+0.58 |
| 0.4-0.5 | 78/1.14/+1.12, 78/1.09/+1.11 | 80/1.29/+1.04, 79/1.24/+1.00 |
| 0.5-0.6 | 80/1.28/+1.17, 80/1.27/+1.18 | 82/1.30/+1.15, 82/1.32/+1.15 |

- **Path g matches at moderate steer** (0.1-0.4, matched speeds within ~1 km/h): 0.35 vs 0.35/0.30,
  0.68/0.59 vs 0.62/0.61, 1.09/0.94 vs 1.01/0.97. No rack/lock-mapping difference is visible in
  the linear range.
- **Above 0.4 the port pulls ahead** (0.4-0.5: 1.24-1.29 vs 1.09-1.14 at 78-80 km/h, ~12 %), the
  same direction as the full-lock result - it emerges as the tyres approach the limit, which
  supports limit behaviour over a linear mapping difference. Still n=2 per side, not a verdict.
- The port's map ax remains below its path g in the ramp (map/path 0.76 vs the original's
  0.94-1.00), with best lag tau +0.25 / +0.27 s on the port and +0.06 / -0.02 s on the original -
  the documented window-average lag, not a response difference.

## What this does and does not say

The two engines now agree within ~10 % on the lateral g carried at matched speed and matched
steer during the ramp - the first same-quantity corner comparison with a deterministic steering
source on the original. It does **not** establish a grip verdict: n=1 per side, the port corners
~20 m further down the same straight (placement point 4 at 0 km/h), the steering-lock settings
were not compared, and the position-derived heading rate is noisy (it swings 0.8-1.5 g between
samples while the map ax is smooth). The port's body-yaw heading rate at full lock reads higher
than its own map ax (1.6-1.7 vs ~1.1 g), which the original's window does not show as strongly -
recorded, not explained.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run200/`,
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/cornermatch2/`,
`${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/origcorner200.stdout`.

## Planner review correction (2026-12-22) — see `cornering_review_20261222.md`

- The 1.21 vs 1.37 g heading-rate / "+12-13 % yaw" numbers above are **withdrawn**: they
  come from `tools/corner_compare.py`'s `hr`, computed from 4 raw rows without removing
  duplicate `et` timestamps or weighting uneven spacing (port CSVs have 46-121 duplicate
  rows), then `mean |hr|` of rectified noise. They are not body-yaw measurements (positions
  give velocity/path heading).
- Robust circle fit over the strict dry full-lock window: original R 41.6-41.7 m / path g
  1.14-1.19 g vs port R 37.1-38.2 m / path g 1.27-1.29 g - the port's path is ~10 % tighter
  and carries ~8-10 % MORE path g, while its map ax is ~7-8 % lower.
- The port map `localAccel` lags path acceleration by ~0.1-0.2 s in the ramp; the remaining
  full-lock difference is a real body-frame rotation: the port's map-vs-path acceleration
  vector angle is ~+18 deg (implied ~10-15 deg growing body slip) vs ~+3-5 deg on the
  original, matching the port's own cornerdrive body-yaw log (1.66-1.71 g vs path
  1.25-1.30 g). The port car is sliding at full lock; the original is aligned. Candidates:
  limit tyre response, aid action, steering rack mapping - none established.
- Speed Sensitive Steering uses S = 0.95 x key on **both** sides (`spec_reglages` §5.3):
  the "port 0.95*0.1 against the original's 0.1" line is wrong. Settings are equal; equal
  settings do not prove a equal road-wheel angle at speed.

## Follow-up: slip measured directly (2026-12-22) - the inferred 10-15 deg is withdrawn

`tools/telemread.c` now appends `yaw_deg,slip_deg` (from the map's oriZ and localVel; the
port's oriX/Y/Z write was also corrected to axis rows, matching `mb_to_local`), and
`cornerdrive` logs the front wheel angle and aid levels. The original's plugin fills the same
map fields, so the same reader measures both.

Full lock, 75-80 km/h, all-dry (mean over the selected samples):

| side | runs | n | path g | map ax | slip deg |
|---|---|---|---|---|---|
| original | 205, 206 | 5, 2 | 1.134, 1.195 | 1.175, 1.191 | **-4.9, -4.9** (range -5.5..-4.0) |
| port | 9, 10 | 8, 9 | 1.251, 1.267 | 1.097, 1.108 | **-6.4, -6.6** (range -7.8..-4.7, growing) |

So the port's body slip is ~1.5 deg larger than the original's (and growing), NOT the 10-15
deg inferred from the acceleration-vector rotation: that rotation is dominated by the large
forward acceleration under full throttle (port az -5.2..-6.6 m/s2, a_fwd ~0.5-0.7 g), which the
inference treated as slip. The port's path is still ~8 % tighter with ~8 % more path g at the
same steer, and its map ax still ~7 % lower (the documented window lag).

## Full-lock dry-window limit and direct slip (2026-12-22)

The original's all-dry full-lock window stays tiny (1-5 samples) whatever the entry speed,
throttle state or hold:

| pair | recipe | original n | original slip | port n | port path g | port slip |
|---|---|---:|---:|---:|---:|---:|
| runs 205/206 vs cm9/10 | 60 km/h, throttle held | 5, 2 | -4.9, -4.9 | 8, 9 | 1.251, 1.267 | -6.4, -6.6 |
| runs 207/208 vs cm11/12 | 50 km/h, throttle held | 2, 3 | -4.0, -3.9 | 8, 8 | 1.246, 1.262 | -6.3, -6.6 |
| runs 209/210 vs cm13/14 | 50 km/h, coast (`ORIG_CORNER_COAST=1`) | 1, 3 | -0.6, -0.9 | 6, 6 | 1.338, 1.338 | +1.8, +1.5 |

- Cause of the short original window: the original starts ~2.7 m off the racing line
  (half-width ~3.2 m), so a LEFT turn has ~0.5 m of tarmac margin. The port is placed on the
  line. Lower entry speed does not help because the throttle still reaches ~70 km/h before
  full lock.
- The original's path g from 1-3 samples is not trustworthy (a 3-parameter fit on 1-3
  points); only its direct slip column is usable. The port's slip is ~2.3-2.5 deg more
  negative than the original's in both the throttle and the coast pair, and both engines
  shift toward positive slip when coasting (original -4.9 -> -0.6/-0.9, port -6.5 -> +1.5/+1.8).
- A right-turn pair (the other side leaves ~6 m) is the next test of whether a steady window
  is obtainable at all; `ORIG_CORNER_KEY=right` added for it.

## Right-turn pair: a steady full-lock window, and path g matches (2026-12-22)

Turning RIGHT (the side with ~6 m of margin) finally gives a usable window: `ORIG_CORNER_KEY=right`,
original runs 211-212 (K=0.15, Left/Right 2 s, A held), matched port runs 15-16
(`cornerdrive=4,60,1.0,+1.0,2.5,2,1,0.15`). Whole-window Kasa circle fit over the all-dry
full-lock samples at >=70 km/h:

| side | run | n | v km/h | R m | path g | map ax g | slip deg |
|---|---|---:|---:|---:|---:|---:|---:|
| original | 211 | 18 | 79.9 | 38.68 | 1.297 | -1.229 | +4.6 |
| original | 212 | 19 | 82.2 | 40.97 | 1.297 | -1.227 | +4.5 |
| port | 15 | 6 | 78.3 | 37.91 | 1.272 | -1.094 | +6.0 |
| port | 16 | 9 | 78.7 | 37.56 | 1.297 | -1.104 | +6.4 |

- **Path lateral g agrees within ~2 %** (original 1.297 both, port 1.272 / 1.297) at matched
  speed and full lock. The earlier "port ~10 % tighter path / +8 % path g" reading rested on
  the original's LEFT-turn windows of 4-5 samples over 0.2 s; the right-turn windows are 18-19
  samples over ~0.9 s. This supersedes that reading on reliability, not by contradicting the
  raw left-turn fits.
- **Measured slip: port ~6.2 deg vs original ~4.6 deg** - the port's body slip is ~1.6 deg
  larger, the one remaining behavioural difference in this pair.
- **Map ax: port ~1.10 g vs original ~1.23 g** (-10 %), the documented estimator window lag
  (the original writes the game's instantaneous mLocalAccel).
- No grip verdict yet (n=2 per side, one track point), but the direction is now "equal path
  force, slightly more slip in the port", not "port carries more lateral g".

## Right-turn n=3 per side (2026-12-22) - the corner row's best current number

Original runs 211-213, port runs 15-17, same recipe as above, strict selection
(|steer| >= 0.95, 75-85 km/h, all four wheels dry), whole-window Kasa circle fit
(`tools/corner_compare.py --circle`):

| side | runs | v km/h | R m | path g | map ax g | slip deg |
|---|---|---|---:|---:|---:|---:|
| original | 211/212/213 | 79.8/81.5/81.4 | 38.64/39.88/39.69 | 1.295/1.310/1.313 | -1.233/-1.250/-1.244 | +4.7/+4.8/+4.8 |
| port | 15/16/17 | 78.2/78.7/78.6 | 37.60/37.58/38.52 | 1.280/1.296/1.260 | -1.084/-1.103/-1.112 | +5.9/+6.4/+6.6 |

Means: **path g original 1.306 (spread 0.018) vs port 1.279 (spread 0.036) - the port 2.1 %
lower; map ax original 1.242 vs port 1.100 - 11.4 % lower; measured slip original 4.77 deg
(spread 0.06) vs port 6.30 deg (spread 0.71) - the port 1.5 deg more.** R averages 39.4 vs
37.9 m (the port 3.8 % tighter, consistent with its 78.5 vs 80.9 km/h at equal g).

Attribution of the slip difference:
- aid levels are the same settings on both sides (one PLR: tc2 abs2 sc1 ol1 sh0 bh1), so a
  difference in their *action* is not excluded but not supported by settings;
- the road-wheel angle is logged on the port only (0.23-0.25 rad at full lock) - the original
  does not export it, so a rack difference cannot be checked this way;
- the port's slip is 1.5 deg larger at 2 % lower path g, i.e. it produces slightly less
  lateral g per slip - the remaining candidate is the limit tyre response for GTR2 content.
  Recorded as a candidate; no grip verdict (n=3, one track point).

## Planner review 2026-12-22b — `evidence/an2/planner_review_20261222b.md`

- Right-turn n=3 verified independently (orig 211-213 path g 1.296/1.310/1.313, slip
  4.67/4.84/4.80 deg; port 15-17 1.280/1.296/1.261, slip 5.93/6.44/6.57 deg). The slip
  gap is ~1.5 deg but setup parity (effective `.svm` tyre pressures/camber/ARB/wing)
  is unchecked; aids are confirmed active equal on the port (`tc2 abs2 sc1 ol1 sh0 bh1`).
- The map `ax` deficit (-11.4 %) is the `rfmap` accel estimator: it differentiates
  against the oldest ring sample (~0.35-0.4 s), matching cm15 t=13.900 to three
  decimals at age 0.35 s; the original plugin is near-instantaneous. Fix with a
  short-window slope; this is a shared-map parity defect too.
- `999dbcd`'s `oriX/Y/Z` change is a transpose regression against the original plugin:
  at the same Imola grid pose original `yaw_deg` +80.48 vs port -80.48; flat-car old
  rows match the original, new columns flip yaw to +h. `slip_deg`/`localVel` unaffected.
  Restore the old rows and add a same-pose yaw check.

## Aid-sensitivity arm (2026-12-22)

Cornermatch18 repeats the right-turn full-lock recipe with a **copied UserData PLR in the run
dir** edited to Stability Control 0, Antilock Brakes 0, Opposite Lock 0, Brake Help 0 (the
cornerdrive log confirms `abs0 sc0 ol0 bh0`; the TC field still reads 2 - the PLR's
`Traction Control` is a multiplier, not the level).

| arm | slip deg | path g | map ax g |
|---|---:|---:|---:|
| aids on (cm15/16/17) | +5.9 / +6.4 / +6.6 | 1.280 / 1.296 / 1.260 | -1.084 / -1.103 / -1.112 |
| aids off (cm18) | +6.2 (5.2..7.0) | 1.285 | -1.104 |

The slip is unchanged within spread. **Aid action is not supported as the cause of the port's
+1.5 deg slip against the original** (original +4.8, spread 0.06). The remaining candidate is
the limit tyre response for GTR2 content - recorded, not established.

## Planner review 2026-12-22b fixes (orientation parity, short accel window)

Both shared-map items from `evidence/an2/planner_review_20261222b.md` are fixed and validated:

1. **Orientation parity restored.** `999dbcd` had transposed `oriX/Y/Z`; the original plugin's
   convention is the old column mapping `(r0,r3,r6),(r1,r4,r7),(r2,r5,r8)`, restored. Parity
   check (same grid pose, first stationary CSV rows): **original `yaw_deg` 80.48, port 80.48** -
   identical. `slip_deg` (from `localVel`) is unaffected either way.
2. **Accel window shortened.** `rfmap_accel_step` now takes a least-squares slope of the world
   velocity over the samples of the last 0.10 s instead of the oldest sample 0.15-0.4 s old.
   Validation (right-turn full lock, 75-85 km/h, cm19): map ax -1.230 g against circle-fit path
   1.276 g -> magnitude ratio **0.964**, against the original's **0.951** (run211: 1.233 vs
   1.295). The lag fit gives +0.11 s (port) vs +0.16 s (original) with rmse 0.043 vs 0.334 g -
   the fit is noise-limited, so the ratio, not the tau, is the evidence.

Still open from the review: **setup parity**. The original's `UserData/Shovas/tempGarage.svm`
holds a set-up (FrontWing 1, RearWing 9, FrontAntiSway 10, RearAntiSway 5, toe 19...); the port
loads the car's own set-up unless the run says otherwise. Not compared yet - a real confound
for the remaining ~1.5 deg slip difference.

## Setup parity: the setups DIFFER, and the original's svm does not stick on the port (2026-12-22)

The port's loaded set-up (cornerdrive's one-shot dump, cm20) against the original's saved
garage set-up (`UserData/Shovas/tempGarage.svm`, written by the original's own runs):

| item | port (factory) | original (saved garage) |
|---|---|---|
| front wing | FRONTWING.FW 3 | FWSetting 1 |
| rear wing | REARWING.RW 15 | RWSetting 9 |
| front / rear anti-sway | 110000 / 30000 (N/m) | setting 10 / 5 |
| front toe | -0.1 deg | setting 19 |
| tyre pressure FL/RL | 160 / 175 kPa | (in the svm's per-wheel block) |
| camber FL/RL | -3.7 / -2.7 deg | (same block) |
| fuel | 50 L | 49 L |

So the corner comparison has a **real setup confound**: the original runs the user's saved
garage set-up, the port the car's factory set-up.

Matching (test word `setupsvm=` added, `game/main_autotest_read.c` + cornerdrive):
`garage_vehicle_setup()` loads the original's svm and `phys_apply_settings()` rebuilds it into
the car. **CORRECTION (same day):** an earlier reading said the values were overwritten - that
was wrong: the dump printed `phys_setting_value()` (base + step x index), not the index the svm
sets. A trace of the index at every `push_phys` shows `FRONTWING.FW index=1` (the original's
`FWSetting=1`) from the load onward. The dump now prints `index=` and `value=`.

Setup-matched port runs (cm27-29, the original's svm): whole-window circle fit path g
1.194 / 1.266 / 1.315 g (mean 1.258), map ax 1.225 / 1.223 / 1.222 g (mean 1.223), measured
slip +6.3 / +6.1 / +6.1 deg (mean 6.17). Against the factory-setup port pair (path 1.279,
map 1.100, slip 6.30) and the original (path 1.306, map 1.242, slip 4.77):

- the setup match moves the map ax close to the original's (1.223 vs 1.242 g);
- it does **not** move the slip (6.17 vs 6.30 deg; original 4.77) - so the ~1.4 deg slip
  difference is **not a setup effect**. Limit tyre response remains the candidate.

## Slip attribution: the recorded pairs are all full lock (2026-12-22)

Folding in the coast pair (original runs 209/210: slip -0.6/-0.9 deg; port cm13/14: +1.5/+1.8
deg at 43-50 km/h): the port reads ~2.4 deg more there too, but that pair is ALSO at full lock
(port path g 1.34 g at 43 km/h), like the throttle pairs (port +6.3 vs original +4.8). So the
existing slip data cannot separate "limit-only" from "always": both available pairs are at the
lock, and the port reads 1.5-2.4 deg more in each. The linear-range runs (203/204 vs 7/8) were
captured before the slip column existed. Needed: one partial-steer pair (K=0.05 ramp,
~0.3-0.5 steer, staying on the dry road) with slip exported on both sides.

## Partial-steer slip pair (2026-12-22): the extra slip is NOT limit-only

Original runs 228/229 (K=0.05, Left at 50.9/53.1 km/h, 1.2 s hold) vs port runs 30/31
(`cornerdrive=0,53,1.0,-0.6,1.2,2,1,0.05`), all-dry selection, slip exported by the same
reader:

| side | slip mean | path g |
|---|---|---|
| original 228 / 229 | -1.0 / -1.4 deg | 0.703 / 0.653 g |
| port 30 / 31 | -3.1 / -2.9 deg | 0.917 / 0.880 g |

The port's slip is ~1.8 deg more negative at partial lock - the same offset as at full lock
(~1.5 deg) - so the difference is present through the linear range, not a limit tyre
response. Steer-binned path g at matched steer matches (e.g. 0.3-0.4: original 0.96/0.92 vs
port 0.98/0.98 g), so the two cars carry the same lateral g with different slip angles: a
systematic slip-angle offset (tyre cornering-stiffness distribution, steering rack, or the
slip definition itself), to attribute next. The "limit tyre response" candidate is dropped
for lack of support.

## Slip attribution with per-wheel force/load (2026-12-22)

Fresh pair with the extended reader (port run cornermatch32, original run 230; same K=0.05
recipe, dry window at >=50 km/h, |steer| > 0.05). Mean vertical loads are matched (front
3919 vs 4030 N, rear 8508 vs 8400 N), so the ratios are comparable:

| side | n | slip | v | mu front | mu rear |
|---|---:|---:|---:|---:|---:|
| original 230 | 19 | -1.5 deg | 72 km/h | 1.082 | 0.581 |
| port 32 | 31 | -3.5 deg | 76 km/h | 1.184 | 0.794 |

The port reaches 2 deg more slip and a much higher rear lateral-force/load ratio (+37 %;
front +9 %). Since loads match and the front (the steering end) differs least, a pure
steering-geometry/definition cause is weakened; the largest term is the rear axle's
force at a given slip - a tyre cornering/slip-curve difference on the rear.

Not a verdict: n=1 per side, mu is a summed ratio (both wheels of an axle, sign-convention
dependent), the original's dry window is short, and speed differs by 4 km/h. Next: repeat and
fit lateral force against slip angle per wheel (not just the window means) before naming a
cause.

## Force-vs-slip at matched load (n=3 per side): the curves agree

Repeat pair (port runs 32-34, original runs 230-232; dry, |steer| > 0.05, >=50 km/h), axle
lateral force over load binned by the measured slip angle:

| |slip| bin | original F / R | port F / R |
|---|---|---|
| 0-1 deg | 0.782 / 0.282 | 0.777 / 0.287 |
| 1-2 | 1.328 / 0.688 | 1.369 / 0.742 |
| 2-3 | 1.410 / 0.886 | 1.428 / 0.889 |
| 3-4 | 1.391 / 1.003 | 1.422 / 0.981 |

The two engines' force-per-load at the same slip angle agree within ~5 % across the range:
the earlier "rear slip curve" lead is **not supported**. The port simply runs at more slip for
the same steer and path g (its window reaches 7-8 deg where the original stops at 3-4), i.e.
the difference is in how slip builds - balance / steering response - not in the tyre's
force curve. Recorded; no grip verdict.

## Rack check (2026-12-22): the port's wheel angle per steer command

From the cornerdrive logs (runs 30-32, ~70 km/h): road-wheel angle / steer command =
0.220 / 0.215 / 0.213 rad per unit (steady across runs; ~12.5 deg at full command after the
speed-sensitive factor). The original does not export a wheel angle, but the rack inputs are
identical by construction (same car content's lock, same PLR Speed Sensitive Steering and
Steer Ratio Speed), so a rack-mapping difference is **not supported**. The attribution
therefore stays on balance: the port builds more slip at the same steer and path g.

## Balance split at matched steer (n=3 per side, 2026-12-22)

Front axle's share of the summed axle lateral force, by steer bin (original 230-232 vs port
32-34; dry, >=50 km/h):

| steer | original front share / slip | port front share / slip |
|---|---|---|
| 0.2-0.3 | 0.53 / 0.4 deg | 0.52 / 0.3 deg |
| 0.3-0.4 | 0.48 / 1.3 | 0.45 / 2.4 |
| 0.4-0.5 | 0.43 / 3.0 | 0.41 / 4.3 |
| 0.5-0.6 | 0.41 / 4.1 | 0.40 / 5.5 |

The front share agrees within ~0.03 at every bin, so the extra slip is **not front/rear-led
by the force distribution**: the port sits at a larger slip for the same force split and the
same force-slip curves. That points at the equilibrium itself (yaw damping/inertia or a slip
definition difference) rather than at a front- or rear-axle grip difference. Recorded; the
understeer-gradient computation needs the path-heading derivative in the tool and is the
next step.

## Slip gradient from the balance table (2026-12-22)

From the steer bins above (slip at mean steer 0.25 / 0.35 / 0.45 / 0.55): original
0.4 / 1.3 / 3.0 / 4.1 deg -> ~12 deg per unit steer; port 0.3 / 2.4 / 4.3 / 5.5 deg ->
~17 deg per unit steer. The port's slip builds ~40 % faster with steer while its path g and
front share match, so its understeer/balance response per unit steer differs - the quantity
to pin next with a proper understeer gradient (needs the path-heading derivative in the tool).

## Understeer gradient (2026-12-22)

Per dry sample (|steer| 0.15-0.8): delta = |steer| * 0.215 rad (the logged rack), kappa from the
local quadratic fit, y = delta/|kappa| regressed on v^2 (y = L + K v^2):

| engine | n | K rad/(m/s2) | intercept m |
|---|---:|---:|---:|
| original 230-232 | 48 | 103e-4 | -0.54 |
| port 32-34 | 54 | 134e-4 | -2.14 |

The port's understeer gradient is ~30 % higher than the original's - the same direction as
its ~40 % faster slip build-up. The intercepts are not a wheelbase (negative), so the absolute
values are not interpretable; only the between-engine K difference is used, and the tool needs
the path-heading derivative to make this a first-class metric. Recorded, no grip verdict.

## Planner review 2026-12-22c — slip geometry verified; low-speed/steady tests next

- Independent geometry check: `slip_deg` from the map (`localVel`) equals body heading
  (`-yaw_deg`, restored row mapping) minus the position-derived travel heading to
  **0.10-0.13 deg** (original 230-232) and **0.32-0.34 deg** (port cm32-34, smoothing
  bias). The ~1.5-1.8 deg slip offset is real, not a formula artefact.
- The setup (`setupsvm=`), aids-off (`cm18`), force-vs-body-slip (~5 %) and front-share
  (0.03) checks are accepted, with caveats: force-vs-slip binned by *body* slip is not
  wheel slip; the understeer gradient K (134e-4 vs 103e-4) uses the assumed port
  `delta = |steer|*0.215` for both engines and has negative intercepts, so it is the
  same offset re-expressed, not independent evidence. The original's road-wheel angle
  is not exported; "rack not supported" from equal settings is not a measurement.
- The port's full-lock right-turn window is truncated by cornerdrive's 3 m off-path
  stop (0.25-0.43 s, slip still rising 5.9->7.7) vs the original's 0.70-0.82 s.
- Next: (a) low-speed geometry pair ~20-30 km/h, steer 0.4-0.6, a_y<0.2 g (path radius
  per steer + geometric slip at negligible tyre slip; tests GTR2's steering lock /
  speed-sensitive law vs the rFactor 1.255 formula); (b) make the off-path stop a
  parameter or stay on road to get a settled window at matched time since full lock;
  (c) only then a second car/track or direct original wheel-angle route.
  (`evidence/an2/planner_review_20261222c.md` §2)
