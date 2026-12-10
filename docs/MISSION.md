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

## Current evidenced state (2026-12-09 22:33)
- **Repository:** `HEAD 73209ec` (`docs/MISSION: normal-mode smokes PASS ...`), working tree clean, `main` ahead of `origin/main` by 11 commits; nothing pushed. No files changed during the report-only investigation that preceded this plan.
- **Engine/content:** RF1 quick + normal (`Toban_Long`, `TOBAN_Short`) PASS; GTR2 quick + normal 3/3 (`3Donington`, `3Barcelona`, `4Dubai`) PASS; all `crash-track=0`, `player-crash=0`, `nan-pose=0`. GTR2 Donington builds a non-degenerate HAT (29447 kept / 40458 triangles) after the no-TDF default-terrain fix.
- **MSVC build:** two from-scratch runs PASS (`185/185` objects, `link_exit=0`, ~316 s at 4 jobs); definitive exe `dist/rfpc_msvc/rfpc.exe` 8,637,952 bytes, static CRT (`libcmt`/`libcpmt`), imports only system DLLs + bundled `SDL3.dll`; glslang/SPIRV DLLs are zig-built and loaded dynamically.
- **Packages:** `dist/open-gtr2-win64-msvc.zip` (550 entries) and `dist/open-gtr2-win64.zip` (551 entries) both `sha256sum -c` OK and clean-extract standalone PASS. Content diff is only `rfpc.exe`, `BUILD_INFO.txt`, and zig-only `SPIRV.dll`. Both lack FFmpeg/Bink support. The MSVC zip correctly excludes stale probe exes even though `dist/rfpc_msvc/` still contains them.
- **Provenance mismatch:** MSVC exe built 20:48, zip 20:55, `BUILD_INFO source_commit=2201324` (20:43), while `bf5f19f` (track.c NaN-safe waypoint compare) landed 20:57. Zig exe mtime 19:39; zig zip built 20:58 with `BUILD_INFO source_commit=58195e8` (20:58). The recorded commits do not describe the binaries; the packages must be rebuilt from a clean committed HEAD.
- **GTR2 menu:** no-autotest launch reaches the real menu definition (`246` pages, `4534` attributes, `4384` gizmos; `layers 16 attrs 203`, `fonts 31`) but every UIData archive is ignored: five `Source_MAS` names are logged, then `archives 0 files 0`; screenshot `$HOME/tmp/opencode/evidence/gtr2_gui_nomenu3.png` is a text-only MAIN MENU on a black background. Root cause confirmed: `game/mas.c:mas_load()` parses only classic rFactor MAS; GTR2 `.GTR` files are `GMOTORMAS10` type-0. `mas_index_open()` already parses the format; `image.c` already supports the archived BMP/TGA assets.
- **First-profile flow:** GTR2 log shows `nav: no page "FIRST_PROFILE_PAGE"`; GTR2 has `PROFILE_SELECT_SIMMAIN` / `PROFILE ADD` / `PROFILE_INFO_SIMMAIN`, not `FIRST_PROFILE_PAGE`. One click and one key-navigation probe were inconclusive (missing art/hitboxes vs focus/automation not distinguished).
- **Track coverage:** evidence covers 28 of 34 GTR2 track variants. Missing: `3Anderstorp`, `3Enna`, `3Monza`, `3Spa`, `4Zhuhai`, `GPHockenheim`. The `docs/PLAN.md` claim that all 34 were swept is unsupported.
- **Tooling:** `build_pc_msvc_full.sh` logs `--jobs`/`--nice`/`--ionice` but compiles serially; output stays in timestamped `$HOME/tmp/opencode/msvc-full-*` and is copied manually. Smoke scripts log `--jobs` but run cases sequentially; Xvfb log is `/tmp/agent-xvfb.log`. `tools/simtest/build.sh` masks compiler failure; zig/clang 21.1.0 reproducibly segfaults on `mbody.c`, while host gcc builds/runs it with `orf_ffbcal.c` + `orf_ffbtune.c`.
- **Docs:** `docs/MISSION.md` was stale (this rewrite fixes it). `README.md` still says "planned"/"bootstrap state"; `AGENTS.md` still says "documentation/scaffold only"; `docs/PLAN.md` has the false auto-start/all-34-swept claims; `.github` issue templates still reference Open-rFactor/rFactor 1; `README.md~` exists but is ignored.
- **External blocker:** native Windows 10/11 GUI validation cannot be executed on this Linux host. The GTR2 UI defects are internal and must be fixed before that validation is meaningful.

