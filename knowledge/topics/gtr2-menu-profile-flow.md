# GTR2 menu, first start and profile flow (H2/H3/H5)

## Menu definition
- `UIData/gtr2ui.mnu`: **51 layers**, 204 attributes, 31 fonts. The port's fixed 16-layer cap used to
  silently drop 35 layers (with them, pages such as `CONTROL_KEYS_SIMMAIN`); raised to 64 in `2c0d894`.
- Menu pages are held open for screenshots/inspection by the autotest word `page=NAME1,NAME2,...`
  (spaces as `+`; opened 40 frames in turn; `g_auto.page` buffer is **512 chars** — keep page lists
  well under it or raise the buffer deliberately).
- `menushots=f1,f2,...` writes the screen as TGAs alongside `page=`; the UI smoke instead captures the
  X root window with ImageMagick `import` after the menu settles.

## First start / profile flow (GTR2 vs rFactor)
- With **no profile**, GTR2 opens its forced name popup `POPUP_ADDPROFILE_FORCED`; the port falls back
  to `PROFILE_SELECT_SIMMAIN` when the menu has no such page, then to rFactor's `FIRST_PROFILE_PAGE`
  (`apps_first_start_page()`, commit `92ca8c7`).
- The forced popup's **Accept** creates the profile and follows its `Do_Page` to
  `CONTROL_KEYS_SIMMAIN` (reachable only once all 51 layers load).
- `PROFILE_SELECT_SIMMAIN`'s player list `APP_UNIQUE_PLAYERLIST` (a picker that loads the picked
  profile at once) and its **LOAD** button are handled (`90ae687`); **DELETE** acts on the current
  profile (the list makes the picked one current).
- Credits: GTR2's `<LOGO>` (picture line) and `<HEADER>` (title line) map to rFactor's
  `<GRAPHIK>`/`<TITEL>` (`e4330f9`).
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
  machinery; **written and exercised since** - `smoke_gtr2_ui_wine.sh --mode full` runs the click-through (H4) as a second game run with per-step screenshots.

## The race-entry click-through (H4, `gtr2nav`)
- Autotest word **`gtr2nav`** (`k_gtr2nav` in `game/main.c`, script index 14): seeds a profile on a fresh run
  (the forced popup's Accept — H3's click, via `textinput_set` + `apps_button("APP_BUTTON_ADDPROFILE")`),
  picks `track=`/`veh=` (`apps_pick_track`/`apps_test_vehicle` — the menus are held while `g_navtest` runs, so
  nothing auto-loads), then presses real buttons one step per 90 frames: `APP_BUTTON_GAMEMODESELECT_GRANDPRIX`
  (Race Weekend) → `APP_BUTTON_CIRCUITSELECT` (LOAD CIRCUIT) → `APP_BUTTON_NEXTSESSION` until `session: Race begins`.
- **Port fix 1 — the mode buttons:** `apps_click` had no handler for `APP_BUTTON_GAMEMODESELECT_*`, so only the
  generic `Do_Page` ran and the mode stayed whatever the profile last used (5 = multiplayer) → LOAD CIRCUIT took
  the MP branch (`MPRULESSETTINGS`). `apps_owns` + `apps_click` now set nav+apps mode and persist the profile's
  Settings Type (`nav_set_game_mode` + `apps_set_game_mode`), return 1 so the Do_Page still runs. Commit `4425c99`.
