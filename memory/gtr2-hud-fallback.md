# GTR2 in-race HUD fallback (`~GTR2 HUD`)

2026-12-22. Read when working `game/hud.c`'s GTR2 overlay, its toggle, or HUD capture
comparisons. Details: `evidence/an2/gtr2_hud_gap_20261222.md`,
`evidence/an2/gtr2_hud_manual_spec_20261222.md` (GTR2 manual HUD spec + gap table),
`evidence/an2/planner_review_20261222c.md` §4.

- **The first slice exists**: when the RF1 HUD assets fail to load (`!g_loaded`, the
  GTR2-content case) `hud_frame` calls `gtr2_hud_draw` + `hud_commands` behind
  `port_on(PORT_GTR2_HUD)`; draws top-right LAP/BEST/CURRENT/SPLIT, bottom-left
  fuel/gear/speed, bottom-right speed/RPM, POS cluster with the UI font. Verified on
  screen in `hudlog2/3` runs. `hud_frame` must be reached at the in-pass call site
  (`main_drive.c` 685; the 596 call's quads are discarded).
- **PC default is 0 (bug):** `port.c` row `{"~GTR2 HUD", 1.0f, NAN, 0.0f}` is
  `(key, vita, vita_emulator, pc)`; on PC the fallback is off unless a profile's
  `rfvita_options.ini` says `~GTR2 HUD=1`. Set pc=1.0 (RF1 loaded content is
  unaffected because it requires `g_loaded`). (tested: port.c + run logs)
- **Profile path for test fixtures:** `settings_load` reads
  `<own_root>/UserData/<player>/<player>.PLR` and then `rfvita_options.ini` in that
  same `UserData/<player>/` dir. The working `hudlog2` run has the full profile at
  `dist/rfpc/run/hudlog2/UserData/Shovas/`; `hudpage*` put the ini under root
  `Shovas/` or omitted the PLR there, so every one logged `GTR2 HUD=0`. The `port
  choices (PC)` log line does reflect the loaded ini (it showed GTR2 HUD=1 for
  hudlog2), contrary to the earlier worker note. `hudtest_step` logs `hud_page()+1`
  before applying the step, so expect "hudtest page 1" then "hudtest page 2".
  (tested: dist/rfpc/run/hud*/logs + ini paths)
- **Pages are unobserved on GTR2**: the original capture shows one composite HUD
  (POS, lap/session time, fuel, aids, MoTeC dial). Display Mode, menu arrows (HUD shown
  or hidden) and pit keys produced no page change; PLR controls have no MFD binding.
  Do not build the RF1 7-page model on GTR2 content unless GTR2 pages are actually
  observed. (observed: four capture attempts)
- **Visible mismatches to fix vs capture:** top-right is `LAP 01/ 0:09:47` (lap /
  session time), not `LAP 01/255`; bottom-left `FUEL 49.9/22` style, not `FUEL 50%`;
  aid icons/PIT button/MoTeC arc/real gap values not drawn; remove any debug labels
  (`PAGE n:`) from the release drawing. Toggle HUD key (PLR `Toggle HUD`, key 2) works
  on the original. (observed)
- **`hudcmd4` (21:37) profile copy bug:** `cp -r dist/rfpc/run/hudlog2/UserData "$RUN/"`
  when `$RUN` does not exist copies UserData's CONTENTS (`Shovas/` with PLR+ini) to the
  run root, not `$RUN/UserData/`. The log then says `GTR2 HUD=0` again. Create `$RUN`
  first and copy to `$RUN/UserData/Shovas/`.
- **The "Car Tool guard" conclusion (`9770e65`) is wrong:** `cartool_on()` in
  `game/cartool_public.c` returns 0 unconditionally in rfpc.exe; the `!cartool_on()`
  gates always pass. The missing `hud_commands` calls came from `PORT_GTR2_HUD=0` due
  to the misplaced profile ini. `0d92554` (display_mode rising edge from `cs->value`)
  is a valid cmd-input fix; re-test with the fixed layout.
- **Hygiene:** the temporary `pagetrace` fprintf was reverted after the 21:37 run;
  keep it out of commits. (observed 2026-12-22 21:37)
- **Port-side page test result is NOT GTR2 page evidence:** Display Mode/Menu keys still
  produced no page change on the original; the four captures stand. Fix the default PC
  HUD on and the visible layout first.


## Update 2026-12-22d — PC default fixed; RF1 pages are not GTR2 HUD

- **PC default fixed** (`8744e86`): `port.c` row is now `{"~GTR2 HUD", 1.0f, NAN, 1.0f}`;
  the fallback is on by default on PC (verified fallback `on=1`, page 0->1->2 with
  `cmd=Display_Mode`). The profile-path fixture issue remains true for runs that try to
  override via `rfvita_options.ini` (must be `UserData/Shovas/`); `cartool_on()` is 0.
- **GTR2 HUD is one composite overlay, no MFD pages.** The GTR2 manual section UNDERSTANDING
  THE HUD lists A Position, B Next Car, C Previous Car, D Lap, E Best Lap, F Current
  Lap, G Split Lap, H Low Fuel, I High Engine Temp, J Pit Indicator, K Speedometer,
  L Tachometer, M Gear, N Shift Light, and 8 Assists (Steering, Braking, Stability, Spin
  Recovery, Damage, Shifting, Traction Control, ABS; disabled greyed). Spacebar is
  "LCD Mode" (dashboard LCD), not an overlay page key. Original captures showed no
  page change. Therefore the worker's RF1 7-page renderer in the fallback (aef0c05,
  c166808, b174d71) is **not GTR2 behaviour** - remove/gate it; keep RF1 pages for RF1
  content only. (observed: manual `/home/agentshare/simwiki-files/gtr2-manual.txt`
  lines 188-200, 728-760 + captures)
