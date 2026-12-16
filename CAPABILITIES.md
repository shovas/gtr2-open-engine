# Capabilities

Lower-level, technically possible actions/workflows this repository currently supports. Items marked "planned" are not implemented yet.

## Documentation / onboarding

- Read `docs/OPEN_RFACTOR.md` to locate Open-rFactor subsystems (physics, AI, UI, rendering, netcode, packs) and their source-of-truth files.
- Read `docs/AGENTSHARE.md` / `docs/ISIMOTOR.md` to locate local GTR2/ISI reference material under `/home/agentshare` and `../isimotor`.
- Use `AGENTS.md` as the agent-facing operating guide for repo conventions and verified commands.
- Run `./scripts/bootstrap.sh` to configure local git hooks.
- Run `python3 scripts/check_docs.py --mode quick|normal|full` to validate required files, markdown links, and key consistency (default normal; supports `--jobs/--nice/--ionice`; reports elapsed/max RSS).

## Reference inspection (local)

- Inspect the Open-rFactor source at `../Open-rFactor` (read-only reference) to understand engine behavior and build wiring.
- Inspect `/home/agentshare` resources (read-only) for GTR2 format evidence, tooling, and prior research.

## JCA-encrypted resources (Race 07 / GTR Evo family)
- `read_file()` transparently decrypts JCA containers (magic `0xFFFFB10F`, versions 0-7) using Blowfish + optional zlib + XOR 0xEB.
- Proven on a real Race 07 encrypted TRK (`2007_ANDERSTORP.trk`, version 3): C output byte-identical to reference Python decrypt (SHA-256 `f7f83d83b6664e3be6e0a2a12d4a19c4309f830b5eb2bfc2021ec6794aeef708`).
- Engine integration is generic (any file read through `read_file()`). In-engine proof: Race 07 Anderstorp 2007 (JCA-encrypted `.gdb/.trk/.scn` etc, copied into a writable GTR2 overlay root) loaded and reached `Race begins` + repeated `perf drive` under Wine (`track=2007_Anderstorp`, `veh=03004_GT_VIPER.car`). Normal GTR2/RF1 no-regression smokes pass.
- License/provenance: `game/jca_tables_gpl2.c` and `tools/third_party/jca/*` retain upstream GPLv2 notices (wtcced/Luigi Auriemma attribution).

## GTR2/RF1 runtime (proven on Linux/Wine, cross-built Win64)
- `rfpc.exe` (PE32+ x64) cross-builds via `scripts/build_pc_linux.sh` (zig/ninja/cmake) and runs under Wine.
- GTR2Steam: detects root and loads the original menu from `UIData/gtr2ui.mnu` plus its `GMOTORMAS10` UIData archives (5 files / 394 members; all 51 menu layers, 31 fonts); first start opens GTR2's forced profile popup and the profile list/LOAD/DELETE work. With no menu load it falls back to a stub. Autotest/CLI (`--track/--veh/--race --drive`) can start a chosen race+drive; the UI regression smoke (`scripts/smoke_gtr2_ui_wine.sh`) opens the main/options/controls/credits pages and fails on archive/layer/font/page/screenshot regressions.
- RF1Vanilla: race+drive smokes pass (Toban_Long) **and the full 272-car roster swept there (Z6 + AC3: 271/272 race — the six "series-bound" FAILs were a stocklist defect, fixed 2026-12-15 and re-raced 6/6; `RhezRC_06` reproduces a player-crash content note on Toban; the four one-off player-crashes passed the two-run confirm)**.
- Smoke scripts: `scripts/smoke_gtr2_wine.sh`, `scripts/smoke_rf1_wine.sh` (`--mode quick|normal|full`; `--dist DIR` selects `dist/rfpc` or `dist/rfpc_msvc`; fail on player crash-track, crash-track loop, or NaN pose, not just missing markers). The relocation count is reported **per simulated kilometre** as well as raw, and the loop threshold grows with the distance driven, so the same track passes or fails the same way at `--timeout 150` and `--timeout 300`. With `--jobs N>1` each **slot** runs on **its own X display and its own wine prefix** (claimed and verified, skipping display numbers another user holds; cases on one slot run one at a time), so concurrent cases cannot pause each other by stealing X focus or abort on wine's shared-prefix window ids — validated at the gate protocol (GTR2 3/3 twice in a row, RF1 2/2); the documented gate itself stays `--jobs 1`.
- **Roster coverage (2026-12-14):** every one of the install's **34 tracks** has raced (V4's sweep: 30/34 PASS, the four failures triaged as *inherited gaps* — the shipped `HAT_Dedicated` file has no triangle there either, port 0 / game 0), and **all 145 `.car` files** have raced on the reference track `4Dubai` — **145/145 PASS** after load/kill artifacts were re-run (`--cars all --tracks 4Dubai` runs the sweep, `--skip-done` resumes an interrupted one; verdicts persist in `$LOGDIR/results/`). A 10-car stratified sample (GT/G2/NGT/NG3/SP2 + SafetyCar) also passed **10/10 on `4Zhuhai`**, the shipped-HAT-fallback track — no track-dependent car failures (`evidence/roster/`). The second track was then swept at full scale: **145/145 on `4Zhuhai`** (Z7: 144 PASS + 1 inherited-gap note; `evidence/z7_second_track/`).
- Menu pages open programmatically (`page=`), the profile flow is scripted (`proftest=`), and a **player-style click-through from the menu to a started race** runs under Wine (`gtr2nav`, 24 steps, `race_begins=1 nav_nopage=0`, replayed by the UI smoke with a screenshot per step). What is missing is the same path on a **native Windows 10/11 x64** host, which has not been performed from here.

