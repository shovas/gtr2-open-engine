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

- The committed test-only pure-pursuit follower first lost the high-speed turn and stalled at
  idx=200/275. Target geometry from source `839872d` then showed target-long > 0 at turn samples
  (14.05 m at idx=164, 4.22 m at idx=179, 9.40 m at idx=187): the selected target was forward
  there. Evidence: `evidence/an2/ds_b8_follower_experiment_20261225.md`.
- Reducing the radial lookahead cap from 22 m to 14 m (`3f3edf5`) cut maximum cross-track error
  to about 0.95 m and reached the evaluator, but failed at 41.63 s vs 26.22 s (15.41 s late,
  tolerance 1 s). The run used a different staged profile (`b5_gtr2`), so speed/gear conclusions
  are provisional.
- Hardcoding 15 deg (`898705e`) then stalled at idx=92, with about 0.089 rad measured front
  angle under full input. This does not prove an actuator defect. The effective player wheel
  angle depends on the active setup lock, HDV `SteerLockRange`, `Steer Ratio Speed`, speed
  sensitivity and possible aids. See `docs/specs/spec_reglages.md` §§5.2–5.3 and
  `game/physics.c:1300–1350`. A follower constant is an inverse map from desired wheel angle to
  input; it must match the player physics at current speed. Verify whether the earlier 5 deg
  read was the player setup or another loaded definition before treating it as valid or replacing
  it with 15 deg.
- Next plan: use one named profile and time-align current command, prior-frame command, left/right
  front-wheel angles, vehicle speed, and yaw rate/curvature; log the active setup/HDV steering
  values and aids. Calibrate before rerunning the 14 m path. If tracking is then good but time is
  late, isolate gear policy before speed-envelope tuning. Keep the follower test-only. The 6 m/s²
  envelope remains uncalibrated. Full worker plan: `docs/MISSION.md` and
  `docs/WORKER_UNBLOCK_BLUEPRINTS.md`.

The classical Pure Pursuit report describes the lookahead tradeoff and notes that its geometric
tracker does not model actuator capability ([Coulter, CMU-RI-TR-92](https://publications.ri.cmu.edu/implementation-of-the-pure-pursuit-path-tracking-algorithm)).
The lesson mode stays experimental until an original-comparable player ATTEMPT produces a
validated result and returns to the UI.
