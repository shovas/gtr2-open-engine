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
  lookahead change improved tracking, but its 41.63 s result predates the corrected MSVC build
  and should not be used as the current speed baseline.
- Two concrete defects were found and fixed on 2026-12-26. First, SDK7 headers omitted prototypes
  for C99 math functions implemented by `stdio_shim.c`; MSVC assumed `int` returns, so round-to-int
  operations using `rintf` yielded zero. This corrupted the `SteerLockSetting` and gear settings.
  With prototypes restored, the player's lock resolves to 15° and the six gear ratios match the
  HDV settings. Second, normal standing-start clutch hold remained active for 10.70 s although
  Driving School initializes the player rolling. `race_control.c` now suppresses it when a lesson
  is active.
- With both fixes and the same `b5_gtr2` profile, follower results improved 49.58→38.47→30.55 s
  against the 26.22 s instructor target. The latest run has no spin/stall and maximum lateral error
  3.29 m, but still fails by 4.33 s. The symmetric-chord curvature formula corrected a previous
  factor-of-two underestimation. A 12 m/s² cap currently limits the turn to 35.3–36.8 m/s versus
  the instructor's 43.6–45.3 m/s on estimated 95–103 m radius. Straight speed is 57.75 vs
  71.08 m/s at idx=115. The remaining time debt is not yet split by segment.
- Next worker plan: inspect gear/RPM/torque/pit-limiter diagnostics and compute elapsed-minus-sample
  time and speed ratios at matched indices. Then test one 18 m/s² lateral cap with all other
  follower settings and the same build/profile held fixed. If turn tracking remains stable but
  the run is late, isolate straight-line gearing/shift response separately. Verify ordinary
  standing starts after the `start_hold` change and run relevant RF1/GTR2 race smokes after the
  MSVC/race-control changes. Keep the follower test-only. Full worker plan: `docs/MISSION.md` and
  `docs/WORKER_UNBLOCK_BLUEPRINTS.md`.

The classical Pure Pursuit report describes the lookahead tradeoff and notes that its geometric
tracker does not model actuator capability ([Coulter, CMU-RI-TR-92](https://publications.ri.cmu.edu/implementation-of-the-pure-pursuit-path-tracking-algorithm)).
The lesson mode stays experimental until an original-comparable player ATTEMPT produces a
validated result and returns to the UI.
