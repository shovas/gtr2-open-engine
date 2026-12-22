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
- **The estimate is the oldest ring sample (~0.35-0.4 s old)**, not a 0.15 s average: the
  loop scans from the head (oldest) and breaks at the first sample with age >= 0.15, so in
  steady running it uses whatever is ~0.4 s old. Verified exactly on cm15 t=13.900: the map
  vector (-1.098,+0.606) g equals the world-velocity difference over 0.35 s projected on the
  current body axes (-1.099,+0.606); ages 0.13/0.22/0.27/0.35/0.42 give -69.0/-66.2/-64.3/
  -61.1/-58.5 deg vs map -61.1. The original plugin is near-instantaneous (`run211` matches
  age ~0.1-0.2, not 0.35). This explains the -11.4 % map ax in the right-turn full-lock pair
  (speed rising ~8-9 km/h/s) - it is a shared-map parity defect for telemetry consumers, not
  just a comparison caveat. Fix: short-window (~0.05-0.10 s) slope of world velocity or a
  physics acceleration. (`evidence/an2/planner_review_20261222b.md` §3, tested)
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
