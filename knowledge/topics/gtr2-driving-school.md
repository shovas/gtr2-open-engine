# GTR2 Driving School lessons (B8)

Status: **PART, experimental and incomplete**. The port parses stock lessons and can initialize
Brno ATTEMPT with feedback, but no complete lesson result is verified. Do not claim Driving
School support as a finished player mode.

## Source map

- Original read-only corpus: `../isimotor/GTR2Steam/GameData/DrivingSchool/` (`.dst` category
  descriptors and `.ds` lesson samples).
- Port implementation: `game/drivingschool.c`, `game/drivingschool.h`; UI/session wiring:
  `game/main_drive.c`, `game/main_autotest_read.c`, `game/hud.c`.
- Existing test-only lap driver: `game/inputtest.c:664–804` (`padline_drive()`); see
  `knowledge/topics/autotest-log-forensics.md` and `docs/PORTING_PC.md` §55. It is not a lesson
  controller.
- Current work plan: `docs/MISSION.md` B8 and `docs/WORKER_UNBLOCK_BLUEPRINTS.md` B8.

## Verified behavior

- Corpus audit: 20 `.dst` categories and 142 `.ds` lessons matched once; sample times are
  monotonic and the expected pose/velocity/pedal fields parse. Evidence:
  `evidence/an2/ds_b8_runtime_validation_20261225.md`.
- Port Brno ATTEMPT initializes the first recorded pose/speed, displays feedback, and uses the
  simulation clock. Original UI shows the Brno Sector 1 pass rule (≤1 s behind instructor),
  TRAIN's timed cockpit countdown, and ATTEMPT's `Hold down Accelerator` cue.
- Original OBSERVE is **not verified**. Several navigations did not confirm the challenge-list
  page before further input; a blue-line cockpit screenshot is not attributed to OBSERVE.
  Pause-menu Return to Garage also did not respond in the ATTEMPT probe. Evidence:
  `evidence/an2/ds_b8_original_ui_observations_20261225.md`.

## Controller experiments and limits

- The committed test-only pure-pursuit follower loses the high-speed turn. Three fixed-step
  diagnostic runs (`4d63b37`, `83764e8`, `0e6d5a6`) reproduce the stall at idx=200/275,
  lat=-10.54 m, speed=4.51 m/s, with no evaluator verdict. `steps=1` does not fix it, so
  frame-step scheduling is no longer the leading explanation. Evidence:
  `evidence/an2/ds_b8_follower_experiment_20261225.md`.
- At idx=177, desired wheel angle is 0.256 rad, prior input is 1.0 and measured front angle is
  0.239 rad; a later sample measures 0.263 rad/input. The 0.239 sample alone does not prove a
  fixed steering-authority deficit. At idx=187, path-heading error is -2.454 rad and target
  bearing is -1.085 rad. Path-heading error is local path tangent minus body yaw; it is not the
  target bearing, and neither value alone proves the target is behind the car.
- Offline profile analysis applies the existing 8 m/s² local curvature cap and hypothetical
  backward envelopes. A 6 m/s² candidate gives 51.66 m/s at idx=126 and 41.91 m/s at idx=145,
  versus recorded speeds 64.28 and 46.44 m/s. These decelerations are uncalibrated; do not adopt
  the envelope until target selection and steering response are understood. Summary:
  `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_profile_speed_envelope_20261225/`.

## Next discriminator

The target-geometry instrumentation and one controlled lookahead change are now complete.
The radial lookahead cap was reduced from 22.0 m to 14.0 m (source `3f3edf5`). With the
previous 5 deg steering-lock basis, the follower completes all 275 samples with maximum
cross-track error about -0.95 m and reaches the evaluator, but the evaluator returns FAIL
(41.63 s vs 26.22 s, tolerance 1.00 s). Turn-window targets remain forward. Speed remains
33-41 m/s against recorded 44-70 m/s with throttle 1.00.

Forcing the steering lock to the HDV's 15 deg (`898705e`) changes the result: the follower
requests full steering, but the measured front angle reaches only about 0.089 rad and the run
stalls at idx=92/275, lat=12.50 m, timing out at 200 s. Thus the 5 deg-basis run completed only
by under-commanding steering. The leading discriminator is now steering authority/actuator
response at matched speed and curvature, followed by speed/gear handling. This run used a
`b5_gtr2` profile because build staging removed `cm46`. Mode 2 remains unrun.

If the speed/gear schedule is exonerated, pair requested input with wheel-angle and yaw
response at matched speed/curvature before changing steering. The 6 m/s² offline speed envelope
remains heuristic and is not adopted. The classical Pure Pursuit report describes the lookahead
tradeoff and notes that geometric Pure Pursuit does not model actuator capability
([Coulter, CMU-RI-TR-92](https://publications.ri.cmu.edu/implementation-of-the-pure-pursuit-path-tracking-algorithm)).
The lesson mode stays experimental until an original-comparable player ATTEMPT produces a
validated result and returns to the UI.
