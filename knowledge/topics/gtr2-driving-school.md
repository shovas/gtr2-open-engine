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

- The committed test-only pure-pursuit follower (`source 477617a`) tracks the opening straight
  but loses the high-speed turn and stalls at idx=201/275 at t=38.75 s (3.38 m/s,
  -14.18 m lateral), with no evaluator verdict before `quitafter=40`. This is a controller
  failure, not a pass/fail evaluator result. Earlier unpinned working-tree output reached the
  endpoint and printed FAIL; do not treat it as current-source evidence.
- Diagnostic instrumentation (`54fc481`) logs body/path headings, target bearing, desired wheel
  angle, prior normalized input, measured front-wheel angles and their ratio. It builds, but no
  current-source diagnostic run has been captured yet. On the prior WIP log, raw lesson `Ori`
  yaw and path tangent differ by about π, while the reported body forward heading matched the
  path tangent; confirm with the current-source diagnostic before changing steering sign.
- Offline profile analysis applies the existing 8 m/s² local curvature cap and hypothetical
  backward envelopes. A 6 m/s² candidate gives 51.66 m/s at idx=126 and 41.91 m/s at idx=145,
  versus recorded path speeds 64.28 and 46.44 m/s. These decelerations are uncalibrated; the
  follower is already late, so do not adopt the envelope until steering authority is measured.
  Summary: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_profile_speed_envelope_20261225/`.

## Next discriminator

After confirming no other GTR2 process owns the shared runtime slot, run the current diagnostic
from a **fresh output directory**. Compare requested angle, actual left/right front-wheel angles
and measured input-to-wheel ratio against the static lock; verify path-heading sign on the
straight. Then choose one branch: adjust steering only if authority is insufficient, or test a
measured braking-speed envelope if steering is adequate. The lesson mode stays experimental
until an original-comparable player ATTEMPT produces a validated result and returns to the UI.
