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

Next, recapture both engines on the same track and grid slot, record their
camera state, and align fixed track landmarks before measuring corresponding
dashboard or windscreen regions. Do not change renderer or material behavior
from this probe alone.
