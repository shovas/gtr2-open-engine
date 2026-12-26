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
- Correct-car follower follow-up (2026-12-26): cap 15 pure pursuit completes at 27.83 s vs 26.22 s. Adding curvature feedforward lowers turn-entry/mid-corner lateral error by 67%/29% and reaches 27.77 s, still 0.55 s beyond the pass boundary. At cap 18, the feedforward follower overshoots with full command and observed lateral acceleration near 15.7 m/s². This could be tire state, setup, or controller response; the follower result alone cannot distinguish them.
- High-value open hypothesis: `T41Sector 1.ds` says `TiresSurfaceTemp=90.0`, while `ds_frame_tick()` does not apply the setting and `tyre_fresh()` initializes from the tyre file's 20°C. Neither the field's exact semantics nor original runtime application is confirmed. First compare original and port four-wheel tread-zone temperature, pressure, grip fraction and lateral force from load through T1 with the Wine/shared-map reader; port carcass temperature is available separately through `PhysProbe`. Verify car/setup independently because stock `vehicleName` is ambiguous, and verify schema/units before interpretation. Only if original warm / port cold is observed, run one port arm changing only lesson-scoped start temperature, with cap 15 + feedforward and all other settings fixed. Require changes in force/slip and matched-index pace to support causality. If the field is not applied by the original or the controlled arm does not help, close the hypothesis. Avoid arbitrary cap increases.
- After this discriminator, if grip matches and force is available but path response lags, isolate a preview/heading-feedback follower candidate; if grip genuinely saturates, inspect tire force-vs-slip/temperature and setup instead. Then stop follower tuning after a pass and controlled fail and finish player ATTEMPT results/UI return and OBSERVE. Keep follower test-only. The 2024 CARLA curvature feedforward/LQR study remains a candidate for algorithmic comparison, not evidence of GTR2 performance ([JKSPE paper](https://www.jkspe.or.kr/journal/view.php?number=6993)).

The classical Pure Pursuit report describes the lookahead tradeoff and notes that its geometric
tracker does not model actuator capability ([Coulter, CMU-RI-TR-92](https://publications.ri.cmu.edu/implementation-of-the-pure-pursuit-path-tracking-algorithm)).
The lesson mode stays experimental until an original-comparable player ATTEMPT produces a
validated result and returns to the UI.
