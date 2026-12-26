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

- Target geometry from source `839872d` showed target-long > 0 through the turn. The 22→14 m
  lookahead change improved tracking, but prior Porsche runs are not valid B8 pace evidence:
  `autotest.txt veh=03064_NGT_PORSCHE_GT3.car` overrode the lesson-selected Saleen.
- Two engine/test defects were fixed on 2026-12-26: missing MSVC C99 math prototypes caused
  `rintf`-based setting/gear parsing to collapse, and standing-start clutch hold was incorrectly
  applied to the rolling lesson pose. RF1 and GTR2 quick regression smokes pass after these fixes.
- Correct-car evidence (`veh=` omitted; loaded `04005_GT_SALEEN_S7R.CAR`) matches instructor
  straight pace (68.07 vs 68.5 m/s at idx=101). At a 12 m/s² cap the follower completes with no
  spin/stall, max lateral error 2.35 m, but fails at 28.85 s vs 26.22 s; corner/braking adds
  2.02 s while opening straight adds 0.21 s. At 18 m/s² it overshoots T1 and stalls at idx=181.
  This brackets a follower-stable point and an unstable point; it does not prove a 1.83 g vehicle
  limit because controller lag remains possible. Evidence: `evidence/an2/ds_b8_follower_experiment_20261225.md`.
- Next plan: assert loaded car identity matches lesson `CarFile`, then test the 15 m/s² midpoint
  with the same Saleen/profile and all other controller settings fixed. Measure segment time debt,
  speed, lateral error, yaw rate, and achieved-vs-demanded lateral acceleration around T1. If
  tracking is physically achievable but PP overshoots, try a separate test-only curvature
  feedforward plus cross-track/heading-feedback discriminator. A 2024 CARLA study reports
  improved high-speed tracking from curvature feedforward + LQR versus PP/Stanley, but this is
  only an algorithmic candidate for the test harness ([JKSPE paper](https://www.jkspe.or.kr/journal/view.php?number=6993)). Keep `dsfollow` test-only and return to the actual ATTEMPT/OBSERVE/UI journey after one evaluator pass and controlled fail.

The classical Pure Pursuit report describes the lookahead tradeoff and notes that its geometric
tracker does not model actuator capability ([Coulter, CMU-RI-TR-92](https://publications.ri.cmu.edu/implementation-of-the-pure-pursuit-path-tracking-algorithm)).
The lesson mode stays experimental until an original-comparable player ATTEMPT produces a
validated result and returns to the UI.
