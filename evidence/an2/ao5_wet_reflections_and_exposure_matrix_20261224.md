# AO5 Wet-Reflection Characterization (Item 2) & Tonemap Exposure 1.5 Multi-Scene Evaluation (Item 4) — 2026-12-24

**Scope:** Visual + quantitative evaluation across **2 tracks (`4Imol`, `4Monza`) × 3 weather/time conditions (`day dry`, `day rain`, `night dry`)** plus multi-car rain (`opponents=4`) on `dist/rfpc` (`6a4eba7`, `T.exposure = 1.5`, `RREFLECT*` skip, dry `*R` rain-dome hide, fixed weather seed `0x113493A4`), with original GTR2 Imola captures (`run260` dry, `run264` medium rain `0.5`, `run265` heavy rain `0.7`, `run263` full rain `1.0`) as visual references. All 12 port PNGs were directly visually inspected (`1280×1024`, GTX 1060 / NVIDIA `580.196.11` / Vulkan 1.4.312). **Correction (2026-12-27):** the original and port cockpit screenshots are not camera-aligned: the sunstrip, dashboard, and road horizon occupy different vertical positions. Same-coordinate cockpit crops therefore do not sample corresponding surfaces, so cockpit means below are descriptive per-image values, not a valid brightness ratio or controlled comparison.

**Raw captures & logs:** `${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_matrix_20261224/` (port) and `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run26{0,3,4,5}_indrive.png` (original).

## Camera-setting audit (2026-12-27)

- Read the original GTR2 `UserData/Shovas/Shovas.PLR` and the port capture profile at
  `${TMPDIR:-/tmp}/open-gtr2/game-installs/RF1Vanilla/UserData/Shovas/Shovas.PLR` (read-only).
  Both use `Starting View="1"` (cockpit). The original profile has no `Vertical FOV Angle`
  key; the port profile contains `Vertical FOV Angle="9"`. The port's `display_vfov_rule()`
  clamps values below 34 to 34 with its default PC setting, and 34 selects the vehicle-camera
  FOV (`game/display.c:167-176`, `game/race_cameras.c:447-450`). Thus neither capture establishes
  an explicit FOV override; both are expected to use the selected vehicle camera's own FOV.
- Seat settings are effectively zero in the inspected profiles: original `Seat Adjustment Aft`
  is `-0.00023256`, original Up is `0`; port Aft and Up are `0`. This tiny longitudinal difference
  does not explain the visibly different framing by itself. No FOV/seat adjustment is justified
  from the current screenshots.
- The car identity is now confirmed on both sides. Original run 260 telemetry identifies the
  player as `Porsche GT3-RS`; its GTR2 PLR's `Vehicle File` is
  `.../03064_NGT_PORSCHE_GT3.CAR`. The port capture log independently records
  `03064_NGT_PORSCHE_GT3.car` as player body 1. That `.car` references
  `PORSCHE_996GT3RS.cas`, matching the stock original vehicle's graphics family. This removes
  different-car identity as the explanation for the framing difference.
- The selected cockpit camera record and effective camera FOV/eye pose are still absent from the
  capture metadata. The inspected 03064 `.car` has no `Cameras=` or `Cockpit=` key, so the port
  loader requests `default.cam`, but no such camera file exists in the GTR2 test root and no raw
  member-name string was found in its 623 `.GTR` files. Source fallback `vc_fixed()` in
  `game/race_cameras.c` therefore creates the port's fixed cockpit camera with a 45-degree
  vertical FOV and zero position/orientation offsets. **Correction:** the previously recorded
  72.5-degree FOV and nonzero offsets came from the separate RF1Vanilla `default.cam`, not the
  GTR2-root run, and were not valid for this comparison. The original's installed
  `UserData/defviews.cam` `LocalCam=COCKPIT` record has `Fov=(82.5, 62.0)`, zero position offset,
  and `OrientationOffset=(-0.07,0,0)`. With no PLR FOV override, the original/port FOV difference
  is therefore 17 degrees (62 vs 45), and pitch offset differs. The earlier original capture did not log its active camera record, so 17 degrees is the nominal configuration difference, not a live measured difference. The controlled port run
  with `Vertical FOV Angle=62` verifies that an override can match the configured original FOV. Next align
  original and port cockpit pose (including the known pitch-offset difference) and fixed track
  landmarks, then measure corresponding cockpit regions. This is a camera-matching experiment
  only; do not change renderer/material behavior from the existing unaligned screenshots.
