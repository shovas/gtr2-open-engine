# Card95: GTR2 replay action destination

**Result: targeted branch implementation and offline checks; runtime unverified.** The stock GTR2 menu's main Replay button directly declares `Do_Page="REPLAY_STUDIO_SIMMAIN"` and defines that page in the `REPLAY_STUDIO` layer (`../isimotor/GTR2Steam/UIData/gtr2ui.mnu`, lines 6247 and 49108). This does not establish that the visible button was broken. Separately, the retained port `studiotest` logged `nav: no page "REPLAY MINIMIZED"` while attempting original replay import; the file was independently rejected by the reader before playback ([prior evidence](original_vcr_interchange_20261229.md)).

The no-session `Check, then goto replay` code in `game/main_menu.c` previously always opened RF1's `REPLAY MINIMIZED`. It is reachable from the test replay transition (`game/main.c:2069–2072`). It now opens `REPLAY_STUDIO_SIMMAIN` when `settings_gtr2_mode()` is true and retains `REPLAY MINIMIZED` otherwise. Startup sets that mode from install detection (`game/main.c:2543`, with detection at `game/main.c:306–322`). This chooses based on the detected install, not inspection of an arbitrary custom menu: a mismatched or incomplete custom menu remains subject to `nav_open`'s normal missing-page handling. The active replay session still opens `REPLAY STUDIO PAGE`; another active session still records the delayed action and opens the confirmation page.

## Verification

`tests/test_replay_nav.c` links the actual `run_code` from `game/main_menu.c` against narrow runtime/navigation doubles. `tests/replay_nav_unused_stubs.c` aborts if an unrelated action is reached. From the repository root, a temporary build of

```sh
cc -std=c11 -Wall -Wextra -ffunction-sections -fdata-sections -Igame game/main_menu.c tests/test_replay_nav.c tests/replay_nav_unused_stubs.c -Wl,--gc-sections -o "$test_binary"
"$test_binary"
```

passed the GTR2 and RF1 no-session targets and both active-session branches under each install mode. The path in `test_binary` must name a securely created temporary location. The check compiles and executes the real action but substitutes menu/runtime dependencies; it does not parse a live menu or establish on-screen navigation. No game was launched in this task. GTR2 original replay-format interchange and actual playback remain unsupported by this result.

## Runtime preflight (read-only)

`studiotest` proceeds to replay selection and PLAY, so it is not a menu-only check. `rptest noime` invokes the same action and emits `navtest 2` page/mode after it (`game/main_menu_tests.c:379–389,1180–1210`), but subsequent steps include rename/delete/play and menu keys. An empty private ReplayDir makes replay file operations no-ops when no entry is picked (`game/apps_replay.c:52–65,325–345,361–375`), but does not by itself prove all later key actions harmless. With initial counters zero and normal no-race menu flow, source order predicts `quitafter=4` exits after nav frame 225's marker but before the next action at frame 270; this needs an offline counter trace and remains runtime-unverified. ReplayDir resolves under the own root except for install-marker behavior, and active rFm values can override Config.ini; pin and validate effective source, no marker, no symlinks and resolved private path before any run (`game/replay.c:547–582`, `game/rfm.c:472–481`, `platforms/pc/src/platform/plat_pc_fs.c:206–210`). No build, stage or game launch occurred in this preflight.
