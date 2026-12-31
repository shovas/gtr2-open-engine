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

## Counter and private-stage preflight

The source-derived normal no-race counter model emits action at frame 180, state at 225 and `quitafter=4` exit at 241; delayed-start negative controls demonstrate that different counter alignment can miss the state or permit the later step. The sealed private `../open-gtr2-evidence/an2-replay-nav-preflight.eueXWk34/` manifest SHA-256 is `745129619fdf4a089223619da4489b67051113f8bf111c22df25e1a4db91ba28` (5/5 verified). This model is not runtime evidence.

A separate prepared RunDir `../open-gtr2-evidence/an2-replay-nav-stage.wagluPrH/` has `rptest noime quitafter=4`, two empty candidate replay directories and a pinned stock menu and Config; manifest SHA-256 `5d293b8b79f9998d0215b9c55baa4e7ffca1011785f9c61fdb2de6d18987e28d` verified 7/7. No game or build ran. Source review predicts no active rFm if the merged scan is empty, but archive-aware scanning and the actual staged startup selection remain unverified. The configuration's first NUL precedes its literal ReplayDir, so absent an rFm override the default private `REPLAYFRIDGE/REPLAYS` is predicted. A read-only actual scanner/path harness against pinned inputs is the next discriminator; no launch until effective selection and path are established.

## Archive-aware harness stop

A private native harness compiled the actual `rfm.c` and `replay.c`, but its POSIX directory stubs bypassed the merged archive view used by `game/modfs_open.c:301–325`. It was not executed against the test root and cannot establish active rFm or the effective replay path. The unexecuted prototype is sealed in `../open-gtr2-evidence/an2-replay-dir-harness.1IUwSYnn/`, manifest SHA-256 `ef6c53b9bf0bbd152a215ced7aa2b2cbd45e786449711f06a2bc6b684afb0527`; it is not mounted-view evidence. Reconsider with actual modfs mounting/directory and platform/archive/thread implementations, or a separately bounded safe observation of selected rFm and resolved path. Until then the runtime probe remains a preflight no-go. No game, dist build or install write occurred.

## Archive-aware offline scanner

A native harness in `../open-gtr2-evidence/an2-modfs-native.3dNsTeLi/` links production modfs mounting, merged directory scanning, rFm scanner and replay path resolution. Against the writable test root and private stage it mounted one mod ZIP, found zero rFm entries, read no ReplayDir from Config and returned the staged `REPLAYFRIDGE/REPLAYS/`. A synthetic archive containing an rFm produced one scan result, checking the merged archive path. Independent rerun reproduced the zero result; `SHA256SUMS` SHA-256 `e50a11a31a959a40e6d5ac77e7eef9a62e898c219ed8e35a981f0bb78e3cc9a1` verified 14/14. POSIX adapters, zero timestamps, fixed mount mode and denied writes differ from Wine; the harness does not execute `apps_init`, and null current rFm follows the source empty-list rule rather than an observed game state. Compressed rFm cache extraction is untested. Revalidate pinned source, menu, config, mod, root and stage before any run; verify startup selected directory in a safe pre-action guard. No game/Wine or dist build was performed for this harness.

## Build and isolated PREPARE snapshot

The patched Windows-target incremental `./scripts/build_pc_linux.sh --mode release --jobs 4` completed successfully and produced `dist/rfpc/rfpc.exe` SHA-256 `e06d8b0d93b28bfb64375d5a3fa50b9ef341b4f55e58a760e0544e050e877537`. A private PREPARE-only bundle `../open-gtr2-evidence/an2-replay-nav-prepare.oDIkiEpa/` pins that executable, source, menu, Config and mod, and preserves the isolated run template; `SHA256SUMS` SHA-256 `dffc0755a807368e95bcb213caa1211caab217c91674365246614909efe54a36` verified 23/23. The offline verifier rejected an extra file in a candidate replay directory; its owned scratch stage was subsequently removed, and a stale-stage check failed as intended.

This snapshot is **not launch-ready**: the live selected rFm/path, private Wine prefix/display ownership and cleanup after leader exit remain unverified; GPU inventory alone does not identify the active renderer. A future attempt needs a fresh secure stage, revalidated pins and an independently reviewed runner with safe pre-action path observation and complete cleanup. No game was launched.