- **Controlled port FOV application and capture attempts (2026-12-27):** temporarily set
  `Vertical FOV Angle=62` in the writable GTR2 test profile and restored the exact profile from
  random temporary backups in `finally` paths. The first `am_diff.sh --engine port --mode brake`
  run's log contains `fov 62.0`, confirming the setting reached the port runtime; it captured a
  `100->0` telemetry result of 2.672 s but ended at the harness's 180 s timeout (`rc=124`). A
  bounded `quitafter=6` capture then exited cleanly and saved a frame, but the frame was a rear
  view rather than the cockpit (`${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_fov62_rear_view_20261227.png`). A second bounded run tried
  the test command `Camera_Change@1+0.1`; the command was absent from the runtime log and no frame
  was captured. These attempts verify FOV setting application but do not provide a matched
  cockpit screenshot or brightness comparison. The second run log is
  `${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_cockpit_fov62_camera_change_20261227.log`; the first run files remain under
  `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run980/`.
- **Bounded cockpit capture (same date):** a direct `quitafter=6` race run at 62° exited cleanly
  (`quitafter: clean exit requested`) and saved a valid cockpit frame at
  `${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_fov62_shiftcam_20261227.png`; the run log is beside it.
  Runtime log records `fov 62.0` and player body `03064_NGT_PORSCHE_GT3.car`. The attempted
  Shift key event did not execute (`xdotool` could not load `libxdo.so.3`), so the frame reflects
  the run's starting view, not a proven camera-change transition. Visually, the fixed Imola start
  line is close in vertical position to original run 260, but the overhead bridge and cockpit
  landmarks remain vertically displaced. Thus FOV is controlled and cockpit imagery is captured,
  while camera pose/eye alignment remains incomplete. Do not use pixel brightness from these frames
  as a matched-surface measurement yet.
- **Input-path diagnosis and parser fix:** before the fix, `cmd=Camera Change@...` was truncated at
  whitespace and logged `"Camera" = UNKNOWN`. Changed `cmdt_parse()` to scan through spaces until
  timing/comma/line delimiters, then let its existing longest control-name match resolve the full
  control. Rebuilt the port and ran a bounded `quitafter=6` case with
  `cmd=Camera Change@5+0.1`; the clean runtime log now says
  `cmd: test item "Camera Change" = Push To change camera view at 5.00 s, held 0.10 s`.
  `cmdtest` state logs show `camera Cockpit` at t=4.02 s and `camera TV Cockpit` at t=5.01 s;
  the run then exits cleanly by `quitafter`. The transition is now verified. A saved post-transition
  frame and log are at `${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_fov62_transition_20261227.png` and
  `${TMPDIR:-/tmp}/open-gtr2/evidence/ao5_fov62_transition_20261227.log`. The separate PLR-bound
  Shift injection remains failed because `xdotool` could not load `libxdo.so.3`; it is no longer
  needed for the test-word route. Match the starting Cockpit view's eye pose and fixed landmarks
  against the original before comparing corresponding surface brightness.
  Only after that alignment should corresponding dashboard/wheel regions be measured. Keep
  exposure at 1.5 and make no lighting/material change from the current unaligned screenshots.

---

## 1. Quantitative Multi-Scene Crop Matrix (`1280×1024`)

Crops: `road (550,520)-(950,680)`, `sky (200,30)-(1000,180)`, `cockpit (440,760)-(840,980)`, `kerb_hi (100,560)-(420,680)`. `road_d` = fraction of pixels with mean lum `< 16/255`; `clip` = fraction with any channel `>= 250/255`.