- **Fill real values from existing helpers:** NEXT/PREV gaps from `standings()` +
  `race_gap()`/`fmt_gap`; BEST from best split/`race_best_lap`; CURRENT with the 15 s
  after-line rule; SPLIT gap from `split_now` vs best; LAP = `LAP %02d/` + session time
  (capture `LAP 01/ 0:09:47`); fuel via `fuel_text()` (`litres/laps`, capture
  `FUEL 49.9/22`); PIT lit if `pit_state` or `penalty`; low-fuel `fuel_low`; overheat
  `overheat`; yellow `yellow_lit`; speed/gear/RPM + shift light at `up_rpm`; 8 aid
  indicators. Details/gap table: `evidence/an2/gtr2_hud_manual_spec_20261222.md`.

## Update 2026-12-23 — fallback is the manual's composite overlay only

- The RF1 page block in `gtr2_hud_draw` (the `if (g_page > 0)` label/contents block)
  is removed (`28a73c8`): the GTR2 manual HUD is one composite overlay (A–N + 8 assists), no MFD
  pages. `hud_frame`'s `!g_loaded` branch no longer calls `hud_commands` (the page-key
  handling and `step_page`/`display_mode` paging are the RF1 loaded-HUD path only).
- `gtr2_hud_draw` now fills the real fields: A POS, B/C NEXT/PREV with `race_gap` +
  `fmt_gap`, D `LAP %02d /` + h:mm:ss session time, E BEST, F CURRENT (15 s rule),
  G SPLIT GAP, fuel via `fuel_text`, H low fuel, I overheat, J PIT, yellow flag,
  8 assists, K speed, M gear (`gtr2_gear`), L rpm + tach bar, N shift light.

## Update 2026-12-23a (planner review `evidence/an2/planner_review_20261223a.md` §2) — 5 defects in `28a73c8` + native `STEX.GTR`/`UIAssets.GTR` assets found

