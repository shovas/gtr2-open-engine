# AO5 cockpit camera-pose fixture probe (2026-12-27)

## Question

Can the port render the 03064 Porsche cockpit using the original GTR2
`LocalCam=COCKPIT` FOV and orientation values before comparing cockpit materials?

## Evidence

- The original writable GTR2 test copy's `UserData/defviews.cam` record is
  `Fov=(82.5, 62.0)`, zero position offset, and pitch `-0.07` rad. The earlier
  original run 260 screenshot did not record which camera record was active, so
  those values are a nominal configuration reference, not proof of that
  screenshot's live camera state. Original capture: the local
  `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run260_indrive.png`.
- For one port run, a temporary `default.cam` with those three values was placed
  beside the 03064 car in the writable test copy. The folder's original mode was
  `555`; the run restored that mode and moved the fixture back out afterward.
  No source install or tracked game asset was changed.
- Run word: `race drive log opponents=0 hublog camlog camfix=0 shotat=4
  quitafter=8`. At `t=4.01667 s`, `camlog` reported `view Cockpit`, `FOV=62.0000`,
  sight vector `(0.000000, -0.069943, -0.997551)`, eye `(0.3427, 0.6700,
  0.3298)`, and the watched car projected outside the image at `(1417.031, 1975.127)` screen pixels.
  The session ended cleanly at `quitafter`; `camlog` confirms the fixture was
  applied by the running port.
- Renderer: NVIDIA GeForce GTX 1060, Vulkan 1.4.312, NVIDIA 580.196.11. A first
  attempt used a dead X display `:90` and failed before window creation; using
  the already-running owned display `:99` completed. This was a host display
  setup failure, not an engine or graphics-backend failure.
- The port frame is preserved outside the repository at
  `../open-gtr2-evidence/ao5_camera_pose_20261227/port_cockpit_62deg.jpg`
  (SHA-256 `5c24bcad809fa0795038ad092c729aede3eca5d5e1c2211d3fdbe116a136bc0a`).
  Raw engine log: `${TMPDIR:-/tmp}/open-gtr2/ao5-pose.SYrUhy/engine.log`.

## Result and boundary

### Capture-pair audit (2026-12-27)

The two preserved frames are not from the same track. The original run 260
telemetry identifies `Imola, 2004 FIA GT Championship Round 8`
(`${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run260/telem.stdout`), while the
port fixture engine log identifies `GameData/Locations/Anderstorp/3Anderstorp.gdb`
(`${TMPDIR:-/tmp}/open-gtr2/ao5-pose.SYrUhy/engine.log`). The screenshots therefore have
no corresponding fixed track landmarks. Although both are Porsche cockpit
captures, the original frame also lacks a recorded active camera record and
the port was captured from a different track grid. This capture pair cannot
support pose alignment or surface-pixel comparison.

The port's fixed cockpit camera can load the nominal 62-degree FOV and
`-0.07`-rad pitch from a camera file. Its screenshot still shows a broad, bright
windscreen band and a dark dashboard relative to the old original capture, but
the captures do not share a track, demonstrated world position, or active
original camera record. This does not identify a glass, lighting, or material
defect.

### Same-track port capture (2026-12-27)

A follow-up port run used the same Imola track as original run 260. Its test
words were `track=Imola`, `veh=03064_NGT_PORSCHE_GT3.car`, and
`race drive log opponents=0 hublog camlog camfix=0 shotat=4 quitafter=8`, with
the same temporary 62-degree FOV and -0.07-rad pitch fixture. The run loaded
`GameData/Locations/Imola/4Imol.gdb` and `4Imol.trk`; `camlog` reported Cockpit,
FOV 62.0000, pitch -0.069943 rad, and eye `(0.3427, 0.6700, 0.3298)`.

The saved port frame is
`../open-gtr2-evidence/ao5_camera_pose_20261227/port_imola_cockpit_62deg.jpg`
(SHA-256 `792915c51fc1b9ee867d5e8532a580d751b659ffb1ec619eee39301b78713a90`).
Both it and the original Imola frame show the start/finish stripe, gantry,
left bend, and right-side pit wall. This gives corresponding fixed landmarks
for alignment, but does not prove the same grid slot/world pose or the original
active camera record. Surface-pixel and material comparisons remain premature.

The original run 260 telemetry contains a stationary sample at
`(x,y,z)=(-268.01,-27.31,401.21)` at elapsed 72.384 s. The port log's `track_grid`
entry gives `(-270.250,-27.581,401.583)`, approximately 2.28 m away in 3D.
These are nearby start-area positions, not an exact pose match: the original
screenshot is not timestamp-linked to that CSV sample, and the port start-slot
and orientation conventions are not yet reconciled. This telemetry narrows the
alignment search but cannot establish which original camera pose produced the
frame.

Source review of `scripts/am_diff.sh` explains the missing link: after clicking
DRIVE the harness takes an opportunistic `indrive` screenshot, and if the
monitor is still visible it retries after an 8-second wait (up to four shots).
The screenshot loop does not log the game session clock with each image. The
CSV's nearby stationary sample therefore cannot be assigned to this image from
the current artifacts; exact pose recovery needs a recapture path that records
both the image and telemetry time together.

