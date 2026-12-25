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

The worker plan is in `docs/MISSION.md` and `docs/WORKER_UNBLOCK_BLUEPRINTS.md`: instrument
target geometry/progress first (body-frame longitudinal/lateral position, target distance,
nearest/target indices and sample-time lag around idx=160–205), replay a fixed-step baseline,
then change only lookahead/target selection. Pair requested input with wheel-angle and yaw
response before changing steering; consider speed planning only after those are understood.
The classical Pure Pursuit report describes the lookahead tradeoff and notes that geometric
Pure Pursuit does not model actuator capability ([Coulter, CMU-RI-TR-92](https://publications.ri.cmu.edu/implementation-of-the-pure-pursuit-path-tracking-algorithm)).
The lesson mode stays experimental until an original-comparable player ATTEMPT produces a
validated result and returns to the UI.
