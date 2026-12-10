# Current Mission (Open-GTR2)

_Last updated: 2026-12-10 11:08:50 -0500_

## Mission (active)
Deliver a Windows 10/11 x64 Open-GTR2 release that runs original GTR2 content (primary: `../isimotor/GTR2Steam`) via clean-room, evidence-backed behavior, with RF1 (`../isimotor/RF1Vanilla`) as regression canary.

This file is the **source of truth** for the current mission status and the detailed next-steps plan. `AGENTS.md` points here. Work the tasks in the phase order below (or by priority/dependency), keep each task's status and evidence current, and do not mark the mission complete until every acceptance gate is met or explicitly recorded as an external/manual blocker.

## How to use this document
- **Status legend:** `[ ]` pending, `[~]` in progress, `[x]` done/evidenced, `[!]` blocked (external/manual).
- **Priority:** `P0` release-blocking, `P1` high-value release quality, `P2` hardening/coverage/improvement.
- **Evidence convention:** keep commands and raw logs under `$HOME/tmp/opencode/evidence/`; use stable task-prefixed names (`h4_clickthrough.log`, `i8_msvc_version.log`, `j1_jobs8.log`, ...). Do not commit evidence logs or game assets.
- **Task closure:** a task is complete only when its acceptance line is met and its evidence path is recorded here.
- **Git:** commit meaningful file-changing increments locally in logical slices. Do **not** push unless the current user prompt explicitly asks. Never commit game assets, proprietary binaries, runtime state, or secrets.
- **No decision blocking:** when evidence supports a choice, make the smallest correct decision, record it here, and proceed.
- **This revision (2026-02-10 → 2026-12-10):** folds in a full investigation of remaining work (open tasks, concrete problems, improvement opportunities). Every finding below is verified against the tree at HEAD `1686c8b`; tasks carry the specifics needed to act without re-investigating.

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
3. **Windows release package:** `dist/*.zip` + checksums/manifest; runnable exe plus all required runtime files (DLLs, content packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini); no stale binaries, probe exes, or runtime state; no game assets; provenance matches the source actually built — including an **exe-embedded build commit for both toolchains**.
4. **Native Windows 10/11 GUI click-through:** main menu -> race session validated on a Windows host. If no host is available, record as an external/manual blocker with exact artifact, steps, and capture template.
5. **Documentation:** `docs/MISSION.md`, `CHANGES.md`, `README.md`, `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md`, `docs/WINDOWS_RELEASE.md`, `docs/PLAN.md`, and `knowledge/` match evidence/limits; `python3 scripts/check_docs.py --mode quick` and `--mode normal` pass.
6. **Reproducible pure-MSVC build:** a single clean scripted run produces the validated exe (not only a manual relink), with truthful toolchain/provenance metadata (embedded version/commit honored by the verifier).

### Acceptance-gate status (2026-12-10)
| Gate | Status | Remaining work |
|---|---|---|
| 1. RF1 smoke | **Met for tested binaries** | Re-confirm on the final rebuilt artifact + clean extract (K1). |
| 2. GTR2 smoke | **Met for tested binaries** | Re-confirm final artifact (K2); six missing track variants (K3); AI-lap assertion (K5). |
| 3. Windows package | **Structurally met; provenance mostly met** | MSVC exe carries no embedded build commit (I8); both zips behind HEAD — final rebuild (I9); final audit (L1). |
| 4. Native Windows GUI | **External blocker** | Wine-side click-through evidence first (H4), then N1 on a Windows host. |
| 5. Documentation | **Not met** | Stale/false claims tracked in M (DEPENDENCIES, WINDOWS_RELEASE, FEATURES, README, CHANGES, templates, knowledge). |
| 6. Reproducible MSVC build | **Functionally met; tooling cosmetic** | Real `--jobs`/`--nice`/`--ionice` (J1/J2), staging (J3), one-command release (J6), MSVC version embed (I8). |

