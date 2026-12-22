# Shared-map acceleration (localAccel / localVel)

2026-12-22. Applies to `game/rfmap.c` and every telem.csv reader (`ax`,`ay`,`az` are the
map's `localAccel` in m/s2; divide by 9.81 for g).

- **The body conversion is the transpose.** `game/mbody.c`: `mb_to_world(r,p)` gives
  `world = M p` with M's ROWS = the local axes expressed in world; `mb_to_local(r,p)` is
  `M^T p`. So `localVel = M^T v_world`, not `M v_world`. (tested: mbody.c source)
- **localAccel = M_now^T · d(v_world)/dt.** Differentiating the local-frame velocity,
  `d(M^T v)/dt = M^T dv/dt - omega x (M^T v)`, cancels the centripetal term of a steady
  turn (the body-frame velocity of a steady turn is constant). Keep WORLD velocity in the
  ring and project the difference on the current axes. (tested: 0.82-0.83 g after vs
  0.267 g before, against ~0.9 g heading-rate at 50-66 km/h - `evidence/an2/
  rfmap_localaccel_projection_20261222.md`)
- **The estimate is a 0.15-0.4 s window average** (it uses the oldest ring sample at least
  0.15 s old) plus frame lead; on a rising-g corner it lags path acceleration by **~0.1-0.2 s**
  (measured 2026-12-22: cm2 best-fit shift 0.225 s, cm3 0.125 s, rmse 0.10-0.19 g vs 0.32 g
  at zero lag; the original matches position-derived path g at zero lag, rmse 0.055 g). At
  cm2 65/72.6/77 km/h map ax is 0.09/0.59/1.02 g where the path g is 0.45/1.07/1.26 g. The
  original's plugin writes the game's instantaneous `mLocalAccel`. Compare lag-aligned or
  at steady state - the earlier "~0.1 s" estimate was too small.
  (`evidence/an2/cornering_review_20261222.md`, tested)
- **CSV timestamps are not uniform (port).** Port telem.csv has 46-121 exact duplicate `et`
  rows and mixed 0.033/0.05/0.083 s spacing (map ~24 fps sampled at 20 Hz); original is
  ~0.055 s with 1 dup. Dedupe by `et` and use time-aware fits before differentiating
  positions; fixed-row heading differences and `mean |noisy|` are rectified noise (cost a
  wrong 1.37 vs 1.21 g yaw claim on 2026-12-22). (tested: corner runs cm2-6 vs 200-202)
- **Axes in the CSV:** straight-line pull at 0.83 g gives ax ~0.03 g, ay ~0, az ~-0.85 g;
  x = lateral, y = vertical, z = longitudinal with forward = -z. So body forward accel is
  `-az`. (tested: cm2 rows 12.6-13.0 s)
- **dt==0 guard:** the map frame is called twice per driving frame; the second call must
  return without resetting the ring (`evidence/ao2/rfmap_localaccel_dt0_fix_20261221.md`).
- Pause/rewind/relocation (`dt<0` or `dt>=1 s`) restarts the ring by design.
