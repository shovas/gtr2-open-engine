# GTR2 in-race HUD fallback (`~GTR2 HUD`)

2026-12-22. Read when working `game/hud.c`'s GTR2 overlay, its toggle, or HUD capture
comparisons. Details: `evidence/an2/gtr2_hud_gap_20261222.md`,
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