| Scene | `road_m` | `road_d` | `sky_m` | `sky_rgb` | `ckp_m` | `kerb_m` | `clip` |
|---|---:|---:|---:|---|---:|---:|---:|
| `orig_imola_dry_260` | 0.215 | 0.128 | 0.069* | (0.07, 0.07, 0.06) | 0.214 | 0.147 | 0.000 |
| `orig_imola_medrain_264` | 0.195 | 0.145 | 0.045* | (0.04, 0.05, 0.04) | 0.174 | 0.133 | 0.000 |
| `orig_imola_heavyrain_265` | 0.149 | 0.164 | 0.041* | (0.04, 0.04, 0.04) | 0.141 | 0.107 | 0.000 |
| `orig_imola_fullrain_263` | 0.114 | 0.217 | 0.030* | (0.03, 0.04, 0.03) | 0.116 | 0.083 | 0.000 |
| `port_imola_day_dry` | 0.256 | 0.011 | 0.123 | (0.10, 0.12, 0.15) | 0.044 | 0.506 | 0.000 |
| `port_imola_day_medrain` | 0.079 | 0.494 | 0.012 | (0.01, 0.01, 0.01) | 0.005 | 0.228 | 0.000 |
| `port_imola_day_heavyrain` | 0.065 | 0.551 | 0.009 | (0.01, 0.01, 0.01) | 0.004 | 0.187 | 0.000 |
| `port_imola_day_heavyrain_cars` | 0.078 | 0.084 | 0.007 | (0.01, 0.01, 0.01) | 0.003 | 0.076 | 0.000 |
| `port_imola_night_dry` | 0.040 | 0.661 | 0.001 | (0.00, 0.00, 0.00) | 0.002 | 0.160 | 0.000 |
| `port_monza_day_dry` | 0.119 | 0.000 | 0.126 | (0.13, 0.13, 0.12) | 0.032 | 0.263 | 0.000 |
| `port_monza_day_heavyrain` | 0.043 | 0.793 | 0.013 | (0.01, 0.01, 0.01) | 0.005 | 0.133 | 0.000 |
| `port_monza_night_dry` | 0.007 | 0.997 | 0.003 | (0.00, 0.00, 0.00) | 0.003 | 0.137 | 0.000 |

*\*Note on Original `sky_m`: in original GTR2's cockpit view the Porsche's upper windscreen sunstrip covers `y=30..180`; visible sky sits between the sunstrip and trees (`y=300..360`), where original dry shows bright light-blue sky with soft white clouds and rain shows overcast grey-brown.*

### Port Rain Confirmation & GPU Performance

| Scene | FPS | GPU ms | `reflections` ms | `rain's maps` ms | `rain` | Wet Road Batches |
|---|---:|---:|---:|---:|---:|---|
| `imola_day_dry` | 16.9 | 27.73 | 0.00 | 0.00 | 0.00 | 927 / 2209 |
| `imola_day_medrain` | 10.9 | 49.12 | 1.14 | 6.89 | 0.50 | 927 / 2209 |
| `imola_day_heavyrain` | 11.2 | 51.59 | 1.20 | 7.31 | 1.00 | 927 / 2209 |
| `imola_day_heavyrain_cars` | 9.8 | 57.85 | 1.38 | 7.01 | 1.00 | 927 / 2209 |
| `imola_night_dry` | 11.6 | 21.44 | 0.00 | 0.00 | 0.00 | 927 / 2209 |
| `monza_day_dry` | 12.6 | 46.66 | 0.00 | 0.00 | 0.00 | 1335 / 2327 |
| `monza_day_heavyrain` | 18.1 | 19.76 | 0.63 | 1.94 | 1.00 | 1335 / 2327 |
| `monza_night_dry` | 28.3 | 8.25 | 0.00 | 0.00 | 0.00 | 1335 / 2327 |

---

## 2. Verdict on Item 2 — AO5 Wet-Reflection Comparison (`RREFLECT*` Skip)

