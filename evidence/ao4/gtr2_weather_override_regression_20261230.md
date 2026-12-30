# GTR2 Grand Prix weather override regression — 2026-12-30

**Partial:** case `weather=4` is verified for selector and file-backed Practice1 readback; case `weather=6` was not run. Do not claim a completed matrix or rain-physics parity.

Source: `game/main_autotest_read.c:1044–55` parses `weather=` to `g_test_weather`; `game/race_weather.c::weather_option` checks that override before the GTR2 Grand Prix FRACE mapping (`77–91`). Test `opt=` is nonpersistent (`main_autotest_read.c:1161–75`). The `journey carlog` route reaches `SUMMARY_GRANDPRIX` and stage-2 weather log (see `main_autotest_read.c:749–62` and prior `gtr2_weather_mode_binding_20261229.md`).

Both planned cases pin the same FRACE1/QUICK0 profile, track `3Donington`, Viper `03004_GT_VIPER.car`, `journey`, `carlog`, `wseed=7`, `opt=Variable_Weather=0`; only `weather=4` versus `weather=6` differs. Variable Weather is off so input 4 is not converted to mode 6. Profile SHA-256 `8c9e7e0bdaf3f48fe2e6cf1f0e2487dd20ebffa7a2f9c0f34ac164372e1cd68e`; `dist/rfpc/rfpc.exe` SHA-256 `ff59559e8101152edee415e73d10b98f0c399f1116fbad6c8f7f977c44ccf5a8`. Case4 autotest SHA-256 `1f4eca918fb699ea1f0101108ecb0f1e4c81dfb2ddbf6a3ac7fc5cc43420ac19`; case6 fixture preserved but unrun.

Fresh preflight: `check_limits --mode quick` passed with 8.5 GiB shared `/tmp` free and scratch state 30.2 GiB; 256-MiB free guard passed; no lock existed before launch. NVIDIA GTX 1060 / driver 580.196.11; Xvfb Vulkan probe 1.4.341. One serial case ran under named lock, ≤110s; no build or code change.

## Case 4 evidence and stop boundary

Case4 reached `SUMMARY_GRANDPRIX`, logged session 1 seed 7 / `Weather mode 5`, Practice1 start, and player `carlog`. Its stage-2 weather line says mode 5, conditions 0.354, rain 0.00, wetness 0/0, monitor 18/23 °C, and `wfx` `mode 4 <run>/UserData/Log/weather.txt`. The 55,699-byte Practice1 file block has Conditions 35.45, wetness 0/0, AmbientTemp 18.26 °C and TrackTemp 22.52 °C. These agree with conditions 0.354 and monitor rounding to 18/23 °C: case4 file-backed readback is supported.

The controller first checked the wrong location (`root/UserData/Log/weather.txt`) and stopped after the good markers. Offline inspection found the file under the private `--run` tree; I copied it to the external bundle. No rerun. Case6 was not launched. A case6-only controller with the corrected path is preserved for coordinator review/authorization. Raw case4 result retains the controller's original path-error verdict.

The process group ended and lock released; no Wine/game/Xvfb process remained. The controller's xwininfo tree comparison was false but its post tree was not saved, so window cleanup is unknown, not passed. Private root and run dirs remain for inspection. Static assets came from the read-only original install; `UserData` and `ReplayData` were private. Donington GDB/AIW/GRD/TRK and Viper CAR hashes matched the test-copy equivalents; copied UserData excluded the 4.4-GiB `Log_Dedicated` tree (ordinary tree ~7 MiB), with no full-game copy.

Raw data/manifest: `../open-gtr2-evidence/ao4_gtr2_weather_override_20261230/` (pinned profile/fixtures, executed controller, corrected case6-only controller, argv/result/stdout/log/post-profile/weather, GPU/Vulkan/limits). Case6, championship/multiplayer runtime behavior, original weather generator, and physical weather parity remain open.

External `SHA256SUMS` verification passed; manifest SHA-256 `ee8587677cb768cba86a04545c326aa86d9fd3dc8540ee92093dd52d8c4f7f8d`.
