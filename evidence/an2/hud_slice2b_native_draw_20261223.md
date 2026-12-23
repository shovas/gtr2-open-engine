# GTR2 HUD Slice 2b — native MOTECHUD / MoTeC-font drawing with procedural fallback (2026-12-23)

Uses the Slice-2 loaded assets in the GTR2 overlay; the procedural overlay stays as fallback.

## What the native assets are (clean-room inspection, scratch only)

`GameData/Teams/STEX.GTR` members are GTR2's own HUD sheet: `MOTECHUD.DDS` is a 1024x1024
alpha atlas whose seven non-transparent panels map 1:1 (after stretching the 1024 square to the
screen: x*sw/1024, y*sh/1024) to the original's screen HUD regions measured from
`run245_hudtoggle_3.png` vs `run245_hudtoggle_2.png`:
- `(8,10)-(189,56)` + `(8,64)-(189,126)` -> screen top-left (11,10)-(237,127)
- `(770,11)-(1013,56)` + `(770,64)-(1013,160)` -> screen top-right (963,11)-(1267,162)
- `(10,883)-(252,944)` + `(10,951)-(252,1012)` -> screen bottom-left (13,882)-(316,1012)
- `(657,789)-(1023,1023)` -> screen bottom-right (821,789)-(1279,1023)
The sheet carries baked labels (POS, BEST LAP, SPLIT GAP, SPEED, MoTeC, ...). `MOTEC_SURROUND.TGA`
(512x256) is the MoTeC bezel; `MOTEC_LED_*` are 64x64 LEDs; `FNTHMOTL/FNTHMOTS/FNTPITMN` parse as
ISI bitmap fonts (cells 65x101/60 glyphs, 36x50/220 glyphs, 26x26/224 glyphs);
`PITMENU.DDS`/`PITBOARD.DDS` are the pit menu/board sheets.

## Code (`game/hud.c`)

- Added `gtr2_text()` (Motec `HudFont` at 8*k x 10*k per cell, right-align option; built-in
  `glview_text` fallback) and `gtr2_nx/ny` (1024-sheet to screen mapping).
- `FNTHMOTL/FNTHMOTS/FNTPITMN` are now built with `font_build()` at load (3 font textures instead
  of raw textures), freed in `gtr2_assets_unload`; log reports sheet dimensions and glyph counts.
- `gtr2_hud_draw_native()` (used for HUD=1 when `MOTECHUD.DDS` is present):
  - draws `MOTEC_SURROUND.TGA` under the bottom-right sheet region, then `MOTECHUD.DDS` stretched
    across the screen;
  - draws dynamic values only (baked labels stay from the sheet): POS, NEXT/PREV name+gap, LAP
    time, BEST/CURRENT/SPLIT values right-aligned, fuel value, PIT/warning flags, yellow LED,
    8 assist LEDs on the baked icon row, SPEED/gear/RPM values and shift LED in the bottom-right;
  - pit states: `PITMENU.DDS` full-screen when `pit_state >= 2`, `PITBOARD.DDS` panel when
    `pit_state == 1`, with `FNTPITMN` text (path not exercised in the capture run).
- HUD=2 minimal box and HUD=1 procedural fallback now use the Motec fonts when present; when the
  archives are absent g_gtr2 stays empty and the existing procedural overlay (with glview_text and
  colored rectangles) draws unchanged.
- `hud_frame` dispatch: `hud==2` minimal; else `g_gtr2.motec_hud.tex ? native : procedural`.

## Verification

- Build: `scripts/build_pc_linux.sh --mode normal` passed.
- Normal capture `hud_slice2b` (opponents=6, Allow HUD in cockpit=1, steps=1, pause at 20 s,
  Toggle_HUD 21.2/21.8, shots 21.0/21.6/22.2; timeout raised to 220 s because the original 120 s
  killed the run around t=19 s when fixed-step frames plus startup took longer):
  - Log: `hud: GTR2 HUD assets 16 (... UIAssets 3: FNTHMOTL 651x607 60 glyphs, FNTHMOTS 361x1101 220 glyphs, FNTPITMN 261x599 224 glyphs)`.
  - Checker `--pos 2`: **PASS** — Full vs Off TL 13.503 / TR 12.700 / BL 9.119 / BR 19.962,
    centre 0.124; Minimal box 21.035 (x1108..1268,y956..1012), other corners 0.029-0.053,
    centre 0.051.
  - Artifacts: `/tmp/open-gtr2/evidence/an2/hud_slice2b/`.
- Fallback capture `hud_slice2b_fallback` (STEX/UIAssets temporarily moved out of scratch copy,
  perms restored, trap verified): no `GTR2 HUD assets` log; checker **PASS** — Full corners
  15.886 / 11.106 / 9.505 / 12.416, centre 0.061; Minimal box 17.802, other corners 0.015-0.025,
  centre 0.024. Artifacts: `/tmp/open-gtr2/evidence/an2/hud_slice2b_fallback/`.

## Caveats / next

- Dynamic text/logos positions over `MOTECHUD.DDS` are approximate (derived from component
  bounding boxes + OCR, not a pixel-perfect visual pass); a planner/human visual review of
  `hud_slice2b/shot_00.png` is needed to refine exact value placement and confirm the pit
  branches (`pit_state` 1/2/3) visually.
- `MOTEC_LED_BLUE`, `MOTEC_LED_*00/*01` are loaded but only the red/yellow lit LEDs are drawn; `FNTCMOTM`/`FTIM24HUD` remain in `UIAssets.GTR`, not loaded yet.