- **5 bugs in `28a73c8` (verified in `hudoverlay2/frame22.png` + `game/hud.c`):**
  1. **Coordinate space bug:** `glview_rect`/`glview_text` take actual pixels (`sw×sh`), not
     `1024×768`; `kx=0.8f, ky=0.75f` shifts the top-right box 25 % inward and floats bottom-left
     and bottom-right clusters mid-screen across the windshield/fence, with no dark backdrop
     behind RPM/speed/gear. Anchor directly to `(sw, sh)`.
  2. **`Toggle HUD` & `visible` broken:** `!g_loaded` ignores `visible`, ignores `race_follow_ai()`,
     and lacks GTR2's PLR bindings (`Control - Toggle HUD="(0, 3)"` key 2, `Control - Toggle MoTeC`,
     `HUD="0|1|2"` None/Full/Minimal, `Allow HUD in cockpit`, `Minimal HUD`, `Minimal HUD Position`).
  3. **`yellow_lit` bug:** `16 + 8*8*strlen(line) + 8` uses 64 px/char (`x≈600`, off-box) and draws
     a duplicate square bottom-left.
  4. **Assist row:** `DAMAGE` clips `SHIFT`'s square at `62 px` pitch; `frame22.png` shows `STAB`
     lit **green** (`Stability Control="1"`), not grey.
  5. Verify on a **multi-car** green race (`opponents=6`) so `NEXT/PREV` gaps and corner bounds
     are tested.
- **Native GTR2 HUD & pit assets exist in the user's owned install (clean-room runtime load):**
  - `GameData/Teams/STEX.GTR` (137 members): `MOTECHUD.DDS`, `MOTEC_SURROUND.TGA`,
    `MOTEC_LED_{BLUE,RED,YELLOW}*.BMP`, `PITMENU.DDS`, `PITBOARD.DDS`, `PITEXIT_{LEFT,RIGHT}.TGA`,
    `CORNER_*.TGA`, `REPLAY.DDS`.
  - `UIData/UIAssets.GTR`: `FNTHMOTL.TGA`, `FNTHMOTS.TGA`, `FNTCMOTM.BMP`, `FNTPITMN.TGA`,
    `FNTPITBD.BMP`, `FTIM24HUD.BMP`.
  Load at runtime via `mas.c` (same pattern as RF1 `rFHUD.mas`) instead of hand-coding a dial.
- **Side finding (`AO5`):** `hudoverlay2/frame22.png` also shows **pitch-black Imola asphalt and
  pitch-black sky** + start-light sprite artifacts — elevated to top post-queue priority (`AO5`).

## Update 2026-12-23b — Slice 1B fixes applied (layout anchoring, yellow flag, assist pitch, visible)

Planner review 2026-12-23a defect fixes, applied in `game/hud.c` `gtr2_hud_draw`:
- **Layout anchored to the screen**: the old kx=0.8/ky=0.75 design mapping mixed design
  and screen px; the clusters are now placed from `sw`/`sh` (top-left at x=8, top-right
  at x=sw-338, bottom band at y=sh-184; bottom-left fuel/pit/aids at x=8, bottom-right
  speed/gear/rpm/tach backed by its own dark backdrop via `gtr2_cluster`).
- **Yellow flag**: the bogus top-left rect (the `16 + 8*8*strlen` char-width math put
  it off-box) is removed; the bottom-left (fuel/pit row) one remains.
- **Assist column pitch** 62 -> 76 px.
- `hud_frame`'s `!g_loaded` branch now respects `visible` and uses `race_follow_ai()`
  for the watched car (AI-spectate HUD).