## Detailed task plan

### Workstream H — GTR2 UI correctness (release-blocking)
- **H1 [ ] P0 — Extend `mas_load()` for `GMOTORMAS10` type-0 archives.**
  - Root cause: `game/mas.c:mas_load()` uses classic offsets (`count` at 20, directory at `0x20`, data at `0x20 + count*0x100`, member size at `0xF4`); GTR2 uses `count` at 16, directory at 24, data at `24 + count*0x100`, and record fields offset/unpacked/stored at `+4/+8/+12`, name at `+16`.
  - Implementation: reuse/refactor the `mas_index_open()` type-0 parsing; add raw-member support to `MasLibrary`/`MasFile` (GTR2 members may be stored raw or zlib; `mas_find()`/`mas_release()` must not free pointers into the archive blob); keep the classic path byte-compatible; add bounds checks and a clear per-archive log line.
  - Validation: GTR2 no-autotest log must show `archives >= 5` and `files > 0` (RF1 remains `archives 6 files 629`); GTR2 quick smoke still `crash-track=0 player-crash=0 nan-pose=0`; RF1 quick regression PASS.
  - Evidence: `evidence/h1_mas_gtr2.log`, before/after menu log, diff summary.
  - Dependencies: none; do first.
- **H2 [ ] P0 — Validate GTR2 menu art/assets under Wine after H1.**
  - Run the real menu (no autotest) and capture a screenshot; verify `background30.bmp` and button art appear, `fonts 31` remains sane, no image-decode errors, and menu pages are visible.
  - Check the six UIData archives (`UIAssets.GTR` 81 members, `GTR2Options.GTR` 232, `GTR2TextOptions.gtr` 54, `BackgroundsA.GTR` 11, `BackgroundsB.GTR` 16, `ListAssets.GTR` 3) load without corruption.
  - Acceptance: non-black populated menu screenshot; log shows expected archive/file counts; no missing-texture/decode error flood.
  - Evidence: `evidence/h2_menu.png`, `evidence/h2_menu.log`.
  - Dependencies: H1.
- **H3 [ ] P0 — Map GTR2 first-start profile flow.**
  - Replace the rFactor-only `FIRST_PROFILE_PAGE` open with the GTR2 equivalent flow (`PROFILE_SELECT_SIMMAIN`, `PROFILE ADD`, `PROFILE_INFO_SIMMAIN`, `POPUP_ADDPROFILE_FORCED`) or an explicit GTR2-specific mapping.
  - Test two cases: (a) no `.PLR` under the port's `run/UserData` (first start), (b) an existing profile; verify the correct page opens, the name box behaves, and no `nav: no page` line appears.
  - Acceptance: first-start menu opens a GTR2 profile page; profile creation/selection reaches the main menu; no navigation errors.
  - Evidence: `evidence/h3_profile_first.log`, `evidence/h3_profile_existing.log`, screenshots.
  - Dependencies: H1/H2 for visible UI (logic can be developed in parallel).
- **H4 [ ] P1 — Validate menu navigation/click-through under Wine.**
  - Use the `navtest` emulator, `SimulateClick`, and/or keyboard navigation to move between main menu pages; distinguish missing-art/hitbox issues from automation/focus issues.
  - Cover at least: MAIN MENU -> OPTIONS, MAIN MENU -> REALISM/CONTROLS, and a profile page transition; assert page/history/text-box log changes and screenshots.
  - Acceptance: page changes are observed and reproducible; no crash or stuck modal; raw X11 click test is no longer the only evidence.
  - Evidence: `evidence/h4_navtest.log`, screenshots.
  - Dependencies: H1–H3.
