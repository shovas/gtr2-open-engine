# localAccel projection fix (R_now^T dv) and the cornerdrive steer ramp (2026-12-22)

Port-side unit of the mission's cornering queue item 1 (`docs/MISSION.md`).
Code: `game/rfmap.c` (the shared-map accel estimate), `game/main_drive_tests.c` /
`game/main_autotest_read.c` (cornerdrive's steer ramp), `scripts/am_diff.sh` (the
original harness's steer hold). Raw runs: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/
accelproj{2,3,4}` (telem.csv at 20 Hz from telemread + the cornerdrive log).

## 1. The defect

`rfmap_accel_step` kept the **local-frame** velocity in its ring and returned
`(lv_now - lv_old)/dt`. In a steady turn the body-frame velocity is constant
(speed and slip constant), so that difference cancels the centripetal term:
`d(R^T v)/dt = R^T dv/dt - omega x (R^T v)`. Measured consequence (review
`cornering_pulse_loop_and_localaccel_review_20261222.md`): map |ax| 0.267 g where
the port's own heading-rate lateral g was 0.661 g at 50 km/h.

A second, silent orientation error was found while fixing it: the conversion used
`R v` where the body frame needs `R^T v` (`game/mbody.c` `mb_to_local` is the
transpose of `mb_to_world`). `localVel` was affected too (it fed only the map and
the per-vehicle record).

## 2. The fix

- The ring keeps **world** velocity samples `v`.
- `acc = mb_to_local(R_now, (v_now - v_old)/wdt)` (i.e. `R_now^T dv/dt`), so in the
  horizontal plane the lateral part is `v*psi_dot + dv/dt`.
- `localVel = mb_to_local(R_now, v)`.
- The dt==0 second-call guard and the 0.15-0.4 s window are unchanged.

## 3. Verification (port runs)

`cornerdrive=100,50,0.6,0.35,2,2` (4Imol, GT3, dry window, all four wheels
`surf 0`): map |ax| = 0.82 g, while the cornerdrive log's heading-rate lateral g
(`v*dpsi/dt`) over the same window is 0.89-0.95 g. Old estimator at the recorded
50 km/h point: 0.267 g against 0.661 g (40 %); now 0.82-0.83 g against ~0.9 g
(82-83 %, both runs, time-aligned sample by sample).

Sign: `ax` is opposite to the steer sign in the port run (steer +0.35, ax -0.82 g).
The available original window shows the same relation (run116, dry steer window at
`steer = -1.000`: mean ax +1.34 g, though that run is a transient and slowing), and
with the schema's steer axis (right - left) the two engines agree in sign.

The runs are at 54-75 km/h (the hold accelerates), not the recorded 50 km/h point;
the comparison is valid because it is the same quantity on both sides (the
heading-rate lateral g from the same log). For the old estimator the expected
reading in a steady turn is the double-angle artefact `|d(R^T v)/dt|` with `R^T v`
rotating at 2*omega: ~0.4 * v*omega (about 0.35 g here), consistent with the
recorded 0.267 g against 0.661 g at 50 km/h.

Residual 17 %: the estimate is an average over a ~0.2 s window (lag under a rising
lateral g) and the car was near the limit with a growing slip angle (body yaw rate
above the path's curvature rate). Both are recorded; neither is claimed resolved.

## 4. cornerdrive steer ramp

`cornerdrive=K,ENTRY_KMH,THROTTLE,STEER,HOLD[,T[,GEAR[,RAMP_K]]]` - with RAMP_K > 0
the steer ramps from 0 at `10*RAMP_K/s` to STEER (the original's held-key law,
`spec_reglages` 4.1). Verified at RAMP_K=0.05 (0.5/s): the log's steer reads
0.09 / 0.21 / 0.32 / 0.35 at 0.18 / 0.42 / 0.63 / 0.87 s after the corner start, the
linear law. STEER is on the shared map's steer axis (the port input right - left):
**negative = left**, as the original's Left key reads -1.000; the earlier
"(signed, + left)" comment was wrong and is corrected.

## 5. Original harness: continuous hold restored

`scripts/am_diff.sh` still had the 0.1 s on / 0.1 s off pulse from `6c76d23`.
Default is now one continuous hold (the game ramps a held key at 10*K/s and then
holds +-1; positive control run116: linear 2.0/s at K=0.2, monotone, -1.000 held
4 s). The pulse stays behind `ORIG_CORNER_PULSE=1` for the recorded experiment.

Not yet run: the matched original arm (same ramp/entry/path) - it is the next
step of the queue item.