- **Original GTR2 (`run260` vs `run264`/`run265`/`run263`):** Dry asphalt is matte grey; medium/heavy/full rain adds windscreen raindrops, vertical rain streaks, overcast sky, and a subtle glossy wet sheen/reflection on the asphalt (softly modulated by `REFLECTNOISE.DDS`/`DRYINGLINE.DDS`).
- **Open-GTR2 port with `RREFLECT*` skipped (`imola_day_medrain`, `imola_day_heavyrain`, `imola_day_heavyrain_cars`, `monza_day_heavyrain`):**
  - **Wet reflections are NOT lost — they are actively rendered by Open-rFactor's built-in `~Wet Track Look` + `~Wet Reflections` SSR pass on `Track*.gmt` (`927/2209` batches at Imola, `1335/2327` at Monza; reflection pass cost `0.63–1.38 ms`).**
  - Direct visual inspection confirms clear inverted reflections of the **start gantry, blue bridge, green right wall, white left kerb/grass** (Imola med/heavy rain), **opponent cars ahead on the grid** (`imola_day_heavyrain_cars`), and **both grandstands, Beta bridge, and start lights** (`monza_day_heavyrain`).
- **Decision:** **Keep the `RREFLECT*` instance skip in GTR2 mode permanently.** No separate GTR2 planar `RREFLECT*` live-reflection pass is needed.

---

## 3. Verdict on Item 4 — Tonemap Exposure `1.5` Multi-Scene Evaluation

- **Zero highlight clipping (`clip = 0.000`) across all 8 port scenes** (Imola & Monza, day/rain/night), including Imola's bright sunlit left kerb (`kerb_m = 0.506`).
- **Dry day road parity:** Port Imola dry (`road_m = 0.256`, `road_d = 0.011`) tracks Original Imola dry (`0.215`) closely with crisp asphalt texture and zero shadow acne; Monza dry (`0.119`, `road_d = 0.000`) is cleanly readable without black crush.
- **Decision:** **Keep `T.exposure = 1.5`.** Do not attempt to fix dark rain scenes or dark cockpits by pushing `T.exposure` further — the real causes are identified in §4 below.

---

## 4. Direct Visual Findings — Two Real Remaining AO5 Defects (Not Exposure!)

1. **Direct Visual Rebuttal of `1deb9b4` ("DAY-dome sky blowout") & Root Cause of Midnight-Dark Sky in Day/Rain:**
   - Visual inspection of `ao5daydome_after_fixedseed/shot_00.png` (taken with `30e8127` binding `DAY` dome to `~Dynamic Sky`) proves there was **NO highlight blowout**: the sky rendered as natural daytime blue sky with soft volumetric white stratocumulus clouds (`seed 0x113493A4`). The text-only revert (`1deb9b4`) saw `sky_m = 0.7576` over a white cloud inside `(200,30)-(1000,180)` and misclassified a daytime cloud as "blowout".
   - Without `DAY`-dome binding (current HEAD), `~Dynamic Sky` logs `0 dome batches of SKY` and stays OFF on all GTR2 tracks, leaving static `DAY`/`DAYR` domes dark navy in dry daylight (`sky_m = 0.123–0.126` on Imola & Monza) and **pitch black `#020202` (`sky_m = 0.007–0.013`) in daytime rain** (because rain lighting drops `sun = 0.000`, `scene light = 0.21–0.25`). The wet asphalt SSR then mirrors that pitch-black sky, making daytime rain look like midnight (`road_m = 0.043–0.079`).
   - **Disposition:** This test was completed with direct visual inspection; dry day, heavy rain, night, and Monza checks are recorded in `evidence/an2/ao5_dynsky_day_dome_visual_proof_20261224.md`. Retain the validated binding and wet SSR path.
2. **Cockpit appearance remains an open visual gap; the prior numeric comparison is invalid:**
   - The port cockpit looks very dark in the inspected captures, while the original cockpit is visibly brighter. However, the previous `ckp_m = 0.032–0.044` dry / `0.003–0.005` rain versus original `0.214` dry / `0.141` rain values came from the same screen coordinates despite different camera framing. They do **not** establish a 5×/35× surface-brightness difference.
   - Next evidence step: match cockpit camera pose/FOV and identify corresponding dashboard/wheel regions (or compare the same material in a controlled scene) before testing AO, directional lighting, material color, or shadow reception. Keep exposure at `1.5`; no lighting/material change is supported by the current measurement.