## Current evidenced state (2026-12-10 11:08)
- **Repository:** `HEAD 1686c8b`, clean tree; pushed through `9b72d72`; **2 local commits unpushed** (`eae4971` push-count policy, `1686c8b` AGENTS trim). Push only on an explicit current-prompt request; the pre-push hook prints the commit count.
- **Engine/content:** RF1 quick + normal (`Toban_Long`, `TOBAN_Short`) PASS; GTR2 quick + normal 3/3 (`3Donington`, `3Barcelona`, `4Dubai`) PASS; all `crash-track=0`, `player-crash=0`, `nan-pose=0`. GTR2 Donington builds a non-degenerate HAT (29447 kept / 40458 triangles) after the no-TDF default-terrain fix.
- **MSVC build:** from-scratch run at `18bdd1e` PASS (`link_exit=0`, ~30 min serial); staged exe `dist/rfpc_msvc/rfpc.exe` 8,640,000 bytes (static CRT); log `$HOME/tmp/opencode/evidence/i3_msvc_build.log`.
- **Packages:** `dist/open-gtr2-win64-msvc.zip` (550 entries, `source_commit=18bdd1e`) and `dist/open-gtr2-win64.zip` (551 entries, `exe_build_commit=307a336`); both `sha256sum -c` OK and PASS `verify_release_artifact.sh --mode quick` (zig via `--allow-head-diff`). Both are **behind HEAD** (3 and 5 commits) — all commits since are docs/tooling only (zero `game/`/`platforms/` changes), but a release must be rebuilt from the final committed HEAD (I9). Both lack FFmpeg/Bink support.
- **Provenance:** `BUILD_INFO.txt` records full commit, branch, `dirty` (+ hash), exe SHA-256/size; a dirty tree is refused unless `--allow-dirty`. **Gap:** `build_pc_msvc_full.sh` never generates `orf_version.h`, so the MSVC exe embeds no `0.8.0 (<commit>)` string; its BUILD_INFO therefore has no `exe_version`/`exe_build_commit`, `exe_matches_head=true` is vacuous (the provenance script defaults to true when no commit is found), and `verify_release_artifact.sh` skips the exe-commit check when the field is empty (I8). The zig exe correctly embeds `0.8.0 (307a336)`.
- **GTR2 menu:** real menu definition loads whole (`layers 51 attrs 204 fonts 31`; raised from a fixed 16-layer cap) and UIData archives load (`archives 5 files 394`; RF1 `archives 6 files 629`). Menu renders populated art (47k/27k colours vs ~255 before). UI regression smoke `scripts/smoke_gtr2_ui_wine.sh` PASS quick + normal. First-profile flow: forced popup → Accept → `CONTROL_KEYS_SIMMAIN`; player list/LOAD/DELETE handled; `proftest=H3TEST` creates and deletes a profile.
- **Track coverage:** evidence covers 28 of 34 GTR2 track variants. Missing: `3Anderstorp`, `3Enna`, `3Monza`, `3Spa`, `4Zhuhai`, `GPHockenheim`. The `full` CASES list in `smoke_gtr2_wine.sh` already contains all 34 — K3 needs only a way to run the six without a full sweep (J4 `--tracks` filter), since K10 full sweeps require an explicit user request.
- **Tooling (verified findings):** `build_pc_msvc_full.sh` parses `--jobs/--nice/--ionice` but the compile loop is serial (`for src in ...`, line 523; zlib/lua loops lines 435/452) and no `nice`/`ionice` is ever applied (flags are log-only, line 98); no `--out` staging (manual `cp` from `$HOME/tmp/opencode/msvc-full-*`). Smoke scripts parse `--jobs` but run cases sequentially over a **shared** `RUN_DIR="$DIST_DIR/run"` (one `autotest.txt`/`log.txt` — parallel cases would clobber each other); `LOGDIR` is a hard assignment (rf1/gtr2 line 20, ui line 27 — no env override); rf1/gtr2 write Xvfb logs to `/tmp/agent-xvfb.log` (rf1:70, gtr2:86) and never trap-kill Xvfb (ui smoke uses `$LOGDIR` and traps its workdir). `shellcheck scripts/*.sh` (default severity): 21 findings (SC2155×6, SC2034×6, SC1007×5, SC2015×4, SC2046×3, SC2043×2, SC2086×1), zero at `-S error`; `bash -n` clean everywhere.
- **UI smoke coverage:** `--mode full` is currently **identical to normal** (same page list, ~10 of the menu's 51 layers); the race-entry path (Race Weekend → event/track/car → race) — exactly what gate 4 exercises — is not opened by any UI smoke. Caution: `g_auto.page`'s buffer is 512 chars; a much longer page list can overflow it.
- **Clean-extract verification:** `verify_release_artifact.sh --mode normal --root …` (extracts the zip and runs the Wine UI smoke on it) has **never been recorded** — all verify runs so far were `--mode quick`. K1/K2/L8 cover this.
- **Docs:** known false/stale claims enumerated in M2–M11 below (notably `DEPENDENCIES.md` still says "no build scripts yet", and `docs/WINDOWS_RELEASE.md` known-limits are pre-UI/pre-J5). `README.md~` exists (gitignored, untracked).
- **External blocker:** native Windows 10/11 GUI validation cannot be executed on this Linux host (N1).

## Problems and open items found (2026-12-10 investigation)
Each maps to task(s) below; kept here so future sessions do not re-derive them.
1. **MSVC provenance hole** — no embedded build commit → vacuous `exe_matches_head`, verifier skips the check → gate 3/6 half-met. → **I8**.
2. **Both zips behind HEAD** — verify FAILs without `--allow-head-diff`; release rule requires final committed source. → **I9**.
3. **Mission doc was stale** at investigation time (old HEAD, wrong exe size, "provenance not met" already fixed) → fixed by this rewrite; keep it current (**M1**).
4. **Tooling flags cosmetic** — MSVC `--jobs`/`--nice`/`--ionice`, smoke `--jobs` are logged but not applied; ~30 min serial builds. → **J1, J2, J4**.
5. **Smoke hygiene** — hardcoded `LOGDIR`, `/tmp` Xvfb logs, no Xvfb trap in rf1/gtr2, shared `run/` dir blocks parallelism. → **J4, J7**.
6. **No orchestrator / no staging** — releasing takes many manual commands; MSVC output is hand-copied. → **J3, J6**.
7. **Docs contain false/stale claims** (gate 5 blockers) — DEPENDENCIES scaffold claim; WINDOWS_RELEASE known-limits (UI flow, harness crash, binary/JCA wording vs CAPABILITIES' evidenced JCA support); FEATURES planned list; README status; missing CHANGES entries; `.github` rFactor wording + imported workflows referencing `tools/ci_pc.py`/`Open-rFactor.exe`. → **M2, M5–M10**.
8. **UI smoke thin** — full == normal; race-entry path never opened; H4 click-through not done. → **H4**.
9. **No clean-extract race/UI smoke recorded**; `carlog` exists in-engine (`game/race.c`, wired at `game/main.c:5768`) but no smoke parses it; six track variants unevidenced. → **K1, K2, K3, K5, L8**.
10. **`SPIRV.dll` discrepancy** — zig zip ships a 10 KB `SPIRV.dll`; no importer found in `rfpc.exe`, `glslang.dll`, or any `libSPIRV-Tools*.dll` string tables; MSVC zip omits it. → **L4**.
11. **Minor** — shellcheck findings (J9); `README.md~` clutter (M11); `VS2010_ROOT` default points at an odd `/<host>/...` path (J7); UI smoke `full` mode indistinguishable from `normal` (H4).

## Detailed task plan

### Workstream H — GTR2 UI correctness
- **H1 [x] P0 — Extend `mas_load()` for `GMOTORMAS10` type-0 archives.**
  - Done (commit `143c1d0`): type-0 loader (count at 16, directory at 24, data at `24 + count*0x100`, record offset/unpacked/stored at `+4/+8/+12`, name at `+16`, names lowered); raw members point into the archive blob (never freed); classic rFactor loader unchanged.
  - Evidence: GTR2 menu log `archives 5 files 394`; RF1 stays `archives 6 files 629`; RF1 + GTR2 quick smokes PASS.
- **H2 [x] P0 — Validate GTR2 menu art/assets under Wine after H1.**
  - Done: `layers 51 attrs 204 fonts 31` (16-layer cap raised to 64, commit `cc8cf02`); non-blank screenshots (47k/27k colours vs ~255).
  - Evidence: `evidence/gtr2_ui_menu_quick.png`, `gtr2_ui_menu_normal.png`, `gtr2_ui_*_keylines.txt`.
- **H3 [x] P0 — Map GTR2 first-start profile flow.**
  - Done: forced popup (`a9967c8`) → Accept → `CONTROL_KEYS_SIMMAIN`; `APP_UNIQUE_PLAYERLIST` + LOAD (`8fa2af6`); DELETE acts on current profile; `proftest=H3TEST` creates/deletes.
  - Evidence: `evidence/h3_proftest2.stdout` + run log.
- **H4 [ ] P1 — Validate menu navigation/click-through under Wine (extend to the race-entry path).**
  - Current: page-hold smoke opens ~10 pages with no `nav: no page`; a real player-style click-through is missing.
  - Do: use the in-engine navtest infrastructure (`NavStep` types `NT_KEY`/`NT_PRESS`/`NT_TAP`/`NT_OPEN`/`NT_ADJUST`, `k_scripts[]` in `game/main.c`) to script MAIN MENU → Race Weekend/event → track (`3Donington`) + car (`03004_GT_VIPER.car`) → enter race, pressing buttons/tapping points as a player would; screenshot each step (`menushots=`/`page=` words already exist); add a GTR2 nav script alongside `k_navtest`/`k_proftest`. Then extend `smoke_gtr2_ui_wine.sh --mode full` beyond `normal` (mind the 512-char `g_auto.page` buffer — batch pages or raise the buffer deliberately with a comment).
  - Acceptance: scripted click-through reaches a race session from the menu with per-step screenshots and no `nav: no page`/crash; `--mode full` exercises more than `normal`.
  - Evidence: `evidence/h4_clickthrough.log`, `evidence/h4_step_*.png`, updated UI smoke summaries.
  - Dependencies: H1–H3, H5.
- **H5 [x] P1 — Add GTR2 UI regression smoke.**
  - Done: `scripts/smoke_gtr2_ui_wine.sh --mode quick|normal|full [--dist] [--timeout] [--jobs] [--nice] [--ionice]`; private dist copy; fails on archive/layer/font/page/nav/screenshot regressions. Quick PASS (`archives=5 files=394 layers=51 fonts=31 colors=47457`); normal PASS (`colors=27488`).
  - Evidence: `evidence/h5_ui_smoke_quick3.txt`, `h5_ui_smoke_normal2.txt`.
- **H6 [ ] P2 — Decide Bink/FFmpeg policy.**
  - GTR2's main menu background is a BMP (`background30.bmp`), not Bink; Bink affects movies/Car Tool only. Expected smallest correct decision: **document "no Bink video"** (menu already complete without it) rather than bundle FFmpeg.
  - If bundling were chosen: license/NOTICE, runtime DLLs, package verification, smoke check. Otherwise state the limitation precisely in `CAPABILITIES.md`/`docs/WINDOWS_RELEASE.md`.
  - Acceptance: decision recorded here; package contents and docs agree.
  - Evidence: decision note in this doc + docs diff. (Feeds L2, M6, M8.)
- **H7 [ ] P2 — Harden menu asset decode.**
  - Exercise BMP/TGA decode paths used by GTR2 UIData, missing-texture fallbacks, font atlases, cursor assets; add targeted diagnostics only if failures are observed (recent H2/H4 logs show no decode errors — only normal `prof movie` decode-timing lines).
  - Acceptance: no decode errors in H4 logs; visible art and fonts; diagnostics added only if needed.
  - Evidence: `evidence/h7_assets.log`.

### Workstream I — Release provenance and artifact integrity
- **I1 [x] P0 — Truthful provenance generation.** Done (`970838b`): `scripts/release_provenance.sh` writes full commit/branch/describe/dirty(+hash)/mode/toolchain/host/builder/`exe_version`/`exe_build_commit`/`exe_matches_head`/`exe_sha256`/`exe_bytes`; zip hash lives in `dist/*.SHA256SUMS.txt`.
- **I2 [x] P0 — Dirty-tree release guard.** Done: package scripts refuse a dirty tree (exit 3) unless `--allow-dirty` (then `dirty=true` + status/content hash recorded).
- **I3 [x] P0 — Rebuild both artifacts from a clean committed HEAD (this cycle).** Done: zig at `307a336`, MSVC at `18bdd1e`; both packaged and verified. Its own note applies: after later H/J/I changes land, rebuild again — that rerun is tracked as **I9**.
- **I4 [x] P0 — `scripts/verify_release_artifact.sh`.** Done (`6ca495c`): checksums, contents, forbidden files, BUILD_INFO vs HEAD (`--allow-head-diff`), `dirty=false`, exe hash + embedded commit (currently skipped for MSVC — fixed by I8). `--mode normal` extracts and, with `--root`, runs the Wine UI smoke (never yet recorded — K1/K2/L8).
- **I5 [x] P1 — Clean MSVC staging.** Done: probe exes/old `run/` moved to `evidence/msvc_probes/`; staging keeps current exe + DLLs + `run/cache/spirv`.
- **I6 [ ] P1 — Manifest/checksum consistency.**
  - Cross-check: zip exe hash == staged exe hash == BUILD_INFO `exe_sha256`; clean-extract exe hash matches; record both zip hashes in this doc's evidence index and release notes (optionally add `MANIFEST.txt`; the zip listing + SHA256 already suffice if cross-checked).
  - Acceptance: hashes cross-check end-to-end for both packages.
  - Evidence: `evidence/i6_hashes.txt`. Dependencies: I9.
- **I7 [ ] P2 — Evaluate reproducible artifacts.**
  - Build zig twice (and MSVC twice if time permits) and compare exe/zip hashes; determine whether timestamps/paths/PE headers prevent bit-identical output; document exactly what differs and what is deterministic.
  - Acceptance: short reproducibility note with measured hashes.
  - Evidence: `evidence/i7_repro.txt`.
- **I8 [ ] P0 — Embed the build commit in the MSVC exe (close the provenance hole).**
  - Do: make `scripts/build_pc_msvc_full.sh` generate `orf_version.h` before compiling (same three defines `ORF_VERSION_NUMBER`/`TAG`/`TEXT` as `platforms/pc/cmake/version.cmake`, e.g. via `cmake -DREPO=… -DOUT=… -P version.cmake` or a direct `git rev-parse` write); add the gen dir to the include path so `plat_pc.c`'s `__has_include("orf_version.h")` picks it up; rebuild; repackage.
  - Acceptance: `strings dist/rfpc_msvc/rfpc.exe` shows `0.8.0 (<short-sha>)`; MSVC BUILD_INFO gains `exe_version`/`exe_build_commit`; `verify_release_artifact.sh --zip dist/open-gtr2-win64-msvc.zip` prints `exe was built from <sha>`; `exe_matches_head` is no longer vacuous.
  - Evidence: `evidence/i8_msvc_version.log`, updated BUILD_INFO + verify output. Dependencies: J1 (do before the final rebuild to avoid building twice).
- **I9 [ ] P0 — Final rebuild of both artifacts from the final clean HEAD.**
  - After all code/tooling tasks land (I8, J1–J4, J6, H4 if it touches `game/`): clean HEAD → zig build (`scripts/build_pc_linux.sh`) → MSVC build (`scripts/build_pc_msvc_full.sh`, now with `--out` staging) → package both → checksums → `verify_release_artifact.sh --mode quick` for both **without** `--allow-head-diff`.
  - Acceptance: both zips' BUILD_INFO commit == final HEAD, `dirty=false`, exe-embedded commits present for both toolchains, checksums verify.
  - Evidence: `evidence/i9_final_build.log`, `dist/*.SHA256SUMS.txt`.

### Workstream J — Build/smoke tooling hardening
- **J1 [ ] P0 — Make MSVC `--jobs` real.**
  - Replace the serial compile loop (`scripts/build_pc_msvc_full.sh` line 523 `for src in "${GAME_SRCS[@]}" …`; zlib loop line 435; lua loop line 452) with a bounded job pool (`xargs -P` or an explicit worker queue); keep per-object logs and deterministic summary ordering; propagate failures immediately (fail fast, drain, report).
  - Acceptance: `--jobs=1` and `--jobs=8` both build 185/185 and link; `--jobs=8` wall time <= `--jobs=1` (target: ~30 min → well under 10 min at 4–8 jobs); no interleaved corruption in the main log.
  - Evidence: `evidence/j1_jobs1.log`, `evidence/j1_jobs8.log` (wall times compared). Dependencies: none (do before I9).
- **J2 [ ] P0 — Honor `--nice` and `--ionice`.**
  - Currently log-only (line 98). Wrap compiler/linker/package child processes with `nice -n "$NICE"` and `ionice -c3 -n "$IONICE"` where supported; detect and report unsupported platforms; verify child priority observable (e.g. `/proc/<pid>/stat` nice value or `ps -o ni`).
  - Acceptance: child process priority observable; build still passes.
  - Evidence: `evidence/j2_priority.txt`. Dependencies: J1 (same edit area).
- **J3 [ ] P1 — Add automatic staging/`--out`.**
  - `build_pc_msvc_full.sh --out dist/rfpc_msvc` copies the final exe + runtime DLLs from the timestamped build dir, cleans stale probe/runtime files (never `run/` state beyond `run/cache/spirv`), and leaves a runnable dist without manual `cp`.
  - Acceptance: one command produces a stage that passes `smoke_* --dist dist/rfpc_msvc`; no manual copy.
  - Evidence: `evidence/j3_stage.log`. Dependencies: J1.
- **J4 [ ] P1 — Fix smoke parallelism, filters, and log placement.**
  - (a) Give each case its own `run`/`portdir` (today all cases share `RUN_DIR="$DIST_DIR/run"` — `smoke_gtr2_wine.sh:74` — so parallel cases would clobber `autotest.txt`/`log.txt`), then actually run cases concurrently under `--jobs`; or, if concurrency proves unstable under Wine, remove the dead `--jobs` flag and document serial-only. (b) Make `LOGDIR` an env-overridable default (`${LOGDIR:-…}`) in all three smoke scripts (hardcoded at rf1/gtr2:20, ui:27). (c) Move Xvfb logs from `/tmp/agent-xvfb.log` (rf1:70, gtr2:86) into `$LOGDIR`, and trap-kill Xvfb on exit in rf1/gtr2 (ui already traps its workdir). (d) Add a `--tracks NAME,…` (or `--cases`) filter so K3 can run specific variants without a full sweep.
  - Acceptance: `--jobs=3` produces the same results as serial (or flag removed); no `/tmp` log; no orphan Xvfb; `--tracks 3Anderstorp,…` runs only those cases.
  - Evidence: `evidence/j4_smoke_parallel.txt`, `evidence/j4_tracks_filter.txt`.
- **J5 [x] P1 — Fix `tools/simtest/build.sh`.** Done (`4045a5e`): failure propagates (no `| grep …; true` masking); zig/clang 21.1.0 `mbody.c` frontend crash (exit 139) detected → host `cc` fallback with `-lm`; `--cc`/`SIMTEST_CC` override; default `zig cc` (PATH) else `python3 -m ziglang cc`. Evidence: `evidence/j5_simtest.log`; `build/simtest_zig.exe`, `build/simtest_gcc.exe` (1,318,280 bytes).
- **J6 [ ] P1 — Add `scripts/make_release.sh` orchestrator.**
  - Chain: dirty guard → zig build → MSVC build → stage both → package both → verify both → print hashes. Support `--mode quick|normal|full`, `--jobs`, `--nice`, `--ionice`, `--skip-build` (quick path: re-stage/package/verify existing exes only), `--out-name`.
  - Acceptance: one command from a clean tree produces both verified zips; `--mode quick --skip-build` <=60 s; full build benchmark recorded.
  - Evidence: `evidence/j6_make_release.log`. Dependencies: J3, I8, I4.
- **J7 [ ] P2 — Audit hardcoded dependency paths.**
  - Document/override `VS2010_ROOT` (default is an odd machine path `/<host>/home/<account>/…`), `SDK7_X64_LIBS`, `MSVC14_ROOT`, `WINE`, `WINEPREFIX`, `LOGDIR` (smoke scripts hardcode it), and SDL3/glslang sources; ensure `--help` and `DEPENDENCIES.md` list overrides and fallbacks; consider deprecating the older `scripts/build_pc_msvc.sh` probe in favor of `build_pc_msvc_full.sh` (or document why both exist); no new machine-specific defaults.
  - Acceptance: overrides work from a different path; docs match scripts.
  - Evidence: `evidence/j7_paths.txt`.
- **J8 [ ] P2 — Benchmark matrix.**
  - Wall time, peak RSS, CPU, and relevant IO for build/package/smoke at `--jobs` 1/4/8 (J1 makes this meaningful); record in the evidence index; summarize user-relevant numbers in `CAPABILITIES.md`.
  - Acceptance: measured table; no disproportionate logging overhead.
  - Evidence: `evidence/j8_bench.txt`. Dependencies: J1.
- **J9 [ ] P2 — Shell/tooling hygiene.**
  - Baseline recorded: `shellcheck` default severity has 21 findings (SC2155×6, SC2034×6, SC1007×5, SC2015×4, SC2046×3, SC2043×2, SC2086×1), zero at `-S error`; `bash -n` clean. Do: fix or consciously document each finding in scripts touched by J1–J6/J4; quote paths; trap cleanup (Xvfb — J4c); verify `--help`/unknown-arg handling on all release scripts.
  - Acceptance: touched scripts shellcheck-clean at default severity or findings documented; scripts fail clearly on bad args.
  - Evidence: `evidence/j9_lint.txt`.

### Workstream K — Verification breadth and correctness
- **K1 [ ] P0 — Final RF1 canary on rebuilt artifact + clean extract.**
  - `smoke_rf1_wine.sh --mode quick` and `--mode normal` against the final MSVC zip's clean extract (and one zig quick regression); assert `Race begins`, `perf drive`, `crash-track=0`, `nan-pose=0`.
  - Acceptance: all PASS; evidence recorded.
  - Evidence: `evidence/k1_rf1_quick.txt`, `evidence/k1_rf1_normal.txt`. Dependencies: I9.
- **K2 [ ] P0 — Final GTR2 smoke on rebuilt artifact + clean extract.**
  - Quick + normal (3 representative tracks) against the final MSVC clean extract; same criteria plus no player crash-track loop; UI smoke (H5) on the extract.
  - Acceptance: all PASS; evidence recorded.
  - Evidence: `evidence/k2_gtr2_quick.txt`, `evidence/k2_gtr2_normal.txt`. Dependencies: I9, H5.
- **K3 [ ] P1 — Cover the six missing track variants.**
  - Using J4's `--tracks` filter (the `full` CASES list already contains all 34): run `3Anderstorp`, `3Enna`, `3Monza`, `3Spa`, `4Zhuhai`, `GPHockenheim` with the Viper (+ one representative car each if cheap); record per-track results; update the coverage matrix in this doc and `docs/PLAN.md`.
  - Acceptance: 34/34 variants evidenced or a specific failure documented; no player crash-track/NaN regressions. (Do **not** run the full `--mode full` sweep — K10 requires an explicit user request.)
  - Evidence: `evidence/k3_missing_tracks/`. Dependencies: J4.
- **K4 [ ] P1 — Broaden car-class coverage.**
  - Sample 8–10 cars across GT/G2/NGT/NG3/G3 classes on representative tracks; verify vehicle load, graphics fallback, race start, drive.
  - Acceptance: matrix of car class × track result; no new crash/NaN.
  - Evidence: `evidence/k4_cars/`.
- **K5 [ ] P1 — Formal AI lap/progress assertion.**
  - The `carlog` autotest word already exists (`game/race.c:2584`, wired at `game/main.c:5768`, logs `carlog: … lap N`); add a parser/assertion to the GTR2/RF1 smoke summaries that at least one player and one AI lap counter advances over a defined window, in addition to `perf drive` frames; include a negative test (cars stationary → assertion fails).
  - Acceptance: assertion PASS on representative races; fails when cars are stationary.
  - Evidence: `evidence/k5_carlog.txt`. Dependencies: J4 (summary plumbing).
- **K6 [ ] P2 — Performance regression check.** Extract fps/frame-time from normal smoke logs; compare MSVC vs zig and across tracks; loose threshold for release notes, not a hard gate. Evidence: `evidence/k6_perf.txt`.
- **K7 [ ] P2 — Cache/HAT determinism.** Delete `run/cache/ground`, rerun GTR2 Donington; HAT rebuild non-degenerate (29447/40458), cache key changes with terrain data, no stale reuse. Evidence: `evidence/k7_hat.txt`.
- **K8 [ ] P2 — Error-path tests.** Missing TDF, missing texture, missing/corrupt MAS, missing track/vehicle, no-profile cases: graceful logs/messages, no crash or infinite loop. Evidence: `evidence/k8_errors/`.
- **K9 [ ] P2 — Sanitizer/UB pass where feasible.** Run host-buildable units/harness under ASan/UBSan if the platform layer permits; otherwise document why not and retain targeted assertions. Evidence: `evidence/k9_sanitize.txt`.
- **K10 [ ] P2 — Full 34-track sweep (explicit request only).** Run `smoke_gtr2_wine.sh --mode full` only when the user explicitly asks; otherwise keep normal coverage and state the limit. Evidence: `evidence/k10_full/`.

### Workstream L — Packaging and runtime completeness
- **L1 [ ] P0 — Final package content audit.** Both zips: exe + required DLLs, content packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini, generic SPIR-V cache; no `run/` state, probe exes, game assets, or secrets; manifest inspected. Acceptance: `verify_release_artifact.sh` PASS (quick + normal-with-root); manifest reviewed. Evidence: `evidence/l1_package_audit.txt`. Dependencies: I9, I4.
- **L2 [ ] P1 — FFmpeg/Bink decision and docs.** = H6's outcome: package and `CAPABILITIES.md`/`docs/WINDOWS_RELEASE.md` state exactly what video support exists (expected: none — BMP menu background). Acceptance: no claim of Bink/menu video support unless bundled and tested. Evidence: docs + H6 decision note.
- **L3 [ ] P1 — Clarify the shader stack label.** Add "glslang/SPIRV-Tools DLLs are zig-built and dynamically loaded" to BUILD_INFO's `toolchain=` line and `CAPABILITIES.md` (builder already `linux-cross-msvc-probe`); either build them with MSVC or record the mixed stack explicitly — no misleading "fully MSVC" claim. Acceptance: docs and BUILD_INFO agree. Evidence: `evidence/l3_shader_stack.txt`. Dependencies: I9 (repackage).
- **L4 [ ] P2 — Resolve the `SPIRV.dll` discrepancy.** Verified: zig zip ships a 10 KB `SPIRV.dll`; **no importer found** in `rfpc.exe`, `glslang.dll`, `libSPIRV-Tools{,-shared,-opt}.dll` string tables; MSVC zip omits it. Decide: remove from the zig package (preferred if a runtime-loaded path can be ruled out by a quick `--loglevel 2` run with it absent) or include consistently in both. Acceptance: package diff intentional; no missing-dependency failure. Evidence: `evidence/l4_spirv.txt`.
- **L5 [ ] P2 — Runtime prerequisites and portability.** Document Vulkan-capable driver, SDL3, static CRT, Wine vs native Windows, shader-cache behavior; test a clean extract on a path with spaces/non-ASCII if feasible. Acceptance: `docs/WINDOWS_RELEASE.md` complete (M8); clean-extract test PASS. Evidence: `evidence/l5_runtime.txt`.
- **L6 [ ] P2 — License/NOTICE audit.** Recheck bundled DLL licenses (SDL3, glslang, SPIRV-Tools, libstdc++/libgcc/libwinpthread; FFmpeg only if H6 bundles it); NOTICE/README cover them. Acceptance: no missing attribution. Evidence: `evidence/l6_licenses.txt`.
- **L7 [ ] P2 — Zip structure/size review.** Single top-level folder, sane compression, no duplicate entries, expected entry counts (551/550 today), size documented. Acceptance: zip listing clean; size recorded. Evidence: `evidence/l7_zip.txt`.
- **L8 [ ] P2 — Final clean-extract run.** Extract both zips into fresh dirs; run quick smokes (and `verify --mode normal --root`); no dependency on the build tree or `dist/rfpc_msvc` state. Acceptance: both clean extracts PASS. Evidence: `evidence/l8_clean_extract.txt`. Dependencies: I9, K1, K2.

### Workstream M — Documentation and knowledge
- **M1 [~] P0 — Keep this mission doc current.** This rewrite (2026-12-10) replaces the stale evidenced state with verified findings and adds I8/I9 plus investigation-mapped tasks; update status/evidence as tasks complete. Acceptance: no completed task remains `[ ]`; no stale blocker remains; state matches HEAD.
- **M2 [ ] P0 — Update `README.md` status.** The two unchecked items are effectively done (writable test copies exist under `$HOME/tmp/opencode/game-installs/`; first GTR2 deltas are implemented and evidenced) — check or reword them; ensure the intro (updated in `307a336`) still matches; keep unsupported/partial items explicit. Acceptance: README matches this doc and evidenced artifacts.
- **M3 [x] P0 — `AGENTS.md` points at the current mission doc.** Done; re-confirmed in this cycle (session-start pointer, execution protocol, <=8 KiB).
- **M4 [ ] P1 — Reconcile `docs/PLAN.md`.** The false auto-start and "all 34 swept" claims were already corrected (`307a336`); finish by linking coverage statements to this doc's evidence and marking historical phases. Acceptance: statements match evidence; historical phases clearly marked.
- **M5 [ ] P1 — Update `CHANGES.md`.** Add newest-first timestamped entries for: truthful provenance + dirty guard + verifier (`970838b`, `6ca495c`), simtest build fix (`4045a5e`), the final rebuild/verification (I9), and any user-visible H4/J outcomes; explicitly correct stale claims (e.g. old marker-binary notes) rather than silently editing history. Omit pure doc housekeeping. Acceptance: release-note-ready, timestamped, accurate, newest-first.
- **M6 [ ] P1 — Update `FEATURES.md` and `CAPABILITIES.md`.** Reflect: GTR2 menus/profile flow now load (implemented), package variants, static CRT, Wine-validated limits, no FFmpeg/Bink (H6), native GUI unvalidated, mixed shader stack (L3); fix the partially stale "Planned/remaining" list (UI flow is no longer `--list`-only); keep implemented/experimental/partial/unsupported/planned distinctions. Acceptance: no unverified support claims.
- **M7 [ ] P1 — Update `DEPENDENCIES.md`.** **False claims to remove:** "This repo is currently a documentation/bootstrap scaffold (no build scripts yet)" and "Required for future PC engine builds … not yet wired here". Document zig/cmake/ninja/Vulkan headers, MSVC 14.52 + VS2010/SDK7.1 headers/libs under Wine (with J7's env overrides), SDL3, Wine prefix, Xvfb, ImageMagick `import` (UI smoke), optional host gcc for simtest; list versions/acquisition paths. Acceptance: a fresh user can identify required vs optional dependencies; no scaffold claims remain.
- **M8 [ ] P1 — Update `docs/WINDOWS_RELEASE.md`.** Known-limits fixes: (a) "No original GTR2 UI/rFm flow … use `--list`" — superseded: GTR2 menus + profile flow load (H1–H3), race entry via menu still being proven (H4); (b) "physics harness build currently hits a zig/clang crash" — superseded: fixed with host-cc fallback (J5); (c) "binary/JCA-encrypted TRK not implemented" — reconcile with `CAPABILITIES.md`'s evidenced JCA support: JCA decryption works (Race 07 sample), the accurate limit is "no GTR2Steam binary-TRK sample found; text `.trk` is the GTR2Steam path". Also: include both artifacts, exact build/package/verify commands (`make_release.sh` once J6 lands), known limits (FFmpeg/Bink per H6, shader stack per L3, native GUI unvalidated), and keep the native validation template (N3). Acceptance: paths/commands/artifacts/limits match the final release.
- **M9 [ ] P1 — Knowledge maintenance.** Add/refresh topics: `gtr2-mas-gmotormas10.md` (offsets, raw/zlib, menu loading), `gtr2-menu-profile-flow.md` (pages, first start, navtest/proftest), `release-provenance-tooling.md` (BUILD_INFO, verifier, orchestrator). Update `knowledge/INDEX.md`, `SUMMARY.md`, `SOURCES.md`, `CHANGELOG.md`; keep indexes <=16 KiB. Acceptance: discoverable, exact source/evidence references.
- **M10 [ ] P2 — `.github` audit.** Issue templates: replace Open-rFactor/rFactor 1 wording with Open-GTR2/GTR2 (or make generic); keep config/funding untouched. **Also audit the imported workflows** (`build-check.yml`, `build-pc.yml`): they reference `tools/ci_pc.py`, `platforms/pc/build_pc.ps1` and `Open-rFactor.exe` and trigger on PR paths — verify they still apply to this repo and fix, disable, or document them. Acceptance: no stale project references; workflows either work or are explicitly marked/disabled.
- **M11 [ ] P2 — Repository housekeeping.** Remove `README.md~` (exists, gitignored/untracked); verify `.gitignore` covers build outputs/runtime state (it already ignores `dist/`, `build/`, `run/`, `*.exe`, `*.dll`, `*~`, game-asset extensions); ensure no game assets or secrets are tracked (818 tracked files, current scan clean). Acceptance: clean `git status`; no backup clutter; no tracked binaries/assets.
- **M12 [ ] P0 — Doc checks.** `python3 scripts/check_docs.py --mode quick` after edits and `--mode normal` after the doc workstream (`--mode full` once at closeout for knowledge-index freshness); fix links/consistency errors. Acceptance: all modes `status=OK`; record elapsed/max RSS.

### Workstream N — External/manual Windows validation (cannot execute here)
- **N1 [!] P0 — Native Windows 10/11 GUI click-through.** Artifact: final `dist/open-gtr2-win64-msvc.zip` (SHA256 verified); extract; run `rfpc.exe`; select the original GTR2 install (read-only); navigate MAIN MENU → Race Weekend/event → `3Donington` + `03004_GT_VIPER.car` → enter race; confirm no crash/relocation loop; capture screenshots/video + `run/log.txt`. Acceptance: GUI validated or exact failure recorded. Evidence: external capture bundle referenced here. Dependencies: H4 (Wine-side script informs the manual steps), I9.
- **N2 [!] P2 — Optional native Windows build path A.** Validate `platforms/pc/build_pc.ps1` / `docs/OPEN_RFACTOR.md` on a Windows host; record gaps. Acceptance: native build works or exact blockers documented.
- **N3 [ ] P1 — Windows validation record template.** The template already exists in `docs/WINDOWS_RELEASE.md` ("Native Windows 10/11 GUI validation record"); wire it up: reference it from this doc's N1 and ensure it has all fields (date, host, OS build, GPU/driver, Vulkan version, artifact SHA256, steps, result, log/screenshot paths). Acceptance: template present, complete, referenced by N1.
- **N4 [ ] P2 — PowerShell smoke companion.** Small `scripts/smoke_windows.ps1` for native runs if a Windows host becomes available; optional, no hardcoded paths. Evidence: `evidence/n4_windows_smoke.txt`.

### Workstream O — Closeout
- **O1 [ ] P0 — Gate audit.** Re-read all six gates; attach exact evidence for each; mark external/manual blockers explicitly; do not claim completion with an unmet gate. Acceptance: gate table all `Met` or `External blocker`; no ambiguity. Evidence: this doc's gate table + `evidence/o1_gate_audit.txt`. Dependencies: all P0 tasks.
- **O2 [ ] P0 — Final commit slices and audit.** Commit code, tooling, docs, knowledge in auditable slices; ensure `.githooks` quick checks pass; push only if the current prompt requests it (2+ commits currently unpushed). Acceptance: clean tree; logical history; no secrets/assets.
- **O3 [ ] P0 — Final evidence/report.** Summarize artifact hashes, smoke results, coverage, known limits, external blockers; update `CHANGES.md`/release notes; provide the user a concise final report. Acceptance: report references real paths/hashes; no unsupported claims.
- **O4 [ ] P1 — Secrets/assets/ignore audit.** Scan tracked files and zips for `player_key.txt`, `dht_nodes.txt`, `servers_seen.txt`, game assets, proprietary binaries, credentials (baseline scan of 818 tracked files is clean; re-run at closeout). Acceptance: clean scan; `.gitignore` updated if needed.
- **O5 [ ] P1 — Final hash/archive record.** Record final zip SHA256 values and sizes in this doc's evidence index; keep build logs. Acceptance: hashes match `sha256sum -c`.
- **O6 [ ] P2 — Post-mission backlog.** Capture deferred items: full 34-track sweep (K10), FFmpeg/Bink bundling (if H6 declines), literal all-MSVC shader stack, native Windows build (N2), performance tuning, broader car classes, sanitizer coverage. Acceptance: explicit deferred list; no silent scope loss.

## Completed workstreams A–G (history)
These were completed before the previous rewrite; they remain the audit trail for the current state.

| Workstream | Outcome | Key evidence |
|---|---|---|
| A — Code correctness & cleanup | Reverted unjustified `bake_profile()` gating; gated CrashRecovery diagnostics behind `PORT_CRASH_DEBUG`; corrected `track_nearest_wp()` NaN comparison; fixed GTR2 no-TDF ground; invalidated stale HAT cache. | `bf5f19f`, `2201324`, `cf528b4`; smoke logs. |
| B — Reproducible pure-MSVC build | Two clean from-scratch builds: 185/185 objects, link exit 0, ~316 s at 4 jobs; static CRT; no `MSVCR100.dll`. | `evidence/msvc_full_normal_20261209-204228.log`, `dist/rfpc_msvc/rfpc.exe`. |
| C — Packaging | `scripts/package_msvc_release.sh`; complete package contents; 550 entries; checksums; clean-extract run PASS; import audit system DLLs + SDL3 only. | `dist/open-gtr2-win64-msvc.zip`, `.SHA256SUMS.txt`. |
| D — Smoke tooling/breadth | `--dist` overrides; stronger pass criteria; GTR2 normal 3/3, RF1 normal 2/2; zig quick regression; HAT cache fix verified. | `evidence/msvc_normal_smokes.out`, `evidence/*_smoke_*summary*.txt`. |
| E — Documentation/knowledge | Updated CHANGES/README/CAPABILITIES/WINDOWS_RELEASE/DEPENDENCIES/FEATURES and knowledge topics; `check_docs` quick/normal PASS. | `git log`; `knowledge/topics/gtr2-ground-hat.md`, `knowledge/topics/msvc-probe-build.md`. |
| F — Git hygiene | 11 local commits, no push: `e5e3216`…`73209ec`; tree clean. | `git log --oneline`. |
| G — External/manual | Native Windows GUI validation remains blocked; steps/template recorded. | `docs/MISSION.md`, `docs/WINDOWS_RELEASE.md`. |

## Execution phases (recommended order and dependencies)
1. **Phase 1 — integrity quick wins (P0):** I8 (MSVC version embed), H6 decision (document-no-Bink), M1 (this doc — done), quick doc-truth fixes that unblock M (M7/M8 drafting can start here).
2. **Phase 2 — tooling (P0/P1):** J1 + J2 (real jobs/nice, same edit) → J3 staging → J4 smoke hygiene + `--tracks` → J6 orchestrator → J7 paths → J9 lint of touched scripts. (J8 benchmarks ride along with J1.)
3. **Phase 3 — UI evidence (P1):** H4 click-through (navtest script + screenshots + UI-smoke `full` extension) → H7 decode check.
4. **Phase 4 — final rebuild + verification (P0):** I9 rebuild both from clean HEAD → package → verify (quick for both; then `--mode normal --root` to record clean-extract UI smoke) → K1/K2 race smokes on clean extracts → K3 six tracks (via J4 filter) → K5 carlog assertion → I6 hash cross-check → L1/L3/L4 audit → L8 clean-extract runs. (K4/K7/K8 slot in here as time allows.)
5. **Phase 5 — docs/knowledge (P0/P1):** M2, M4, M5, M6, M7, M8, M9, M10, M11 → M12 checks (quick/normal; full at closeout); N3 template wiring.
6. **Phase 6 — closeout (P0):** O1 gate audit → O2 commit slices → O5 hashes → O3 final report → O4 secrets re-scan → push only on explicit request → O6 backlog recorded.
7. **External (any time a Windows host exists):** N1 (after Phase 4), N2, N4.
8. **Deferred (P2, only on explicit request or post-mission):** K6, K9, K10, L5–L7 (unless quick), I7.

Do not run the final rebuild (I9) from a dirty tree. Interim test builds are fine, but final artifacts must come from the committed source and carry matching provenance — including the exe-embedded commit for **both** toolchains (I8).

## Evidence index (key current paths)
- MSVC clean build log: `$HOME/tmp/opencode/evidence/i3_msvc_build.log` (run at `18bdd1e`, `link_exit=0`)
- MSVC final exe: `dist/rfpc_msvc/rfpc.exe` (8,640,000 bytes)
- MSVC package: `dist/open-gtr2-win64-msvc.zip` + `dist/open-gtr2-win64-msvc.SHA256SUMS.txt` (550 entries, `source_commit=18bdd1e`)
- Zig package: `dist/open-gtr2-win64.zip` + `dist/open-gtr2-win64.SHA256SUMS.txt` (551 entries, `exe_build_commit=307a336`)
- Zig build log: `$HOME/tmp/opencode/evidence/i3_zig_build.log`
- GTR2/RF1 smoke summaries: `$HOME/tmp/opencode/evidence/{gtr2,rf1}_smoke_{quick,normal}_summary.txt`
- UI smoke: `$HOME/tmp/opencode/evidence/h5_ui_smoke_quick3.txt`, `h5_ui_smoke_normal2.txt`, `gtr2_ui_menu_{quick,normal}.png`
- Profile flow: `$HOME/tmp/opencode/evidence/h3_proftest2.stdout`
- MSVC probe archive: `$HOME/tmp/opencode/evidence/msvc_probes/` (old `rfpc_fix*.exe`, old `run/`)
- GTR2 menu definition (read-only): `$HOME/tmp/opencode/game-installs/GTR2Steam/UIData/gtr2ui.mnu`
- Donington HAT evidence: `$HOME/tmp/opencode/evidence/hat_build_dbg.txt`
- Simtest build: `$HOME/tmp/opencode/evidence/j5_simtest.log`; `build/simtest_{zig,gcc}.exe`

Planned evidence paths use the task prefix convention above; add the actual path to each task when it completes.

## Active blockers and risks
- **External/manual:** native Windows 10/11 GUI click-through (N1) and optional native build (N2); no Windows host here. N3's template exists in `docs/WINDOWS_RELEASE.md`.
- **Internal, release-blocking:** MSVC embedded-commit gap (I8), final rebuild from final HEAD (I9), tooling flags cosmetic (J1/J2/J4), click-through (H4), final package audit (L1), docs truth (M2/M5–M11).
- **Technical risks:**
  - `mas_load()` raw-member ownership: avoid freeing pointers into the archive blob; regression-test RF1 classic MAS.
  - UI smoke page lists must respect the 512-char `g_auto.page` buffer when H4 extends `--mode full`.
  - Wine parallelism (J4a) may be unstable — if so, remove the dead `--jobs` flag rather than fake it.
  - "Pure MSVC" is only true for the C engine; glslang/SPIRV DLLs are zig-built (L3) — document, or plan an MSVC shader-stack build.
  - FFmpeg/Bink absent; GTR2 menu art is BMP — expected documented limitation, not a menu blocker (H6).
  - Build tooling depends on machine-local VS2010/SDK7.1/Wine paths (`VS2010_ROOT` default is an odd machine path — J7); document overrides and keep defaults honest.
  - Full 34-track sweep is not automatic; only normal coverage (plus K3's six) unless the user explicitly requests full (K10).
- **Scope discipline:** do not mark the mission complete while any gate is unmet; do not push without an explicit current-prompt request; do not commit game assets, runtime state, or secrets.

## Definition of done (closeout checklist)
- [ ] Gate 1: final RF1 clean-extract quick+normal PASS (K1).
- [ ] Gate 2: final GTR2 clean-extract quick+normal PASS (K2); six missing tracks evidenced (K3); AI-lap assertion recorded (K5).
- [ ] Gate 3: both final zips checksum-verified, content-audited (L1), provenance matches clean HEAD **with exe-embedded commits for both toolchains** (I8, I9); hashes cross-checked (I6).
- [ ] Gate 4: native Windows GUI validated or formally recorded as the sole external blocker with template/evidence (N1/N3); Wine-side click-through evidenced (H4).
- [ ] Gate 5: all listed docs/knowledge accurate (M2, M4–M11); `check_docs --mode quick`, `normal`, and `full` PASS (M12).
- [ ] Gate 6: one-command clean MSVC build reproduces the validated exe (I9/J6); `--jobs`/`--nice`/`--ionice` honored (J1/J2); staged output (J3).
- [ ] Working tree clean; logical local commits; push only if explicitly requested (2+ commits currently unpushed).
- [ ] Final report includes artifact hashes, smoke/coverage results, known limits, and remaining external blocker (O3).
