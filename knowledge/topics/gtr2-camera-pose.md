# GTR2 cockpit camera pose and the port's vehicle-camera fallback

## Scope and source map

- Original installed-user camera settings: `UserData/defviews.cam`,
  `LocalCam=COCKPIT`.
- Port vehicle camera loader and fallback: `game/race_cameras.c`,
  `load_vehicle_cams()`, `vc_fixed()`, `attached_cam()`.
- Runtime camera telemetry: `camlog_frame()` in `game/race_cameras.c`.
- Current experiment: `evidence/an2/ao5_camera_pose_probe_20261227.md`.

## Findings

- **Observed from the owned GTR2 test copy:** its cockpit `defviews.cam` record
  specifies FOV `(82.5, 62.0)`, zero position offset, and pitch offset `-0.07`
  rad. The original screenshot used for AO5 did not log its active record.
- **Source fact:** when a vehicle camera file has no `COCKPIT` block,
  `vc_fixed()` supplies vertical FOV 45 degrees, zero pose offsets, and its
  default clip/LOD/rates. Vehicle files without `Cameras=` request `default.cam`
  from the vehicle tree; `load_vehicle_cams()` parses that file when found.
- **Tested in the port:** a temporary `default.cam` fixture using the nominal
  original FOV and pitch produced `camlog` at 62 degrees, sight Y `-0.069943`,
  and the expected cockpit eye point. Its watched-car projection was outside the frame; it is not
  a world-position measurement. This confirms file loading and runtime
  camera application, not that the original comparison screenshot used that
  camera state or that the track positions match.
- **Unresolved:** the broad windscreen band and dark dashboard remain visible in
  the port capture. The run-300 profile has `Starting View=1`, the 03064 car has
  no `Cameras=` override, and `defviews.cam` defines the cockpit record used by
  the port fixture; this supports but does not prove that the original record
  was active because the pose sidecar has no camera telemetry. The nominal FOV
  and pitch match, so configuration mismatch is no longer the leading
  explanation. Exact live camera state and subpixel pose remain unverified.

## Retrieval and limitations

Use this topic for cockpit FOV, camera pose, `default.cam` loading, and AO5
surface comparisons. Keep the original capture separate from the port fixture
capture. The fixture image is outside the repository because it contains
rendered GTR2 content.
