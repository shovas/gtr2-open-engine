# HUD native placement / pit branches verification + AO5 sky discriminator (2026-12-23)

## Native sheet placement (hud_slice2c vs original run245)

Panel bounding boxes (diff vs Off frame, thr=15): port native panels match the original's to ~1 px:
TL (10,10)-(236,56) vs orig (11,10)-(237,57); TR (963,11)-(1266,56) vs (963,11)-(1267,57);
TL2 (10,63)-(236,126) vs (11,64)-(237,127); TR2 (963,64)-(1266,160) vs (963,63)-(1267,162);
BR identical (821,789)-(1279,1023). BL panel extent matches (13..315, 883..1012) but fragments at
thr=15 because the sheet's BL panels are semi-transparent over the dark cockpit.

Dynamic text was undersized (font_l cells are 65x101, so k must be ~2-3 for readable glyphs):
corrected scales/positions in `gtr2_hud_draw_native()` (POS k1.6, LAP k1.6, BEST/CUR/SPLIT k1.5,
NEXTPREV k1.0, FUEL k1.4 at nx120, GEAR k2.6 at nx750, SPEED k1.6, RPM k1.4).
Bright-pixel counts (max>150) slice2b -> slice2c: POSval 204->273, LAPval 139->543,
BESTval 29->101, CURval 104->333, SPLITval 29->101, FUELval 306->455, GEARval 4->37,
SPEEDval 326->395, RPMval 356->571. Checker (`hud_slice2c`, pos2): PASS — Full corners
15.007/14.140/9.289/21.244 centre 0.090; Minimal box 20.975, other corners 0.021-0.038.
Caveat: gear glyph remains much smaller than the original's digit (37 vs ~960 bright px in the
gear box, incl. sheet arc) and OCR legibility is poor on both engines; exact value placement
still wants a human visual pass.

## Pit branches

- PITMENU (pit_state>=2): `hud_pitcap` shot_02 at pitdrive state 2: centre mean 0.778 vs 0.197
  pre-pit — full-screen sheet present. ✓
- PITBOARD (pit_state==1): `hud_pitboard` (Request_Pit accepted t=16.02, shots 16.6/18.0/19.4):
  board rect (950,200)-(1270,489) has 10,585 static orange px in all three frames vs 0 in no-pit
  frames — branch present. ✓
- Caveats: PITMENU is stretched full-screen and PITBOARD placed at a guessed rect (950,200);
  neither verified against the original's pit visuals (no original pit capture in evidence).

## AO5 sky discriminator (one-step, planner_review_20261223b §4)

Identical Imola captures, only `~Sky After The Scene` differs (via rfvita_options.ini; log
confirms =1/=0; NVIDIA GTX 1060 Vulkan via Wine). Paused scene, sky-region luminance:

| frame | top strip mean | dark(<8) frac | top-centre mean | bright(>80) frac |
|---|---:|---:|---:|---:|
| port SkyAfter=1 (default) | 0.078 | 0.23 | 0.070 | 0.04 |
| port SkyAfter=0 | 0.101 | 0.03 | 0.101 | 0.04 |
| original run245 | 0.379 | 0.01 | 0.272 | 0.50 |

Read: SkyAfter=0 removes most near-black pixels (dark 23%->3%) but the sky stays ~3.7x darker
than the original — a contributor, not the main cause. Next suspects per log: skybox material/
texture binding (`LOGOMAP.MAS absent` note; `SKYBOXI ... 0 dome batches of SKY`) or exposure.
No default change made. Artifacts: `/tmp/open-gtr2/evidence/an2/ao5sky{1,0}/`,
`hud_slice2c/`, `hud_pitcap/`, `hud_pitboard/`.
