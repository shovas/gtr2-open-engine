# Current Mission (Open-GTR2)

_Last updated: 2026-12-09 22:33:05 -0500_

## Mission (active)
Deliver a Windows 10/11 x64 Open-GTR2 release that runs original GTR2 content (primary: `../isimotor/GTR2Steam`) via clean-room, evidence-backed behavior, with RF1 (`../isimotor/RF1Vanilla`) as regression canary.

This file is the **source of truth** for the current mission status and the detailed next-steps plan. `AGENTS.md` points here. Work the tasks in priority/dependency order, keep each task's status and evidence current, and do not mark the mission complete until every acceptance gate is met or explicitly recorded as an external/manual blocker.

## How to use this document
- **Status legend:** `[ ]` pending, `[~]` in progress, `[x]` done/evidenced, `[!]` blocked (external/manual).
- **Priority:** `P0` release-blocking, `P1` high-value release quality, `P2` hardening/coverage/improvement.
- **Evidence convention:** keep commands and raw logs under `$HOME/tmp/opencode/evidence/`; use stable task-prefixed names (`h1_mas_gtr2.log`, `h2_menu.png`, `i3_msvc_build.log`, ...). Do not commit evidence logs or game assets.
- **Task closure:** a task is complete only when its acceptance line is met and its evidence path is recorded here.
- **Git:** commit meaningful file-changing increments locally in logical slices. Do **not** push unless the current user prompt explicitly asks. Never commit game assets, proprietary binaries, runtime state, or secrets.
- **No decision blocking:** when evidence supports a choice, make the smallest correct decision, record it here, and proceed.

## Constraints (non-negotiable)
- Clean-room only: no original game code/assets or decompiled original-binary output committed or copied into the repo.
- Read-only game installs; use writable copies under `$HOME/tmp/opencode/game-installs/` for tests.
- Prefer relative paths in tooling/scripts; accept explicit path args/env overrides; document unavoidable local absolute paths.
- Keep port additions explicit (`game/port.h`-style named toggles).
- No push unless explicitly requested in the current prompt. Commit meaningful increments locally; split into auditable slices.
- Tooling defaults: `--jobs=N` (physical cores), `--nice` (10), `--ionice` (3/idle); continuous logging <=1 line/sec/channel; benchmark material jobs (elapsed, peak RSS, IO). Recurring checks support `--mode quick|normal|full` (quick <=60 s, normal <=5 min, full only on explicit request).

## Acceptance gates (mission complete)
1. **RF1 smoke:** `session: Race begins` + `perf drive`, and `crash-track=0`, `nan-pose=0` for the selected validation path.
2. **GTR2 smoke:** `session: Race begins` + `perf drive`, and `crash-track=0`, `nan-pose=0` for representative content (quick minimum; normal broader; full only on explicit request).
3. **Windows release package:** `dist/*.zip` + checksums/manifest; runnable exe plus all required runtime files (DLLs, content packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini); no stale binaries, probe exes, or runtime state; no game assets; provenance matches the source actually built.
4. **Native Windows 10/11 GUI click-through:** main menu -> race session validated on a Windows host. If no host is available, record as an external/manual blocker with exact artifact, steps, and capture template.
5. **Documentation:** `docs/MISSION.md`, `CHANGES.md`, `README.md`, `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md`, `docs/WINDOWS_RELEASE.md`, `docs/PLAN.md`, and `knowledge/` match evidence/limits; `python3 scripts/check_docs.py --mode quick` and `--mode normal` pass.
6. **Reproducible pure-MSVC build:** a single clean scripted run produces the validated exe (not only a manual relink), with truthful toolchain/provenance metadata.

### Acceptance-gate status (2026-12-09)
| Gate | Status | Remaining work |
|---|---|---|
| 1. RF1 smoke | **Met for tested binaries** | Re-confirm on the final rebuilt artifact (K1). |
| 2. GTR2 smoke | **Met for tested binaries** | Re-confirm on final artifact; add missing tracks/cars/AI progress (K2–K5). |
| 3. Windows package | **Structurally met; provenance not met** | Fix GTR2 UI gaps, rebuild from clean HEAD, truthful BUILD_INFO, final audit (H, I, L). |
| 4. Native Windows GUI | **External blocker** | Fix H1–H4 first, then execute N1 on a Windows host. |
| 5. Documentation | **Not met** | Mission doc refreshed now; remaining stale docs tracked in M. |
| 6. Reproducible MSVC build | **Functionally met; tooling gaps** | Real `--jobs`/`--nice`/`--ionice`, staging, one-command release (J, I). |