- **Port fix 2 — `MONITORPAGE`:** GTR2's `.mnu` Do_Pages to `MONITORPAGE` everywhere but never defines it, and
  **nothing** Do_Pages to `MONITOR_SINGLE` (0 references) — the game's code resolves it. `nav_open` now maps
  `MONITORPAGE` → `MONITOR_SINGLE` (single-player), `MONITOR_MPHOST`/`MONITOR_MPCLIENT` (multiplayer by role)
  when the menu lacks it (RF1's UI.OSC defines it, so RF1 is untouched). Log line: `nav: MONITORPAGE is not in
  this menu: opened MONITOR_SINGLE (the mode's monitor page)`. Commit `4425c99`.
- GTR2's monitor has **Next Session but no Finish Session** button; extra Next Session presses after the race
  only log `No more sessions` (or find the button hidden — `navtest: ... hidden or absent` after the race is
  expected and not a failure).
- **First-start copy:** `plat_pc_fs.c copy_tree` skips `Log_Dedicated` (the install's dedicated-server minidumps:
  4.4 GB here) — copying it made first start race smoke timeouts before `log.txt` existed. Commit `e610fc8`.
- The smoke's `--mode full` runs the click-through as a second game run and screenshots **per navtest step**
  (keyed to each `navtest N (...)` state line, not a timer); it fails on `session: Race begins` missing or any
  `nav: no page`. The monitor page runs ~12 fps under Wine with screenshots, so the script stays short (22 steps).

## Regression smoke
- `scripts/smoke_gtr2_ui_wine.sh --mode quick|normal|full`: runs on a **private copy** of the dist,
  holds pages with `page=`, fails on `archives<5`, `files<350`, `layers<10`, `fonts<10`, a required
  page that did not open, a `nav: no page` line, or a blank screenshot (colour/mean/std thresholds).
  Quick: `archives=5 files=394 layers=51 fonts=31 colors≈47k`; normal adds the options/controls/
  profile/credits pages (`colors≈27k`). `--mode full` runs the H4 click-through as a second game run - no longer equal to `normal`.

## Source / evidence
- Code: `game/main.c` (page hold, navtest scripts, first-start words), `game/apps.c` (first-start page,
  player list/LOAD/DELETE), `game/menu.c`/`menu.h` (layer cap), `game/credits.c`.
- Commits: `1c5b630`, `2c0d894`, `92ca8c7`, `90ae687`, `e4330f9`.
- Evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/h3_proftest2.stdout`, `h5_ui_smoke_quick3.txt`,
  `h5_ui_smoke_normal2.txt`, `gtr2_ui_menu_{quick,normal}.png`, `j4_ui_smoke_after_edits.txt`.

## Race Weekend summary session controls (2026-12-27)

The stock `SUMMARY_GRANDPRIX` definition contains one Practice checkbox gizmo
(`APP_CHECKBOX_RUNPRACTICE1`), two Qualifying checkbox gizmos
(`APP_CHECKBOX_RUNQUALIFY`, `APP_CHECKBOX_RUNQUALIFY2`), and one Warmup checkbox
(`APP_CHECKBOX_RUNWARMUP`). Practice 2 is rendered as `APP_TEXT PRACTICE2`, but
clicking its visible row at y=492 did advance the live schedule, so the MNU
widget inventory alone is not a complete interaction map.

Controlled probes under Wine showed clicking y=443 then Continue reached
Practice 2; clicking y=492 then Continue reached Qualifying 1. A later three-row
probe reached Qualifying 2 with Race next, but the repeated sequence varied to
Warmup; run 414 reached Qualifying 1 with Race next. Those are next-session
labels, not Race monitors. A fresh launch in run 415 without toggles returned to
Qualifying 1 / Continue to Qualifying 2, so run 414's next-session label did not
persist as the fresh monitor state. Clicking all five visible rows once in run
416 still reached Practice 1. Window geometry is 1280×1024 at (0,0); a
guessed y offset was rejected.
Indicator samples vary between lime/yellow and dark green, and no general
checked-state color rule is established. The brake harness now requires a
positive Race heading and rejects Practice before telemetry. Details and
preserved captures: `evidence/am_brake/b2_weather_method_20261224.md` and
`../open-gtr2-evidence/b2_session_checkbox_20261227/probes/`.

**Superseding readback (2026-12-27):** the controlled unhovered run408 pair
does establish the center-pixel state: bright lime (`srgb(222,254,15)` or
nearby) is checked; dark green (`srgb(0,77,0)` or nearby) is unchecked. The
previous `am_diff.sh` predicate had these states reversed. After correcting it
to select bright centers and fail if any remain, original runs419–424, 429 and
431–435 opened positively OCR-verified RACE monitors before telemetry. The
additional runs also validate the Race-first gate across the older, mode-4 and
mode-0 weather probes.
See the B2 method entry for exact runs and preserved screenshots.

## Race start-time control as a temperature discriminator (2026-12-28)

Read-only inspection of the writable original-GTR2 test copy's
`UIData/gtr2ui.mnu` found `APP_SPINBOXSTARTHOUR` at the `SINGLERACE LAYER` /
`SUMMARY_GRANDPRIX` boundary. The same widget name also appears in the test-day
and ghost layers. The installed page presents a `RACE START TIME` value with
left/right arrows; a retained Race Weekend summary capture showed `13:00`.
This is a concrete stock-UI route to test the serialized start-time path without
editing a PLR key directly.

The `APP_SPINBOX_RACECOND_WEATHER` occurrence in that MNU is inside
`SUMMARY_MPCLIENT`, not the solo `SUMMARY_GRANDPRIX` page. The searched MNU
tokens contain monitor temperature readouts but no explicit ambient/track
temperature input. This is a bounded token/page survey only; it does not trace
the original UI widget handler or rule out controls represented by other names
or data structures.

Weather spec §2.1 states that the original's time-of-day clock is
`(session-start + scale × elapsed-time) mod 86400`, while Imola's GDB has
`RaceStart = 11:30`. Runs 452/453 then observed the stock spinner change
13:00→03:00→15:00, with run 452 session metadata reading
`Race Start Hour="3"` and the writable profile after run 453 reading `15`.
Live telemetry showed 16.0 versus 10.4 °C ambient and Dry/sun monitor state for
both. This is tested evidence that the UI route discriminated effective
temperature in these runs, not a general deterministic-mapping guarantee. Run
452 had a valid fuel interval; run 453 ended at 74.550 s without any
phase-5/full-throttle rows or result bundle, so no fuel-sensitivity claim
follows. The failure's exact runner command/exit status was not retained. See
`evidence/am3/fuel_burn_start_time_ui_20261228.md` and the active AM3 card in
`docs/MISSION.md`.

## External last-saved-race route candidate (2026-12-29)

CCGEP's manual documents `-cclsr` as loading the last saved race weekend for
repeated content/track testing. The same manual lists its Jstn changeable-
weather patch among always-enabled fixes and gives no disable switch. Since
AM3 needs stock GTR2 weather behavior, the shortcut is a plausible navigation
lead but is not an acceptable stock-baseline trace route without evidence that
the patch leaves the relevant weather-file behavior unchanged. The plugin was
not found in the checked original or writable GTR2 trees, and it was not
installed or run. Keep the existing route blocker; do not repeat a runtime
probe based only on this lead. Reconsider only on a plugin-free route or
stock-equivalence evidence plus a confirmed saved-race input. Method, sources,
limits, and exact decision: `evidence/am3/ccgep_saved_race_route_reassessment_20261229.md`.