- **H5 [ ] P1 — Add GTR2 UI regression smoke.**
  - Add `scripts/smoke_gtr2_ui_wine.sh` (or an assertion mode in `smoke_gtr2_wine.sh`) that fails when `archives==0`, `files==0`, a required menu page is missing, or the screenshot is effectively blank (if a pixel check is practical).
  - Use `--mode quick|normal|full`, `--dist`, `--timeout`, and per-run `--portdir`; keep logs under the approved tmp/evidence area.
  - Acceptance: script PASS on fixed build, FAIL on a deliberately broken archive path; `--mode quick` <=60 s.
  - Evidence: `evidence/h5_ui_smoke.txt`.
  - Dependencies: H1–H4.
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
- **I1 [ ] P0 — Add truthful provenance generation.**
  - Extend both package scripts (or a shared helper) to emit `BUILD_INFO.txt` with: full and short commit, branch, `dirty` flag, build start/end UTC, compiler/linker versions, build mode/flags, host, builder label, exe SHA-256, and package SHA-256 (after zip).
  - Use `git rev-parse HEAD`, `git status --porcelain`, `git describe --always --dirty`; do not claim a commit that was not built.
  - Acceptance: extracted `BUILD_INFO.txt` matches `git rev-parse HEAD`, `dirty=false`, and the packaged exe hash.
  - Evidence: `evidence/i1_build_info.txt`.
- **I2 [ ] P0 — Add a dirty-tree release guard.**
  - Packaging/build orchestrator refuses to build a release from a dirty tree unless an explicit `--allow-dirty`/`ALLOW_DIRTY=1` is passed; when allowed, `BUILD_INFO` records `dirty=true` and the dirty paths hash.
  - Acceptance: dirty tree fails cleanly; `--allow-dirty` still labels the artifact honestly.
  - Evidence: negative-test log.
- **I3 [ ] P0 — Rebuild both artifacts from a clean committed HEAD.**
  - After H/J/I changes land and are committed: clean zig build (`scripts/build_pc_linux.sh`), clean MSVC build (`scripts/build_pc_msvc_full.sh`), stage both dists, package both zips, regenerate checksums.
  - Do not reuse pre-fix binaries; verify the MSVC exe hash/size and the zig exe hash/size are new.
  - Acceptance: clean build logs; both zips' BUILD_INFO matches HEAD; checksums verify.
  - Evidence: `evidence/i3_msvc_build.log`, `evidence/i3_zig_build.log`, `dist/*.SHA256SUMS.txt`.
  - Dependencies: H1–H5, J1–J6, I1/I2/I4.
- **I4 [ ] P0 — Add `scripts/verify_release_artifact.sh`.**
  - Verify: zip exists; `.SHA256SUMS.txt` checks; expected top-level folder; required files (exe, runtime DLLs, packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini, SPIR-V cache); no probe exes; no `run/` runtime state; no game assets/secrets; BUILD_INFO commit equals current HEAD; dirty=false; exe hash matches staged exe.
  - Support `--mode quick|normal|full`, `--jobs`, `--nice`, `--ionice`; `quick` checks metadata/contents, `normal` adds clean-extract Wine smoke.
  - Acceptance: PASS on final zips; a deliberately injected stale exe/run file fails.
  - Evidence: `evidence/i4_verify.txt`.
- **I5 [ ] P1 — Clean the MSVC staging directory.**
  - Remove `dist/rfpc_msvc/rfpc_fix20_good.exe`, `dist/rfpc_msvc/rfpc_fix21_strtof.exe`, and runtime state; keep only the current exe + runtime DLLs (or move stale probes to an evidence archive).
  - Acceptance: `find dist/rfpc_msvc -maxdepth 1 -name 'rfpc_fix*.exe'` empty; package verifier still PASS.
  - Evidence: `evidence/i5_staging.txt`.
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
- **J5 [ ] P1 — Fix `tools/simtest/build.sh`.**
  - Remove `| head`/`true` masking; fail nonzero when compilation fails; detect the zig/clang 21.1.0 `mbody.c` frontend crash and fall back to host `gcc`/`cc` with `orf_ffbcal.c` + `orf_ffbtune.c`; print the exact command; add `--cc` override.
  - Acceptance: harness executable builds and runs here; failure exits nonzero; `WINDOWS_RELEASE.md` note updated.
  - Evidence: `evidence/j5_simtest.log`, `evidence/simtest_gcc.exe`.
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
- **Internal, release-blocking:** GTR2 UI archive loading (H1/H2), first-profile flow (H3), provenance mismatch (I1–I3), final package audit (L1), docs (M2–M12).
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