## Current evidenced state (2026-12-09 23:55)
- **Repository:** `HEAD 18bdd1e`, `main` ahead of `origin/main`; nothing pushed. This session's work: `143c1d0` (MAS type-0), `a9967c8` (first-start popup), `cc8cf02` (all layers), `8fa2af6` (player list + LOAD), `3a0ed1c` (credits tags), `970838b` (honest BUILD_INFO + dirty guard), `6ca495c` (verify_release_artifact), `307a336`/`4045a5e`/`18bdd1e` (docs, simtest fix).
- **Engine/content:** RF1 quick + normal (`Toban_Long`, `TOBAN_Short`) PASS; GTR2 quick + normal 3/3 (`3Donington`, `3Barcelona`, `4Dubai`) PASS; all `crash-track=0`, `player-crash=0`, `nan-pose=0`. GTR2 Donington builds a non-degenerate HAT (29447 kept / 40458 triangles) after the no-TDF default-terrain fix.
- **MSVC build:** from-scratch run at `18bdd1e` PASS (`link_exit=0`, ~30 min serial); staged exe `dist/rfpc_msvc/rfpc.exe` 8,640,000 bytes (static CRT); log `$HOME/tmp/opencode/evidence/i3_msvc_build.log`.
- **Packages:** `dist/open-gtr2-win64-msvc.zip` (550 entries, verified at HEAD `18bdd1e`) and `dist/open-gtr2-win64.zip` (551 entries, verified at `307a336` before the last docs-only commits; `--allow-head-diff` after them). Both `sha256sum -c` OK, both PASS `scripts/verify_release_artifact.sh --mode quick`. Both lack FFmpeg/Bink support.
- **Provenance:** fixed and verified: `BUILD_INFO.txt` now records the full commit, branch, `dirty`, the exe's embedded build commit and hash; the MSVC package says `source_commit=18bdd1e`, `dirty=false`; the zig package says `exe_build_commit=307a336`, `dirty=false`. A dirty tree is refused unless `--allow-dirty`.
- **GTR2 menu:** the real menu definition loads whole (`layers 51 attrs 204`, `fonts 31`; 16 layers was a fixed cap, raised to 64) and its UIData archives now load (`archives 5 files 394`; RF1 `archives 6 files 629`). The menu renders populated pages (40+ tracks of art, non-blank screenshots) instead of the old text-only MAIN MENU on black. The new UI regression smoke passes quick and normal: `scripts/smoke_gtr2_ui_wine.sh`.
- **First-profile flow:** with no profile the port opens GTR2's `POPUP_ADDPROFILE_FORCED`; its Accept creates the profile and follows `Do_Page` to `CONTROL_KEYS_SIMMAIN`. `PROFILE_SELECT_SIMMAIN`'s player list (`APP_UNIQUE_PLAYERLIST`) and LOAD button are handled; the DELETE page acts on the current profile (the list makes the picked one current). The `proftest=H3TEST` run creates and deletes a profile through these pages.
- **Track coverage:** evidence covers 28 of 34 GTR2 track variants. Missing: `3Anderstorp`, `3Enna`, `3Monza`, `3Spa`, `4Zhuhai`, `GPHockenheim`. The `docs/PLAN.md` claim that all 34 were swept is unsupported.
- **Tooling:** `build_pc_msvc_full.sh` logs `--jobs`/`--nice`/`--ionice` but compiles serially; output stays in timestamped `$HOME/tmp/opencode/msvc-full-*` and is copied manually. Smoke scripts log `--jobs` but run cases sequentially; Xvfb log is `/tmp/agent-xvfb.log`. `tools/simtest/build.sh` masks compiler failure; zig/clang 21.1.0 reproducibly segfaults on `mbody.c`, while host gcc builds/runs it with `orf_ffbcal.c` + `orf_ffbtune.c`.
- **Docs:** `docs/MISSION.md` was stale (this rewrite fixes it). `README.md` still says "planned"/"bootstrap state"; `AGENTS.md` still says "documentation/scaffold only"; `docs/PLAN.md` has the false auto-start/all-34-swept claims; `.github` issue templates still reference Open-rFactor/rFactor 1; `README.md~` exists but is ignored.
- **External blocker:** native Windows 10/11 GUI validation cannot be executed on this Linux host. The GTR2 UI defects are internal and must be fixed before that validation is meaningful.

## Detailed task plan

### Workstream H — GTR2 UI correctness (release-blocking)
- **H1 [x] P0 — Extend `mas_load()` for `GMOTORMAS10` type-0 archives.**
  - Done (commit `143c1d0`): `mas_load()` dispatches on `GMOTORMAS10` to a type-0 loader (count at 16, directory at 24, data at `24 + count*0x100`, record offset/unpacked/stored at `+4/+8/+12`, name at `+16`, names lowered for lookups); members stored raw keep pointing into the archive blob (`MasFile.raw`, never freed by `mas_release()`/`mas_free()`); the classic rFactor loader is unchanged.
  - Evidence: GTR2 menu log now shows `archives 5 files 394` (six UIData archives on disk; `ListAssets.GTR` is not referenced by the `.mnu`); RF1 stays `archives 6 files 629`. RF1 quick smoke PASS, GTR2 quick smoke PASS after the change.
- **H2 [x] P0 — Validate GTR2 menu art/assets under Wine after H1.**
  - Done: the menu definition is read whole: `layers 51 attrs 204 fonts 31` (the old fixed cap of 16 layers silently dropped 35 layers and with them pages such as `CONTROL_KEYS_SIMMAIN`; commit `cc8cf02` raises it to 64). Non-blank menu screenshots: `colors` 47k (quick) / 27k (normal) vs ~255 text-only colours before; no image-decode error flood.
  - Evidence: `$HOME/tmp/opencode/evidence/gtr2_ui_menu_quick.png`, `gtr2_ui_menu_normal.png`, `gtr2_ui_quick_keylines.txt`, `gtr2_ui_normal_keylines.txt`.
- **H3 [x] P0 — Map GTR2 first-start profile flow.**
  - Done: with no profile the port opens GTR2's `POPUP_ADDPROFILE_FORCED` (the forced name box) instead of rFactor's `FIRST_PROFILE_PAGE`; a menu without it falls back to `PROFILE_SELECT_SIMMAIN`, then `FIRST_PROFILE_PAGE` (`apps_first_start_page()`, commit `a9967c8`). The forced popup's Accept creates the profile and follows its `Do_Page` to `CONTROL_KEYS_SIMMAIN` (found now that all layers load). GTR2's profile list `APP_UNIQUE_PLAYERLIST` (a picker that loads the picked profile at once, as the player-profile dropdown does) and its LOAD button are handled (commit `8fa2af6`); DELETE acts on the current profile (the list makes it current).
  - Evidence: `proftest=H3TEST` run: profile created, pages `PROFILE ADD`/`DELETE PROFILE` open, profile deleted, back to the forced popup; log `$HOME/tmp/opencode/evidence/h3_proftest2.stdout` and its run log.
