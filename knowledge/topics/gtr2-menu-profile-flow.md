# GTR2 menu, first start and profile flow (H2/H3/H5)

## Menu definition
- `UIData/gtr2ui.mnu`: **51 layers**, 204 attributes, 31 fonts. The port's fixed 16-layer cap used to
  silently drop 35 layers (with them, pages such as `CONTROL_KEYS_SIMMAIN`); raised to 64 in `cc8cf02`.
- Menu pages are held open for screenshots/inspection by the autotest word `page=NAME1,NAME2,...`
  (spaces as `+`; opened 40 frames in turn; `g_auto.page` buffer is **512 chars** — keep page lists
  well under it or raise the buffer deliberately).
- `menushots=f1,f2,...` writes the screen as TGAs alongside `page=`; the UI smoke instead captures the
  X root window with ImageMagick `import` after the menu settles.

## First start / profile flow (GTR2 vs rFactor)
- With **no profile**, GTR2 opens its forced name popup `POPUP_ADDPROFILE_FORCED`; the port falls back
  to `PROFILE_SELECT_SIMMAIN` when the menu has no such page, then to rFactor's `FIRST_PROFILE_PAGE`
  (`apps_first_start_page()`, commit `a9967c8`).
- The forced popup's **Accept** creates the profile and follows its `Do_Page` to
  `CONTROL_KEYS_SIMMAIN` (reachable only once all 51 layers load).
- `PROFILE_SELECT_SIMMAIN`'s player list `APP_UNIQUE_PLAYERLIST` (a picker that loads the picked
  profile at once) and its **LOAD** button are handled (`8fa2af6`); **DELETE** acts on the current
  profile (the list makes the picked one current).
- Credits: GTR2's `<LOGO>` (picture line) and `<HEADER>` (title line) map to rFactor's
  `<GRAPHIK>`/`<TITEL>` (`3a0ed1c`).
- Fresh run dirs are not a popup risk in smokes: both local installs ship a `Shovas` profile directory
  (`UserData/Shovas/*.PLR`, uppercase extension), which the first-start copy brings into `run/UserData`.

## Scripted navigation (the click-through machinery)
- `game/main.c` `NavStep` scripts run from autotest words: `NT_LOG/NT_KEY/NT_CODE/NT_OPEN/NT_PRESS/
  NT_TAP/NT_ADJUST/NT_FN/NT_NAME`; `k_scripts[]` indexes them (`navtest`, `ctltest`, `gartest`,
  `rptest`, `proftest=NAME`, `careertest`, `basictest`, ...).
- `proftest=NAME` (`k_proftest`) proves the GTR2 flow end to end: `PROFILE ADD` → press
  `APP_UNIQUE_BUTTON_ADDPROFILE` **and** GTR2's `APP_BUTTON_ADDPROFILE` → `MAIN MENU` → adjust
  `APP_DROPDOWNSPINBOX_PLAYERPROFILE` → `DELETE PROFILE` → press `APP_BUTTON_DELETEPROFILE`
  (writes and deletes `UserData/NAME` only).
- H4 (player-style menu click-through from MAIN MENU to a race, with per-step screenshots) uses this
  machinery and is still to be written for GTR2's race-entry pages.

## Regression smoke
- `scripts/smoke_gtr2_ui_wine.sh --mode quick|normal|full`: runs on a **private copy** of the dist,
  holds pages with `page=`, fails on `archives<5`, `files<350`, `layers<10`, `fonts<10`, a required
  page that did not open, a `nav: no page` line, or a blank screenshot (colour/mean/std thresholds).
  Quick: `archives=5 files=394 layers=51 fonts=31 colors≈47k`; normal adds the options/controls/
  profile/credits pages (`colors≈27k`). `--mode full` currently equals `normal` (to be extended with H4).

## Source / evidence
- Code: `game/main.c` (page hold, navtest scripts, first-start words), `game/apps.c` (first-start page,
  player list/LOAD/DELETE), `game/menu.c`/`menu.h` (layer cap), `game/credits.c`.
- Commits: `143c1d0`, `cc8cf02`, `a9967c8`, `8fa2af6`, `3a0ed1c`.
- Evidence: `$HOME/tmp/opencode/evidence/h3_proftest2.stdout`, `h5_ui_smoke_quick3.txt`,
  `h5_ui_smoke_normal2.txt`, `gtr2_ui_menu_{quick,normal}.png`, `j4_ui_smoke_after_edits.txt`.