- **GTR2 mod archives: proven end to end (2026-12-14).** A mod zip in the game root's `Mods/` is mounted at start and a car that exists **only in the archive** raced (`session: Race begins`, PASS) — exact steps and log lines in `knowledge/topics/gtr2-mod-flow.md`. The launcher's Mods *page* is not part of this checkout (R7), so the UI half stays open; the `brings N VEH` counter counts rFactor `.veh` files and reads 0 for GTR2's `.car` layout (cosmetic).
- **Video playback (Bink/FFmpeg): verified in the zig-built package (2026-12-15).** The engine opens GTR2's `.bik` files through the bundled FFmpeg DLLs — under Wine the menu background `main.bik` decoded at 800x140, 25 fps (1,208 frames, looped; `movie:` lines in `evidence/ah4_ffmpeg/introvideos.log`), and the per-track intro `.bik`s are looked up where present (this install ships only `MovieFiles/SimBin.bik`, so `ISILogo.bik`/`PreGame.bik` report "no such file" — absent content, not a decode failure). The **MSVC package plays no video** (`bink_none`, no MSVC-built FFmpeg).
- **Texture-format limits (port):** pictures beyond **4096/side** and DDS beyond **8192/side** are refused (port limits with no spec backing — D3DX had no such limit), and **PPM/PFM/HDR pictures are not decoded** (no installed content reads them — the spec's own §12.4 counts; `image.c` refuses the kinds D3DX did not).
- **Multiplayer: built and fuzzed, not session-verified here.** The inherited netcode ships and `netfuzz` runs in CI (libFuzzer, standalone and ASan **all run locally since Z2** via `scripts/fetch_fuzzclang.sh`, as well as on the hosted runner), but **no two-instance race has ever run in this repository** — no multiplayer support is claimed as verified (`knowledge/topics/multiplayer-state.md`; the two-PC/Internet trials are the external tester's).

## GTR2 ground collision without a TDF
- Tracks that ship no `.tdf`/TerrainDataFile (e.g. GTR2 Donington) get a default road-like terrain so the ground (HAT) builds from the scene's HATTarget meshes instead of degenerating to one triangle. Donington builds 29447 kept / 40458 triangles; the car has ground under its wheels. RF1 (has a TDF) is unaffected. See `knowledge/topics/gtr2-ground-hat.md`.

## Pure-MSVC local build (MSVC 14.52 + VS2010/SDK7.1 headers/libs under Wine)
- `scripts/build_pc_msvc_full.sh --mode normal --jobs N` compiles the same C sources with real MSVC `cl/link` and produces a runnable Win64 `rfpc.exe`.
- `scripts/package_msvc_release.sh` packages it as `dist/open-gtr2-win64-msvc.zip` (+ `.SHA256SUMS.txt`) with runtime DLLs, content packs, licenses/docs, `BUILD_INFO.txt` and `rfpc.ini` (no game assets, no stale probe binaries, no runtime state).
- Validated under Wine: RF1 and GTR2 quick smokes reach `Race begins` + `perf drive` with `crash-track=0` (player) and `nan-pose=0`.
- Limit (K11 mechanism 2): on some GTR2 tracks AI cars are still teleported by missing surface patches — Zhuhai (7 holes), Monza/Spa/Dubai hops, a Donington hole at (721.4, 83.4), and (since the V4 sweep triage, 2026-12-13) NTHockenheim and 4Imol, whose clusters are **inherited gaps** (the shipped `HAT_Dedicated` file has no triangle there either — port 0 / game 0, `evidence/s6_sweep/v4_hole_analysis.txt`); the smokes pass because the count stays under the loop threshold and the player is unaffected, but the race is not yet clean everywhere. The green-start ejection that used to affect every GTR2 race is fixed.
- Limits: probe uses `bink_none` (no MSVC-built FFmpeg); the glslang/SPIRV-Tools DLLs shipped in **both** packages are zig-built and dynamically loaded (the C engine is MSVC-built here, zig-built in the other package); native Windows run not performed. See `knowledge/topics/msvc-probe-build.md`.
- Shader-cache prerequisite: **the MSVC-built `rfpc.exe` cannot compile shaders at runtime** (it loads `glslang 16.7.0` but produces no code), so it needs the shipped `run/cache/spirv` (173 entries, checked by the verifier). Delete it and the window stays blank (`shaders: basic program … does not compile` → `Vulkan could not be initialised`). The zig-built exe can compile at runtime. Both packages ship the cache, so a normal extract runs; a *fresh* run dir (smoke per-case dirs, a stripped copy) must be seeded — the race and UI smokes all do this.
- Smoke prerequisites: `--dist DIR` (flag, not the `DIST_OVERRIDE` env var, which the scripts clear) selects the dist or a package extract; a **cold** extract needs roughly twice the warm `--timeout` because each fresh case dir re-copies `UserData` and warms caches.

## Planned capabilities

- Native Windows 10/11 GUI click-through validation of the menu -> race path (external host required).
- Higher-fidelity GTR2 work beyond what is now verified: pixel-level parity of the decoded material tail against the real game (AE1 landed 2026-12-15 — the gap needs a capture host), the GTR2 level-to-stage binding question, and the `.mnu` stub-menu fallback (Y6). Video playback is no longer planned — it is implemented per package (see Features).
- A Windows-native build path (PowerShell) validated on a real Windows host.