- Evidence text corrected: STAB is lit (the run's `Shovas.PLR` has `Stability Control="1"`).
(Frame capture `evidence/an2/hudoverlay3/frame.png` exists; positional verification of
the new anchors still needs a visual frame check - the model cannot read images.)

## Update 2026-12-23c — Toggle HUD / HUD enum wired (inferred mapping)

- `Allow HUD in cockpit` is already respected (the fallback draw is gated on the
  `visible` the caller passes; `hud_camera_ok()` reads that setting).
- `Control - Toggle HUD="(0, 3)"` (DIK_2) confirmed from the GTR2 PLR and from the
  original's binding-load decomp (`0005f220.cpp` loads "Toggle HUD" / "Toggle MoTeC").
  Added `CTL_TOGGLE_HUD`/`CTL_TOGGLE_MOTEC` to `controls` (name-bound; internal ids
  outside the RF1 0-132 permutation) so the PLR binding is read. `hud_frame`'s
  `!g_loaded` branch handles `toggle_hud` and gates drawing on `visible && HUD!=0`.
- `HUD` enum implemented per PLR comment: `0=none, 1=Full, 2=Minimal` (enabled);
  `Minimal HUD` gates whether 2 is in the cycle. **Inferred from PLR comments, not
  observed on the original.** Mode 2 currently draws the same overlay as 1 (minimal
  layout undefined). The RF1 loaded-HUD path still uses the bitmask semantics.
- Multi-car check (opponents=6, `hudmulticar6_log2` instrumented log): `n=7 me=4`
  and NEXT/PREV rows for rows 3/5 logged — standings/gap code path sees 7 cars and
  both neighbors. Sampled pre-green frames showed dashes as expected (`green==0`
  gates gaps). Frame `evidence/an2/hudmulticar6/frame.png` exists but gap text was
  not visually confirmed in this session (no image input / tesseract OCR failed).

## Update 2026-12-23d (planner visual review `evidence/an2/planner_review_20261223b.md` §2) — `Toggle HUD` cycle VERIFIED; `hudoverlay3`/`hudmulticar6` had no HUD due to `Allow HUD in cockpit=0`

- **Original `Toggle HUD` cycle VISUALLY VERIFIED (`run245_hudtoggle_1..4.png`):**
  Press 1 → **`HUD = 2` (Minimal HUD: compact dark box at bottom-right per `Minimal HUD
  Position="2"`, showing only the orange gear digit — missed by the worker's top-300px diff!)**;
  Press 2 → **`HUD = 0` (Off: completely clean)**;
  Press 3 → **`HUD = 1` (Full composite HUD: yellow flag below top-left POS box, 8 assist icons
  with RED LED dots above active assists; Assist #5 confirmed as Shield = `Invulnerability`, MoTeC
  curved orange tach arc bottom-right)**;
  Press 4 → **`HUD = 2` (Minimal HUD again)**.
  Confirms `8ab3978`'s `0 → 1 → 2 → 0` cycle! (tested: direct PNG inspection)
- **Slice 1B visual gap (`hudoverlay3/frame.png` & `hudmulticar6/frame.png`):** BOTH frames show
  **ZERO HUD** because `Shovas.PLR` has `Allow HUD in cockpit="0"` and both captures stayed in
  cockpit view. Next: implement the real compact Mode-2 box (`Minimal HUD Position="0|1|2"`),
  capture 1 visible multi-car green-race PNG (`Allow HUD in cockpit=1` or nose/chase view) for
  Modes 1/2/0, then proceed to Slice 2 (`STEX.GTR`/`UIAssets.GTR` clean-room runtime load).
- **Clean-room reminder:** justify `Control - Toggle HUD`/`Toggle MoTeC` strictly from observable
  `Shovas.PLR` files and `run245` runtime captures (never rely on or cite `gtr2.1` decomp).
- **AO5 visual contrast:** comparing `run245_hudtoggle_3.png` (sunlit blue sky, grey textured
  asphalt) against `hudmulticar6/frame.png` (pitch-black sky, pitch-black asphalt, untextured
  flat-grey/skeletal AI cars) elevates AO5 to the immediate next pivot after Row 5/HUD 1B/wet.

## Update 2026-12-23e — Mode-2 Minimal box + deterministic mode checker (Slice 1B complete)

- `game/hud.c` now has `gtr2_hud_draw_minimal()` (160x56 dark box at `Minimal HUD Position`
  0 left / 1 center / 2 right; orange gear + speed, white RPM, RPM bar/shift red); `hud_frame`
  dispatches `hud==2` there and `hud==1` to the Full composite overlay. Built OK. (tested)
- `tools/hud_mode_diff_check.py` (ffmpeg/ffprobe decode, no PIL): compares Full/Minimal/Off
  screenshots; asserts Full corners >1.0 centre <0.2, Minimal configured box >1.0 other corners
  + centre <0.2. (tested)
- Capture recipe: `Allow HUD in cockpit="1"`, `opponents=6`, `race`, `drive`, `steps=1`,
  `shots=21.0,21.6,22.2`, `cmd=Accelerate@8+12,Pause@20+0.2,Toggle_HUD@21.2+0.2,Toggle_HUD@21.8+0.2`
  (use `Toggle_HUD`; bare `Toggle HUD` is parsed as unknown `Toggle`). Pausing freezes the
  scene; wait ~1 s after pause before the first shot for renderer settling (0.5 s gave ~0.36
  centre noise, 1 s gave 0.02-0.06). (tested)
- Verified PASS for pos=2 (box 1108..1268 x 956..1012, diff 17.53, other corners 0.001-0.002),
  pos=0 (box 12..172, diff 21.13) and pos=1 (box 560..720, diff 15.54). Green race 6 AI confirmed
  in log. Evidence: `evidence/an2/hud_mode2_checker_20261223.md`; scratch images under
  `/tmp/open-gtr2/evidence/an2/hud_modecap3` and `hud_modecap_pos{0,1}`.
- Still open: native asset Slice 2 (`STEX.GTR`/`UIAssets.GTR`) and exact Mode-2 visual match
  (original run245 minimal box shows mainly the large orange gear digit). (observed)

## Update 2026-12-23f — Slice 2 clean-room HUD asset loader (STEX.GTR / UIAssets.GTR)

- `game/hud.c`: `gtr2_assets_load(root)` called from `hud_load`; opens `GameData/Teams/STEX.GTR`
  and `UIData/UIAssets.GTR` via `mas_index_open/extract`, decodes DDS with `image_dds_decode`
  and TGA/BMP with `image_decode`, uploads RGBA; LED BMP alpha from max(r,g,b). 16 textures:
  MOTECHUD (1024x1024 DXT5), MOTEC_SURROUND (512x256 TGA), PITMENU (1024x1024 DXT5), PITBOARD
  (256x512 DXT5), 9 MOTEC_LED_{RED,BLUE,YELLOW}{,00,01}.BMP (64x64), FNTHMOTL (651x607),
  FNTHMOTS (361x1101), FNTPITMN (261x599). Freed in `hud_unload`. (tested)
- Drawing use with fallback: active assists -> LED red (else green rect); yellow flag -> LED
  yellow (else yellow rect); shift light -> LED red (else red rect). Other assets held for the
  next drawing pass (procedural overlay remains when absent). Log line `hud: GTR2 HUD assets 16
  (STEX 13: ... UIAssets 3: ...)` only when assets load. (tested)
- Verified with `hud_modecap`-style capture + `hud_mode_diff_check.py --pos 2`: normal (assets
  loaded) PASS: Full corners 15.121/9.188/8.030/10.974 centre 0.063, Minimal box 17.284 other
  corners 0.014-0.024; fallback (archives temporarily hidden in scratch copy, restored): PASS:
  Full corners 13.174/7.364/9.607/13.664 centre 0.000, box 17.623, no asset log. Evidence:
  `evidence/an2/hud_slice2_assets_20261223.md`; scratch `/tmp/open-gtr2/evidence/an2/hud_slice2/`
  and `hud_slice2_fallback/`.
- Note: moving assets needed temporary chmod u+w on the scratch copy's Teams/UIData dirs (555
  restored after); make sure trap uses absolute project paths if cwd changes (it left a lock once
  when trap ran after cd to scratch; cleared manually). (tested)
- Still open: Slice 2b draw native MoTeC/pit art + fonts over the procedural layout.

## Update 2026-12-23g — Slice 2b native MOTECHUD + Motec fonts drawing with procedural fallback

- `MOTECHUD.DDS` is a 1024x1024 alpha atlas whose 7 panels map at (x*sw/1024, y*sh/1024) to the
  original run245 screen HUD boxes (measured): TL (8,10)-(189,56)+(8,64)-(189,126), TR
  (770,11)-(1013,56)+(770,64)-(1013,160), BL (10,883)-(252,944)+(10,951)-(252,1012), BR
  (657,789)-(1023,1023). Baked labels POS/BEST LAP/SPLIT GAP/SPEED/MoTeC; dynamic values must be
  drawn over. (tested by overlay/geometry + OCR)
- `game/hud.c`: `FNTHMOTL/FNTHMOTS/FNTPITMN` now built as `HudFont` via `font_build` (60/220/224
  glyphs); `gtr2_text()` draws through them (8*k x 10*k cells) with `glview_text` fallback;
  `gtr2_hud_draw_native()` draws MOTEC_SURROUND under BR + MOTECHUD full-screen + dynamic POS,
  NEXT/PREV, LAP, BEST/CURRENT/SPLIT, fuel/flags, 8 assist LEDs, speed/gear/RPM/shift LED; pit
  branch draws PITMENU (pit_state>=2) / PITBOARD (pit_state==1) + FNTPITMN (not yet exercised).
  `hud_frame` chooses native when `g_gtr2.motec_hud.tex`, else procedural `gtr2_hud_draw`.
  Minimal box uses Motec font_l/font_s with fallback. (tested)
- Capture `hud_slice2b` (assets loaded): log `GTR2 HUD assets 16 (... FNTHMOTL 60 glyphs, FNTHMOTS
  220, FNTPITMN 224)`; checker pos=2 PASS (Full TL/TR/BL/BR 13.503/12.700/9.119/19.962 centre
  0.124; Minimal box 21.035 other corners 0.029-0.053). Use timeout >=220s for the capture after
  font build (120 s killed the fixed-step run at t=19). Fallback `hud_slice2b_fallback` (archives
  hidden in scratch copy, restored): no asset log; PASS (Full 15.886/11.106/9.505/12.416 centre
  0.061; box 17.802). Evidence: `evidence/an2/hud_slice2b_native_draw_20261223.md`.
- Caveat: dynamic text positions over MOTECHUD are approximate from bbox/OCR; needs visual review
  of `hud_slice2b/shot_00.png` (scratch) and pit branches.

## Update 2026-12-23h — native placement/pit branches verified; text scales corrected

- Panel boxes (diff vs Off, thr15) match original run245 to ~1 px (TL/TR/BR identical extents;
  BL extent matches, fragments due sheet alpha). Dynamic text was undersized: font_l cells are
  65x101 so k~2-3 needed. Corrected scales (POS1.6/LAP1.6/BEST-CUR-SPLIT1.5/NEXTPREV1.0/FUEL1.4
  @nx120/GEAR2.6@nx750/SPEED1.6/RPM1.4); bright px rose (LAP 139->543, CUR 104->333, GEAR 4->37).
  Checker slice2c PASS. Gear digit still smaller than original's; OCR poor both sides. (tested)
- Pit branches: PITMENU (state>=2) verified in hud_pitcap shot_02 (centre mean 0.778 vs 0.197);
  PITBOARD (state==1) verified in hud_pitboard (10,585 static orange px in board rect vs 0
  without request; Request_Pit accepted t16.02). Placement of both is approximate (full-screen
  stretch / guessed rect), not yet compared against original pit visuals. (tested)
- AO5 sky discriminator: SkyAfter=0 reduces near-black sky (dark frac 23%->3%) but sky stays
  ~3.7x darker than original (topstrip mean 0.101 vs 0.379) — contributor, not main cause.
  Log hints: LOGOMAP.MAS absent, 0 dome batches of SKY. No default change. Details:
  `evidence/an2/hud_verify_ao5_20261223.md`.
