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
  0.15 s old), so it lags a rising lateral g by roughly 0.1 s; the original's plugin writes
  the game's instantaneous mLocalAccel. Compare at steady state, or account for the lag
  before calling a few-percent difference a physics difference. (inferred from the code +
  the observed ~10-20 % under-read during the ramp)
- **dt==0 guard:** the map frame is called twice per driving frame; the second call must
  return without resetting the ring (`evidence/ao2/rfmap_localaccel_dt0_fix_20261221.md`).
- Pause/rewind/relocation (`dt<0` or `dt>=1 s`) restarts the ring by design.