The capture path is now instrumented: `telemread` starts before DRIVE, and each
`run${i}_indrive.png` gets a matching `.pose` sidecar with capture epoch, sample
rate, and the latest flushed CSV row. It was exercised in original run 300 on
Imola: the sidecar reports session 1, `et=16.122`, and position
`(-240.63,-27.33,424.82)` at 5 Hz. The frame shows the car in pit-out, and the
row's zero speed agrees with that view. Frame, sidecar, and CSV are preserved in
`../open-gtr2-evidence/ao5_camera_pose_20261227/original_run300/`. This validates
the pairing path and a plausible sample/frame relation, but does not fix run
260's missing timestamp or prove the old image's pose. Use sidecars on a fresh
same-track capture and verify `et`, session, track, and pose before claiming a
matched view.

The first launch attempt failed before window creation because `DISPLAY` was
unset; the corrected `DISPLAY=:99` run completed and the temporary camera file
and directory mode were restored. This was a launch-environment correction,
not a renderer change. Next align the fixed landmarks and recover the original
frame's timestamp/pose before measuring corresponding dashboard or windscreen
regions. Do not change renderer or material behavior from these captures alone.

### Exact-pose placement hook (2026-12-27)

Added test word `putpose=X,Y,Z,YAW_RAD[,T]`, implemented through the existing
placement path. The first implementation passed the requested XYZ directly to
`race_test_put()`, which interprets that position as AIW point R at the body
front. Source tracing then established that the original shared telemetry's
XYZ is the player's CG (`rfmap.c` calls `phys_vel_point_world()`), not point R.
Added `phys_place_aiw_cg()` to convert the requested CG into the AIW reference
using the loaded car's local CG and front reference. Two earlier direct-AIW
candidate headings, 0.193560 and 3.335150 rad, rendered different garage views;
those are preserved as
`../open-gtr2-evidence/ao5_camera_pose_20261227/port_pose_tests/yaw_0.19356.jpg`
and `yaw_3.33515.jpg` as superseded pose trials.

With CG conversion, a port Imola run placed the car at
`(-240.630,-27.330,424.820)` at 1.50 s with yaw `0.193560` rad. This is the
telemetry-derived placement yaw: `telemread` computes original heading as
`atan2(-oriZ.x, -oriZ.z)`, while the port's placement matrix makes that value
`180° - placement_yaw` (wrapped to the signed range). The paired original sample
is `168.91°`, which maps to `11.09° = 0.193557` rad, matching the supplied value
within the telemetry's displayed precision. The frame shows
the same pit wall, grandstand, and garage opening as the original run 300
pit-out frame. It is preserved as
`../open-gtr2-evidence/ao5_camera_pose_20261227/port_pose_tests/shared_cg_yaw_0.19356.jpg`
(SHA-256 `d07cc0ed6a6d8431cca04b01fe0dd240bf08bd66322b5d30c556950a7f20a796`).
This supports the CG-to-AIW position conversion and the telemetry-to-placement
yaw conversion, providing a same-track pose-matched scene view. It does not prove
which original cockpit camera record was active; remaining cockpit brightness and
material differences are not yet isolated from camera state.

### Cockpit and windscreen observation (2026-12-27)

The paired original frame visibly includes the cockpit, steering wheel, dash, and
windscreen. The writable test profile currently records `Starting View=1`; the
GTR2 camera specification maps 1 to Cockpit. This is consistent with, but is not
a runtime log of, the view selected during run 300. Both saved pose-pair images
are 1280×1024. At the matched Imola scene landmarks, the original's upper
windscreen band is opaque black, while the port frame shows sky through the
corresponding region. This is a direct observed rendering difference and makes
windshield alpha/blend or material setup the first AO5 discriminator to inspect.
The much darker port dashboard is a separate observation; do not attribute it to
the glass path without a controlled material/light comparison. Original frame
SHA-256 `034c4ee9afd09a00e1f9671613818198f96299a43f6c8c3720a85c2b62c4b6b1`;
port frame hash is recorded above. Camera state and subpixel pose remain unlogged
for the original frame, so this is scene-matched visual evidence rather than a
pixel-exact camera comparison.

### Original camera-selection cross-check (2026-12-27)

Read-only review of the same writable test-copy state found `Starting View=1`
in `UserData/Shovas/Shovas.PLR`; the camera mapping identifies index 1 as
Cockpit. The 03064 `.car` has no `Cameras=` override, while `UserData/defviews.cam`
has `LocalCam=COCKPIT`, vertical FOV 62 degrees, zero position offset, and pitch
offset -0.07 rad. The run 300 frame visibly contains the cockpit and there is no
documented camera-switch input in the capture path. Together these facts support
the inference that the nominal cockpit record was active for that frame. This is
stronger than the earlier configuration-only note, but remains an inference:
the sidecar records pose, not the live camera enum/FOV. The port fixture used the
same nominal FOV and pitch, so camera configuration alone is no longer a leading
explanation for the windscreen-band difference; exact live camera telemetry and
subpixel pose remain unverified.

The release cross-build passed after adding the new physics helper to generated
`physrp_names.h` mappings. Quick CI preflight's other checks passed, but
`code_quality --check` remains red on the single existing 161-line `load_mesh`
function in `game/track.c`; the new parser block was split into a helper and
adds no long function. This change affects test-only placement, not simulation
or renderer behavior.
