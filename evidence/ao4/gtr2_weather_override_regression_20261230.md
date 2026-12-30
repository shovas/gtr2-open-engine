# GTR2 Grand Prix weather override regression — 2026-12-30

**Result: the two-case test-only selector/readback matrix passed.** With the same FRACE1 / QUICK0 profile, Donington track, Viper, `journey` + `carlog`, fixed seed 7, and `Variable_Weather=0`, separate private Wine runs accepted `weather=4` and `weather=6`. This establishes that both test override values reach the expected Grand Prix session selector and live stage-2 weather readback on this port build. It does **not** establish parity with the original game's weather generator, physical weather fidelity, or general championship/multiplayer behavior.

Source: `game/main_autotest_read.c:1044–55` parses `weather=` to `g_test_weather`; `game/race_weather.c::weather_option` checks that override before the GTR2 Grand Prix FRACE mapping (`77–91`). Test `opt=` is nonpersistent (`main_autotest_read.c:1161–75`). The `journey carlog` route reaches `SUMMARY_GRANDPRIX` and stage-2 weather logging (see `main_autotest_read.c:749–62` and `gtr2_weather_mode_binding_20261229.md`).

Both cases pin the same FRACE1/QUICK0 profile, track `3Donington`, Viper `03004_GT_VIPER.car`, `journey`, `carlog`, `wseed=7`, and `opt=Variable_Weather=0`; only `weather=4` versus `weather=6` differs. Variable Weather is off, avoiding the input-4 to mode-6 transformation. Profile SHA-256: `8c9e7e0bdaf3f48fe2e6cf1f0e2487dd20ebffa7a2f9c0f34ac164372e1cd68e`. `dist/rfpc/rfpc.exe` SHA-256: `ff59559e8101152edee415e73d10b98f0c399f1116fbad6c8f7f977c44ccf5a8`.

## Case 4

Input SHA-256: `1f4eca918fb699ea1f0101108ecb0f1e4c81dfb2ddbf6a3ac7fc5cc43420ac19`. The log reached `SUMMARY_GRANDPRIX`, session 1 seed 7 / `Weather mode 5`, Practice1 start, and player `carlog`. The stage-2 live weather line reports mode 5, conditions `0.354`, rain `0.00`, wetness `0/0`, monitor `18/23 °C`, and the WFX path under the private `run/<case4>/UserData/Log/weather.txt`. The 55,699-byte Practice1 file block records Conditions `35.45`, wetness `0/0`, AmbientTemp `18.26 °C`, and TrackTemp `22.52 °C`; these agree with conditions `0.354` and the monitor's rounded 18/23 °C.

The first controller revision checked the wrong location (`root/UserData/Log/weather.txt`) and stopped after the expected live markers. Offline inspection found the file in the private `--run` tree; it was copied into the external evidence bundle. No rerun occurred. The preserved raw result reflects the controller's original path-error verdict, while the corrected file and logged contents establish the readback above. Case4's original cleanup xwininfo comparison was inconclusive because the post tree was not saved; do not treat that case's window-cleanup check as passed.

## Case 6

Input SHA-256: `e9689a7064939dfb77b5ca846181d9c236ffe5137bdb317e6a2f072d7711cb03`. The case6-only corrected controller reached `SUMMARY_GRANDPRIX`, logged session 1 `Weather mode 6`, Practice1, and player `carlog`; the stage-2 line reports `weather: mode 6 conditions 0.883 ... rain 0.61 w 0.61/0.61 ...`. The test's expected absence of a generated `weather.txt` held (`weather_sha256: null`). This is selector/readback evidence only; no claim is made that the conditions or precipitation match the original game.

Case6 used one guarded run (case timeout cap 110s; pair total budget 150s) after a fresh `check_limits --mode quick` pass, 256-MiB free-space guard, lock check, and renderer/pin checks. The wrapper exited 0; the result records controlled `SIGTERM` after acceptance (`process_rc=-15`), no remaining owned process group, no exact GTR2 window title, and no game PID. Owned Xvfb PID exited and its socket/lock cleared (`xvfb_cleanup.json`). The runtime lock is released. Case4's earlier controller-stop discrepancy remains documented above.

## Limits, raw evidence, and reproduction context

The port-only runs used read-only original static assets, private copied UserData/ReplayData and private per-case run roots. The exact Donington GDB/AIW/GRD/TRK and Viper CAR hashes matched the writable test-copy equivalents. The ordinary UserData copy was about 7 MiB and excluded the 4.4-GiB `Log_Dedicated`; no full game tree was duplicated. Actual runtime renderer was NVIDIA GeForce GTX 1060, driver 580.196.11, with Vulkan 1.4.312 in the game log; Xvfb probing reported Vulkan loader/device information separately.

Raw inputs, controllers, per-case argv/results/stdout/logs, copied case4 weather file, post profiles, renderer/limit/cleanup data, and SHA-256 manifest are in the private external bundle `../open-gtr2-evidence/ao4_gtr2_weather_override_20261230/`. The case6 generated-weather absence is represented in its raw result; its private run directory was removed after the accepted markers and clean owned-process teardown. Do not rerun either case solely to recreate transient files.

The test override does not prove original GTR2 behavior, selector parity beyond these logged stages, rain/track-physics parity, graphical fidelity, or regressions outside this exact Grand Prix route. Follow-up should use a separate plan and evidence rather than broaden this result.

External `SHA256SUMS` verification passed for every retained bundle file. Manifest SHA-256: `cb54d38b837e161e4871ccbf4f352074fd0932629b4f7a7d7da72011311fc087`.
