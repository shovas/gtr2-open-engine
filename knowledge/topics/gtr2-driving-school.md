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
- Correct-car follower follow-up (2026-12-26): cap 15 + curvature feedforward completed at 27.77 s with 20°C tire starts. A controlled lesson-scoped `TiresSurfaceTemp=90` port arm improved grip (peak summed wheel lateral force +9.3%), reduced max line error to 1.65 m, and finished at 27.57 s. This confirms a port-side thermal effect but leaves 0.35 s beyond the 27.22 s pass boundary; original GTR2 application of the field is still unverified.
- Warm cap 18 drifted wide with observed acceleration around 17.26 m/s². This is a follower/profile failure under that demand, not proof of a hard physical tire ceiling. The 55%-speed mode-2 control timed out partway, so it does not establish full-course tracking capability.
- **Slice 2 implemented (`7da2bc7`, evidence `620c526`):** parses `SuggestedStats`, `GoalXOffset`/`GoalYOffset`, `GhostRelativeTime`, `MaxGhostCollisionImpulse`; enforces `MaxTrackCollisionImpulse` via `phys_last_impact()` and `DisableObserve` in `game/apps_input.c:159`; adds `ds_observe_step()`, live cues, delta color coding, and heading-up `gtr2_drivingschool_radar()`.
- **Planner review findings (2026-12-26e) — fix before closing B8:**
  1. `game/hud.c:1987`: `lat = dx*cs - dz*sn` is left-positive in this right-handed Y-up frame (`forward = (-rot[6], -rot[8])`); `+ lat * scale` mirrors the radar left-for-right. Restore `px = x + size * 0.5f - lat * scale`.
  2. Lifecycle leak: `ds_stop()` is never called on exit to menu or non-DS launches, so `g_status.active` leaks suppressed `start_hold`/`arcade_hold` (`game/race_control.c:149`), the overlay/radar, and `ds_frame_tick()` into subsequent normal races.
  3. `game/drivingschool.c:394`: `ds_eval_impact()` needs `age <= g_status.elapsed` to avoid false-failing a restarted attempt on a stale impact.
  4. Autotest screenshot word is **`shotat=`** (`game/main_autotest_read.c:720`), not `shots=`.
- **Next autonomous sequence:** fix defects 1–3 + add `dsmode=attempt|train|observe`; verify Brno `ATTEMPT` visually via `shotat=`, `OBSERVE` playback, normal-race launch after DS exit, collision fail, and one non-Brno lesson; compare original GTR2 Brno/Saleen shared-map tyre temps; then proceed to B2 (AO4 wet brake) and AO5 dark cockpit isolation.

The classical Pure Pursuit report describes the lookahead tradeoff and notes that its geometric
tracker does not model actuator capability ([Coulter, CMU-RI-TR-92](https://publications.ri.cmu.edu/implementation-of-the-pure-pursuit-path-tracking-algorithm)).
The lesson mode stays experimental until an original-comparable player ATTEMPT produces a
validated result and returns to the UI.
