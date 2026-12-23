# GTR2 HUD Slice 2 — clean-room STEX.GTR / UIAssets.GTR asset loader (2026-12-23)

Implemented the runtime clean-room HUD asset loader for GTR2's install archives with the
procedural overlay retained as fallback.

## Code (`game/hud.c`)

- `Gtr2HudAssets` holds 16 textures loaded at session load (`gtr2_assets_load(root)` called from
  `hud_load`, freed in `hud_unload`):
  - `GameData/Teams/STEX.GTR`: `MOTECHUD.DDS` (DXT5 1024x1024), `MOTEC_SURROUND.TGA`
    (512x256), `PITMENU.DDS` (DXT5 1024x1024), `PITBOARD.DDS` (DXT5 256x512), and all 9
    `MOTEC_LED_{RED,BLUE,YELLOW}{,00,01}.BMP` (64x64).
  - `UIData/UIAssets.GTR`: `FNTHMOTL.TGA` (651x607), `FNTHMOTS.TGA` (361x1101),
    `FNTPITMN.TGA` (261x599).
- Each member is extracted with the existing `mas_index_extract()` (GMOTORMAS10 support), DDS
  entries decoded with `image_dds_decode()`, BMP/TGA with `image_decode()`, and uploaded with
  `glview_upload_rgba()`. LED BMPs are 24-bit black-backed images: alpha is set to max(r,g,b) so
  the black background is transparent.
- Rendering use (with fallback when texture missing): active assist marks use `MOTEC_LED_RED`
  (else green rect), the yellow flag uses `MOTEC_LED_YELLOW` (else yellow rect), the shift
  light uses `MOTEC_LED_RED` (else red rect). The remaining loaded textures (`MOTECHUD`,
  `MOTEC_SURROUND`, `PITMENU`, `PITBOARD`, fonts) are held for the next Slice-2 drawing pass;
  every draw site still has its procedural fallback.
- Log line on success:
  `hud: GTR2 HUD assets 16 (STEX 13: MOTECHUD 1024x1024, SURROUND 512x256, PITMENU 1024x1024, PITBOARD 256x512, LEDs; UIAssets 3: FNTHMOTL 651x607, FNTHMOTS 361x1101, FNTPITMN 261x599)`
- If archives/members are absent, `g_gtr2.count == 0` (no such log) and all drawing uses the
  procedural primitives.

## Verification

- Build: `scripts/build_pc_linux.sh --mode normal` passed.
- Normal capture (`hud_slice2`, same deterministic autotest as `hud_modecap3`: opponents=6,
  Allow HUD in cockpit=1, steps=1, pause at 20 s, Toggle_HUD at 21.2/21.8, shots at
  21.0/21.6/22.2): log line above present; checker `tools/hud_mode_diff_check.py --pos 2` =>
  **PASS**:
  - Full vs Off corners TL 15.121 / TR 9.188 / BL 8.030 / BR 10.974, centre 0.063.
  - Minimal vs Off box 17.284 (x1108..1268,y956..1012), other corners 0.014-0.024, centre 0.026.
  Artifacts: `/tmp/open-gtr2/evidence/an2/hud_slice2/` (`shot_0{0,1,2}.{tga,png}`,
  `result.json`, `log.txt`).
- Fallback capture (`hud_slice2_fallback`): temporarily moved the two archives out of the
  writable scratch copy `/tmp/open-gtr2/game-installs/GTR2Steam` (permissions restored, trap
  restore verified both files back). Log has no `GTR2 HUD assets` line; checker `--pos 2` =>
  **PASS**:
  - Full vs Off corners 13.174 / 7.364 / 9.607 / 13.664, centre 0.000.
  - Minimal vs Off box 17.623, other corners/centre 0.000.
  Artifacts: `/tmp/open-gtr2/evidence/an2/hud_slice2_fallback/`.
- Note: the generic `hud: rFHUD.mas or its font not found` log from `main.c` still appears on
  GTR2 sessions; it refers to the RF1 HUD and is harmless here.

## Still open (next Slice-2b)

- Draw `MOTECHUD.DDS` / `MOTEC_SURROUND.TGA` / `PITMENU.DDS` / `PITBOARD.DDS` and build the
  MoTeC fonts (`FNTHMOTL/S`, `FNTPITMN`) into the overlay replacing the procedural layout; the
  loader/exposure is ready.