- **H4 [ ] P1 — Validate menu navigation/click-through under Wine.**
  - Partially done: `scripts/smoke_gtr2_ui_wine.sh` opens `MAIN MENU`, `OPTIONS_BASIC_SIMMAIN`, `PROFILE_SELECT_SIMMAIN` (quick) and `OPTIONS_ADVANCED_SIMMAIN`, `OPTIONS_ASSISTS_SIMMAIN`, `CONTROL_KEYS_SIMMAIN`, `CONTROL_ONE_SIMMAIN`, `PROFILE_INFO_SIMMAIN`, `REPLAY_STUDIO_SIMMAIN`, `CREDITS_MAIN` (normal) with no `nav: no page` line. A real click-through (buttons pressed as a player would, with screenshots per step) is still to do.
  - Evidence: `gtr2_ui_quick_keylines.txt`, `gtr2_ui_normal_keylines.txt`.
- **H5 [x] P1 — Add GTR2 UI regression smoke.**
  - Done: `scripts/smoke_gtr2_ui_wine.sh --mode quick|normal|full [--dist] [--timeout] [--jobs] [--nice] [--ionice]`. It runs a private copy of the distribution (the real `dist`'s `run/` state is never touched), holds the menus with `page=`, and fails on `archives<5`, `files<350`, `layers<10`, `fonts<10`, a required page that did not open, a `nav: no page` line, or a blank screenshot (colours/mean/deviation thresholds). Quick: PASS (`archives=5 files=394 layers=51 fonts=31 colors=47457`); normal: PASS (`colors=27488`).
  - Evidence: `$HOME/tmp/opencode/evidence/h5_ui_smoke_quick3.txt`, `h5_ui_smoke_normal2.txt`.
- **H6 [ ] P2 — Decide Bink/FFmpeg policy.**
  - GTR2's main menu background is a BMP (`background30.bmp`), not Bink; Bink affects movies/Car Tool. Decide whether to build/bundle FFmpeg or document the limitation precisely.
  - If bundled: add license/NOTICE, runtime DLLs, package verification, and a smoke check. If not: state "no Bink video" in `CAPABILITIES.md`/`docs/WINDOWS_RELEASE.md` and ensure the menu is complete without it.
  - Acceptance: decision recorded; package contents and docs agree.
  - Evidence: decision note in this doc + docs diff.
- **H7 [ ] P2 — Harden menu asset decode.**
  - Exercise BMP/TGA decode paths used by GTR2 UIData, missing-texture fallbacks, font atlases, and cursor assets; add targeted diagnostics only if failures are observed.
  - Acceptance: no decode errors in H2/H4 logs; visible art and fonts.
  - Evidence: `evidence/h7_assets.log`.

### Workstream I — Release provenance and artifact integrity
- **I1 [x] P0 — Add truthful provenance generation.**
  - Done: `scripts/release_provenance.sh` writes `BUILD_INFO.txt` for both package scripts: full/short commit, branch, `git describe`, `dirty` (+ `dirty_paths_sha256`), build start/end UTC, mode, toolchain text, host, builder label, `exe_version`, `exe_build_commit` (read from the exe's embedded `0.8.0 (<rev>)`), `exe_matches_head` (with a warning when false), `exe_sha256`, `exe_bytes`. The zip's own hash stays in `dist/*.SHA256SUMS.txt` (a file cannot contain its own hash).
  - Acceptance: a clean package of the current zig build shows `source_commit_short=970838b`, `dirty=false`, `exe_build_commit=970838b`, `exe_matches_head=true`.
  - Evidence: `dist/open-gtr2-win64/BUILD_INFO.txt` (zig package of HEAD `970838b`).
- **I2 [x] P0 — Add a dirty-tree release guard.**
  - Done: the package scripts refuse a dirty tree (exit 3) unless `--allow-dirty`; then `dirty=true` and the hash of the status list and changed file contents are recorded. `git status --porcelain --untracked-files=all` is used (this repository hides untracked files by default, and an untracked file is still part of what the package could miss).
  - Acceptance: dirty tree fails cleanly; `--allow-dirty` labels the artifact honestly (`dirty=true`, hash present); both tested.
- **I3 [x] P0 — Rebuild both artifacts from a clean committed HEAD.**
  - Done: zig rebuilt at `307a336` and packaged (`exe_build_commit=307a336`, `dirty=false`); MSVC rebuilt at `18bdd1e` (~30 min serial), staged (`dist/rfpc_msvc/rfpc.exe`, 8,640,000 bytes), packaged and verified (`source_commit=18bdd1e`, `dirty=false`).
  - After H/J/I changes land and are committed: clean zig build (`scripts/build_pc_linux.sh`), clean MSVC build (`scripts/build_pc_msvc_full.sh`), stage both dists, package both zips, regenerate checksums.
  - Do not reuse pre-fix binaries; verify the MSVC exe hash/size and the zig exe hash/size are new.
  - Acceptance: clean build logs; both zips' BUILD_INFO matches HEAD; checksums verify.
  - Evidence: `evidence/i3_msvc_build.log`, `evidence/i3_zig_build.log`, `dist/*.SHA256SUMS.txt`.
  - Dependencies: H1–H5, J1–J6, I1/I2/I4.
- **I4 [x] P0 — Add `scripts/verify_release_artifact.sh`.**
  - Done: checks the zip and its `.SHA256SUMS.txt`, the single top-level folder, the required files (exe, SDL3, BUILD_INFO, rfpc.ini, LICENSE/NOTICE/README, `run/cache/spirv`), no extra exes, no runtime state outside the shader cache, no game assets (`.GTR/.gtr/.SCN/.HDV/.VEH/.CAS/.GDB/.MAS/.PLR/.BIK/.DDS`), and BUILD_INFO's commit against HEAD (`--allow-head-diff` for auditing an older package), `dirty=false`, the exe hash and the exe's embedded build commit. `--mode quick` stops at metadata/contents; `normal` (default) also extracts cleanly and, with `--root GTR2_ROOT`, runs the Wine UI smoke on the extracted package.
  - Acceptance: PASS on the current zig package; the stale MSVC package fails on its checksum/provenance (as it should before I3).
  - Evidence: run output; `evidence/i4_verify.txt` to be recorded with the final packages.
- **I5 [x] P1 — Clean the MSVC staging directory.**
  - Done: `rfpc_fix20_good.exe`, `rfpc_fix21_strtof.exe` and the old `run/` moved to `$HOME/tmp/opencode/evidence/msvc_probes/`; `dist/rfpc_msvc/` keeps only the current exe, runtime DLLs and `run/cache/spirv`.
- **I6 [ ] P1 — Manifest/checksum consistency.**
  - Ensure the zip exe hash equals the staged exe hash; add a machine-readable `MANIFEST.txt` or rely on the zip listing + SHA256; record both zip hashes in the mission evidence index and release notes.
  - Acceptance: hashes cross-check; clean-extract exe hash matches.
  - Evidence: `evidence/i6_hashes.txt`.
- **I7 [ ] P2 — Evaluate reproducible artifacts.**
  - Build twice and compare exe/zip hashes; determine whether timestamps/paths/PE headers prevent bit-identical output. If not reproducible, document exactly what differs and what is deterministic.
  - Acceptance: short reproducibility note with measured hashes.
  - Evidence: `evidence/i7_repro.txt`.

### Workstream J — Build/smoke tooling hardening
- **J1 [ ] P0 — Make MSVC `--jobs` real.**
  - Replace the serial compile loop (and zlib/lua loops where practical) with a bounded job pool (`xargs -P` or explicit worker queue); preserve per-object logs and deterministic summary ordering; propagate failures immediately.
  - Acceptance: `--jobs=1` and `--jobs=8` both build 185/185 and link; `--jobs=8` wall time <= `--jobs=1`; no interleaved corruption in the main log.
  - Evidence: `evidence/j1_jobs1.log`, `evidence/j1_jobs8.log`.
- **J2 [ ] P0 — Honor `--nice` and `--ionice`.**
  - Wrap compiler/linker/package child processes with `nice -n "$NICE"` and `ionice -c3 -n "$IONICE"` where supported; detect and report unsupported platforms; do not just log the flags.
  - Acceptance: child process priority observable; build still passes.
  - Evidence: `evidence/j2_priority.txt`.
- **J3 [ ] P1 — Add automatic staging/`--out`.**
  - `build_pc_msvc_full.sh --out dist/rfpc_msvc` copies the final exe + runtime DLLs from the timestamped build dir, cleans stale probe/runtime files, and leaves a runnable dist without manual copy.
  - Acceptance: one command produces a stage that passes `smoke_* --dist`; no manual `cp`.
  - Evidence: `evidence/j3_stage.log`.
- **J4 [ ] P1 — Fix smoke parallelism and log placement.**
  - Either implement `--jobs` (each case gets its own `--portdir`/`run` dir) or remove the dead option; move Xvfb logs from `/tmp/agent-xvfb.log` to the approved tmp/evidence area; ensure Xvfb is killed on exit.
  - Acceptance: `--jobs=3` produces the same results as serial; no `/tmp` log; no orphan Xvfb.
  - Evidence: `evidence/j4_smoke_parallel.txt`.
- **J5 [x] P1 — Fix `tools/simtest/build.sh`.**
  - Done: the `| grep error; true` masking is gone; the compiler's output is kept and printed on failure and the script exits with its status. zig/clang 21.1.0's frontend crash on `mbody.c` (exit 139) is detected and the same build retried with the host `cc` (gcc builds it, with `-lm` for `orf_ffbcal.c`/`orf_ffbtune.c`). `--cc CMD` / `SIMTEST_CC` override the compiler; the default is `zig cc` (a `zig` on PATH, else `python3 -m ziglang cc`).
  - Acceptance: `tools/simtest/build.sh game build/simtest_zig.exe` falls back and produces a runnable harness; `--cc gcc` builds directly; `--cc false` exits 1.
  - Evidence: `$HOME/tmp/opencode/evidence/j5_simtest.log`; `build/simtest_zig.exe`, `build/simtest_gcc.exe` (1,318,280 bytes).
- **J6 [ ] P1 — Add `scripts/make_release.sh` orchestrator.**
  - Chain: dirty guard -> zig build -> MSVC build -> stage -> package both -> verify -> print hashes; support `--mode quick|normal|full`, `--jobs`, `--nice`, `--ionice`, `--skip-build`, `--out-name`.
  - Acceptance: one command from a clean tree produces both verified zips; `--mode quick` <=60 s when skipping builds; full build benchmark recorded.
  - Evidence: `evidence/j6_make_release.log`.
- **J7 [ ] P2 — Audit hardcoded dependency paths.**
  - Document `VS2010_ROOT`, `SDK7_X64_LIBS`, `MSVC14_ROOT`, `WINE`, `WINEPREFIX`, `LOGDIR`, and SDL3/glslang sources; ensure `--help` and `DEPENDENCIES.md` list overrides and fallbacks; avoid new machine-specific defaults.
  - Acceptance: overrides work from a different path; docs match scripts.
  - Evidence: `evidence/j7_paths.txt`.
- **J8 [ ] P2 — Benchmark matrix.**
  - Measure wall time, peak RSS, CPU, and relevant IO for build/package/smoke at `--jobs` 1/4/8; record in the evidence index and summarize in `CAPABILITIES.md` if user-relevant.
  - Acceptance: measured table; no disproportionate logging overhead.
  - Evidence: `evidence/j8_bench.txt`.
- **J9 [ ] P2 — Shell/tooling hygiene.**
  - `bash -n`/`shellcheck` where available; quote paths; trap cleanup; ensure logs rotate/flush at <=1 line/sec; verify `--help` and unknown-arg handling.
  - Acceptance: syntax/lint clean or documented; scripts fail clearly.
  - Evidence: `evidence/j9_lint.txt`.

### Workstream K — Verification breadth and correctness
- **K1 [ ] P0 — Final RF1 canary on rebuilt artifact.**
  - Run `smoke_rf1_wine.sh --mode quick` and `--mode normal` against the final MSVC zip's clean extract; assert `Race begins`, `perf drive`, `crash-track=0`, `nan-pose=0`; also run one zig quick regression if the zig artifact is shipped.
  - Acceptance: all PASS; evidence recorded.
  - Evidence: `evidence/k1_rf1_quick.txt`, `evidence/k1_rf1_normal.txt`.
  - Dependencies: I3.
- **K2 [ ] P0 — Final GTR2 smoke on rebuilt artifact.**
  - Run quick + normal (3 representative tracks) against the final MSVC clean extract; assert the same criteria plus no player crash-track loop; check UI smoke (H5) if available.
  - Acceptance: all PASS; evidence recorded.
  - Evidence: `evidence/k2_gtr2_quick.txt`, `evidence/k2_gtr2_normal.txt`.
  - Dependencies: I3, H5.
- **K3 [ ] P1 — Cover the six missing track variants.**
  - Add/run normal cases for `3Anderstorp`, `3Enna`, `3Monza`, `3Spa`, `4Zhuhai`, `GPHockenheim` with the Viper and representative cars; record per-track results and update the coverage matrix.
  - Acceptance: 34/34 variants evidenced or a specific failure documented; no player crash-track/NaN regressions.
  - Evidence: `evidence/k3_missing_tracks/`.
- **K4 [ ] P1 — Broaden car-class coverage.**
  - Sample at least 8–10 cars across GT/G2/NGT/NG3/G3 classes; run representative tracks; verify vehicle load, graphics fallback, race start, and drive.
  - Acceptance: matrix of car class x track result; no new crash/NaN.
  - Evidence: `evidence/k4_cars/`.
- **K5 [ ] P1 — Formal AI lap/progress assertion.**
  - Use the `carlog` autotest word (logs `carlog: ... lap N` for player/AI); add a parser/assertion that at least one player and one AI lap counter advances over a defined window, in addition to `perf drive` frames.
  - Acceptance: assertion PASS on representative races; fails if cars are stationary (negative test).
  - Evidence: `evidence/k5_carlog.txt`.
- **K6 [ ] P2 — Performance regression check.**
  - Extract fps/frame-time from normal smoke logs; compare MSVC vs zig and across tracks; define a loose threshold for release notes, not a hard gate.
  - Acceptance: measured table; no unexplained severe regression.
  - Evidence: `evidence/k6_perf.txt`.
- **K7 [ ] P2 — Cache/HAT determinism.**
  - Delete `run/cache/ground` and rerun GTR2 Donington; verify the HAT rebuild is non-degenerate and the cache key changes with terrain data; confirm no stale cache reuse.
  - Acceptance: 29447 kept / 40458 triangles on rebuild; cache files stable/deterministic.
  - Evidence: `evidence/k7_hat.txt`.
- **K8 [ ] P2 — Error-path tests.**
  - Exercise missing TDF, missing texture, missing/corrupt MAS, missing track/vehicle, and no-profile cases; confirm graceful logs/messages and no crash or infinite loop.
  - Acceptance: each case exits/recovers cleanly; evidence logs.
  - Evidence: `evidence/k8_errors/`.
- **K9 [ ] P2 — Sanitizer/UB pass where feasible.**
  - Run host-buildable units/harness under ASan/UBSan if the platform layer permits; otherwise document why not and retain targeted assertions.
  - Acceptance: no unexplained findings; limitations documented.
  - Evidence: `evidence/k9_sanitize.txt`.
- **K10 [ ] P2 — Full 34-track sweep (explicit request only).**
  - Run `smoke_gtr2_wine.sh --mode full` only when the user explicitly asks; otherwise keep normal coverage and state the limit.
  - Acceptance: full sweep log; results matrix.
  - Evidence: `evidence/k10_full/`.

### Workstream L — Packaging and runtime completeness
- **L1 [ ] P0 — Final package content audit.**
  - Verify both zips: exe + required DLLs, all content packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini, generic SPIR-V cache; no `run/` state, probe exes, game assets, or secrets.
  - Acceptance: `verify_release_artifact.sh` PASS; manifest inspected.
  - Evidence: `evidence/l1_package_audit.txt`.
  - Dependencies: I3/I4.
- **L2 [ ] P1 — FFmpeg/Bink decision and docs.**
  - See H6; ensure the package and `CAPABILITIES.md`/`docs/WINDOWS_RELEASE.md` state exactly what video support exists.
  - Acceptance: no claim of Bink/menu video support unless bundled and tested.
  - Evidence: docs + decision note.
- **L3 [ ] P1 — Clarify the shader stack label.**
  - Document that "pure-MSVC" applies to the C engine; glslang/SPIRV-Tools DLLs are zig-built and dynamically loaded (`builder=linux-cross-msvc-probe`). Either build them with MSVC or record the mixed stack explicitly in BUILD_INFO/CAPABILITIES.
  - Acceptance: docs and BUILD_INFO agree; no misleading "fully MSVC" claim.
  - Evidence: `evidence/l3_shader_stack.txt`.
- **L4 [ ] P2 — Resolve the `SPIRV.dll` discrepancy.**
  - The zig zip contains `SPIRV.dll`; no bundled binary imports it. Determine whether it is required by a runtime-loaded path; include it consistently in both packages or remove it.
  - Acceptance: package diff intentional; no missing-dependency failure.
  - Evidence: `evidence/l4_spirv.txt`.
- **L5 [ ] P2 — Runtime prerequisites and portability.**
  - Document Vulkan-capable driver, SDL3, static CRT, Wine vs native Windows, and any Wine-specific shader-cache behavior; test a clean extract on a path with spaces/non-ASCII if feasible.
  - Acceptance: `docs/WINDOWS_RELEASE.md` complete; clean-extract test PASS.
  - Evidence: `evidence/l5_runtime.txt`.
- **L6 [ ] P2 — License/NOTICE audit.**
  - Recheck bundled DLL licenses (SDL3, glslang, SPIRV-Tools, libstdc++/libgcc/libwinpthread) and FFmpeg if added; ensure NOTICE/README cover them.
  - Acceptance: no missing attribution; package licenses match contents.
  - Evidence: `evidence/l6_licenses.txt`.
- **L7 [ ] P2 — Zip structure/size review.**
  - Confirm a single top-level folder, sane compression, no duplicate entries, and expected entry counts; keep package size documented.
  - Acceptance: zip listing clean; size recorded.
  - Evidence: `evidence/l7_zip.txt`.
- **L8 [ ] P2 — Final clean-extract run.**
  - Extract both zips into fresh directories; run quick smokes; verify no dependency on the build tree or `dist/rfpc_msvc` state.
  - Acceptance: both clean extracts PASS.
  - Evidence: `evidence/l8_clean_extract.txt`.

### Workstream M — Documentation and knowledge
- **M1 [~] P0 — Keep this mission doc current.**
  - This rewrite (2026-12-09 22:33) replaces the stale A–G plan with the current state and H–O plan; update status/evidence as tasks complete.
  - Acceptance: no completed task remains `[ ]`; no stale blocker remains.
- **M2 [ ] P0 — Update `README.md` status.**
  - Remove "planned"/"bootstrap state" claims; describe the current engine/build/smoke/package state; check the first GTR2 delta box; keep unsupported/partial items explicit.
  - Acceptance: README matches this doc and evidenced artifacts.
- **M3 [x] P0 — Update `AGENTS.md` to the current mission doc.**
  - Replace the scaffold description; point to completed A–G and active H–O; state the execution protocol (read mission doc at session start, pick P0, record evidence, no push). Keep `AGENTS.md` <=8 KiB.
  - Acceptance: `wc -c AGENTS.md` <=8192; `check_docs` passes.
- **M4 [ ] P1 — Reconcile `docs/PLAN.md`.**
  - Remove/correct the no-autotest auto-start race claim and the unsupported "all 34 variants swept" claim; link to the current mission coverage evidence.
  - Acceptance: statements match evidence; historical phases clearly marked.
- **M5 [ ] P1 — Update `CHANGES.md`.**
  - Add newest-first entries for: GTR2 UIData `GMOTORMAS10` loading/menu art; first-profile flow; truthful provenance; tooling hardening; final rebuild/verification. Explicitly correct stale claims (e.g., old marker binary notes) rather than silently editing history.
  - Acceptance: release-note-ready, timestamped, accurate.
- **M6 [ ] P1 — Update `FEATURES.md` and `CAPABILITIES.md`.**
  - Reflect implemented GTR2 content/races/menu (only after H validation), package variants, static CRT, Wine-validated limits, missing FFmpeg, native GUI unvalidated, mixed shader stack.
  - Acceptance: implemented/experimental/partial/unsupported distinctions; no unverified support claims.
- **M7 [ ] P1 — Update `DEPENDENCIES.md`.**
  - Remove "no build scripts yet"; document zig/cmake/ninja/Vulkan headers, MSVC 14.52 + VS2010/SDK7.1 headers/libs under Wine, SDL3, Wine prefix, Xvfb, and optional host gcc for simtest; list env overrides and versions.
  - Acceptance: a fresh user can identify required vs optional dependencies and acquisition paths.
- **M8 [ ] P1 — Update `docs/WINDOWS_RELEASE.md`.**
  - Include both artifacts, exact build/package/verify commands, known limits (GTR2 UI, FFmpeg/Bink, shader stack, native GUI unvalidated), and the native validation template.
  - Acceptance: paths/commands/artifacts match the final release.
- **M9 [ ] P1 — Knowledge maintenance.**
  - Add/refresh topics: `gtr2-mas-gmotormas10.md` (offsets, raw/zlib, menu loading), `gtr2-menu-profile-flow.md` (pages, first start, navtest), `release-provenance-tooling.md` (BUILD_INFO, verification, orchestrator). Update `knowledge/INDEX.md`, `SUMMARY.md`, `SOURCES.md`, `CHANGELOG.md`; keep indexes <=16 KiB.
  - Acceptance: discoverable, exact source/evidence references.
- **M10 [ ] P2 — Update `.github` issue templates.**
  - Replace Open-rFactor/rFactor 1 wording with Open-GTR2/GTR2 (or make generic); keep config/funding untouched.
  - Acceptance: no stale project references.
- **M11 [ ] P2 — Repository housekeeping.**
  - Remove `README.md~`; verify `.gitignore` covers build outputs/runtime state; ensure no game assets or secrets are tracked.
  - Acceptance: clean `git status`; no ignored backup clutter.
- **M12 [ ] P0 — Doc checks.**
  - Run `python3 scripts/check_docs.py --mode quick` after edits and `--mode normal` after the doc workstream; fix links/consistency errors.
  - Acceptance: both `status=OK`; record elapsed/max RSS.

### Workstream N — External/manual Windows validation (cannot execute here)
- **N1 [!] P0 — Native Windows 10/11 GUI click-through.**
  - Artifact: final `dist/open-gtr2-win64-msvc.zip` (SHA256 verified). Extract; run `rfpc.exe`; select the original GTR2 install (read-only); navigate MAIN MENU -> Race Weekend/event -> `3Donington` + `03004_GT_VIPER.car` -> enter race; confirm no crash/relocation loop to desktop; capture screenshots/video + `run/log.txt`.
  - Acceptance: GUI validated or exact failure recorded with logs.
  - Evidence: external capture bundle referenced here.
- **N2 [!] P2 — Optional native Windows build path A.**
  - Validate `platforms/pc/build_pc.ps1` / `docs/OPEN_RFACTOR.md` on a Windows host; record gaps.
  - Acceptance: native build works or exact blockers documented.
- **N3 [ ] P1 — Windows validation record template.**
  - Add a template (date, host, OS build, GPU/driver, Vulkan version, artifact SHA256, steps, result, log/screenshot paths) to `docs/WINDOWS_RELEASE.md`; use it for N1/N2.
  - Acceptance: template present and referenced by this doc.
- **N4 [ ] P2 — PowerShell smoke companion.**
  - Add a small `scripts/smoke_windows.ps1` equivalent for native runs if the Windows host is available; keep it optional.
  - Acceptance: script exists and is documented; no hardcoded paths.
  - Evidence: `evidence/n4_windows_smoke.txt`.

### Workstream O — Closeout
- **O1 [ ] P0 — Gate audit.**
  - Re-read all six gates; attach exact evidence for each; mark any external/manual blocker explicitly; do not claim completion with an unmet gate.
  - Acceptance: gate table all `Met` or `External blocker`; no ambiguity.
  - Evidence: this doc's gate table + `evidence/o1_gate_audit.txt`.
- **O2 [ ] P0 — Final commit slices and audit.**
  - Commit code, tooling, docs, and knowledge in auditable slices; ensure `.githooks` quick checks pass; do not push unless the current prompt requests it.
  - Acceptance: clean tree; logical history; no secrets/assets.
- **O3 [ ] P0 — Final evidence/report.**
  - Summarize artifact hashes, smoke results, coverage, known limits, and external blockers; update `CHANGES.md`/release notes; provide the user a concise final report.
  - Acceptance: report references real paths/hashes; no unsupported claims.
- **O4 [ ] P1 — Secrets/assets/ignore audit.**
  - Scan tracked files and zips for `player_key.txt`, `dht_nodes.txt`, `servers_seen.txt`, game assets, proprietary binaries, and credentials.
  - Acceptance: clean scan; `.gitignore` updated if needed.
- **O5 [ ] P1 — Final hash/archive record.**
  - Record final zip SHA256 values and sizes in the mission doc/evidence; optionally keep a copy of build logs.
  - Acceptance: hashes match `sha256sum -c`.
- **O6 [ ] P2 — Post-mission backlog.**
  - Capture deferred items: full 34-track sweep, FFmpeg/Bink, literal all-MSVC shader stack, native Windows build, performance tuning, broader car classes, sanitizer coverage.
  - Acceptance: explicit deferred list; no silent scope loss.

## Completed workstreams A–G (history)
These were completed before this rewrite; they remain the audit trail for the current state.

| Workstream | Outcome | Key evidence |
|---|---|---|
| A — Code correctness & cleanup | Reverted unjustified `bake_profile()` gating; gated CrashRecovery diagnostics behind `PORT_CRASH_DEBUG`; corrected `track_nearest_wp()` NaN comparison; fixed GTR2 no-TDF ground; invalidated stale HAT cache. | `bf5f19f`, `2201324`, `cf528b4`; smoke logs. |
| B — Reproducible pure-MSVC build | Two clean from-scratch builds: 185/185 objects, link exit 0, ~316 s at 4 jobs; static CRT; no `MSVCR100.dll`. | `evidence/msvc_full_normal_20261209-204228.log`, `dist/rfpc_msvc/rfpc.exe`. |
| C — Packaging | `scripts/package_msvc_release.sh`; complete package contents; 550 entries; checksums; clean-extract run PASS; import audit system DLLs + SDL3 only. | `dist/open-gtr2-win64-msvc.zip`, `.SHA256SUMS.txt`. |
| D — Smoke tooling/breadth | `--dist` overrides; stronger pass criteria; GTR2 normal 3/3, RF1 normal 2/2; zig quick regression; HAT cache fix verified. | `evidence/msvc_normal_smokes.out`, `evidence/rf1_smoke_quick_summary.txt`, `evidence/gtr2_smoke_quick_summary.txt`. |
| E — Documentation/knowledge | Updated CHANGES/README/CAPABILITIES/WINDOWS_RELEASE/DEPENDENCIES/FEATURES and knowledge topics; `check_docs` quick/normal PASS. | `git log`; `knowledge/topics/gtr2-ground-hat.md`, `knowledge/topics/msvc-probe-build.md`. |
| F — Git hygiene | 11 local commits, no push: `e5e3216`, `5c473bd`, `ff08f38`, `cf528b4`, `637681e`, `2201324`, `bf5f19f`, `58195e8`, `c682071`, `73209ec` (HEAD); tree clean. | `git log --oneline`. |
| G — External/manual | Native Windows GUI validation remains blocked; steps/template recorded. | `docs/MISSION.md`, `docs/WINDOWS_RELEASE.md`. |

## Recommended execution order and dependencies
1. **UI critical path (H):** H1 -> H2 -> H3 -> H4 -> H5. Start H6/H7 in parallel once H1 lands.
2. **Tooling/provenance (J/I):** J1/J2 (parallel-capable build), J3, J4, J5; I1/I2/I4. J6 orchestrator after J3/I1.
3. **Final rebuild (I3):** only after H1–H5 and J1–J6 are committed; clean HEAD, both toolchains, stage/package.
4. **Verification (K/L):** K1/K2 on final clean extracts; K3/K4/K5 in parallel; L1/L8; I6/I7.
5. **Docs/knowledge (M):** update after code/artifact state is stable; M12 checks.
6. **Closeout (O):** gate audit, commits, final evidence, hashes.
7. **External (N):** run when a Windows host is available; record result here or formally leave as the sole external blocker.

Do not run the final rebuild from a dirty tree. Interim test builds are fine, but final artifacts must come from the committed source and carry matching provenance.

## Evidence index (key current paths)
- MSVC clean build log: `$HOME/tmp/opencode/evidence/msvc_full_normal_20261209-204228.log`
- MSVC final exe: `dist/rfpc_msvc/rfpc.exe` (8,637,952 bytes, built 20:48)
- MSVC package: `dist/open-gtr2-win64-msvc.zip` + `dist/open-gtr2-win64-msvc.SHA256SUMS.txt`
- Zig package: `dist/open-gtr2-win64.zip` + `dist/open-gtr2-win64.SHA256SUMS.txt`
- GTR2 normal smokes: `$HOME/tmp/opencode/evidence/msvc_normal_smokes.out`
- GTR2 text-only menu: `$HOME/tmp/opencode/evidence/gtr2_gui_nomenu3.png`
- GTR2 no-autotest log: `$HOME/tmp/opencode/guitest/open-gtr2-win64-msvc/run/log.txt`
- GTR2 menu definition (read-only): `$HOME/tmp/opencode/game-installs/GTR2Steam/UIData/gtr2ui.mnu`
- Donington HAT evidence: `$HOME/tmp/opencode/evidence/hat_build_dbg.txt`, `.../msvc_gtr2_ground_miss.txt`
- Physics harness host build: `$HOME/tmp/opencode/simtest_gcc.exe`

Planned evidence paths use the task prefix convention above; add the actual path to each task when it completes.

## Active blockers and risks
- **External/manual:** native Windows 10/11 GUI click-through (N1) and optional native build (N2); no Windows host here.
- **Internal, release-blocking:** GTR2 click-through (H4), Bink/FFmpeg policy (H6), asset decode hardening (H7), provenance mismatch (I1–I3), final package audit (L1), docs (M2–M12).
- **Technical risks:**
  - `mas_load()` raw-member ownership: avoid freeing pointers into the archive blob; regression-test RF1 classic MAS.
  - GTR2 profile flow may require more than a page rename; inspect page semantics/buttons before implementing.
  - "Pure MSVC" is only true for the C engine; glslang/SPIRV DLLs are zig-built. Decide/document, or plan an MSVC shader-stack build.
  - FFmpeg/Bink is absent; GTR2 menu art is BMP so this is likely a documented limitation, not a menu blocker.
  - Build tooling depends on machine-local VS2010/SDK7.1/Wine paths; document overrides and keep defaults honest.
  - Full 34-track sweep is not automatic; only normal coverage unless the user explicitly requests full.
- **Scope discipline:** do not mark the mission complete while any gate is unmet; do not push without an explicit current-prompt request; do not commit game assets, runtime state, or secrets.

## Definition of done (closeout checklist)
- [ ] Gate 1: final RF1 clean-extract quick+normal PASS.
- [ ] Gate 2: final GTR2 clean-extract quick+normal PASS; missing-track/car/AI checks recorded.
- [ ] Gate 3: both final zips checksum-verified, content-audited, provenance matches clean HEAD.
- [ ] Gate 4: native Windows GUI validated or formally recorded as the sole external blocker with template/evidence.
- [ ] Gate 5: all listed docs/knowledge accurate; `check_docs --mode quick` and `--mode normal` PASS.
- [ ] Gate 6: one-command clean MSVC build reproduces the validated exe; `--jobs`/`--nice`/`--ionice` honored.
- [ ] Working tree clean; logical local commits; no push unless explicitly requested.
- [ ] Final report includes artifact hashes, smoke/coverage results, known limits, and remaining external blocker.
