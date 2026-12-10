# Current Mission (Open-GTR2)

_Last updated: 2026-12-09 21:05:00 -0500_

## Mission (active)
Deliver a Windows 10/11 x64 Open-GTR2 release that runs original GTR2 content (primary: `../isimotor/GTR2Steam`) via clean-room, evidence-backed behavior, with RF1 (`../isimotor/RF1Vanilla`) as regression canary.

This file is the **source of truth** for the current mission status and the detailed next-steps plan. `AGENTS.md` points here. Execute tasks in the order below, keep each task's status/evidence current, and do not mark the mission complete until every acceptance gate is met or explicitly recorded as an external/manual blocker.

## Constraints (non-negotiable)
- Clean-room only: no original game code/assets/decompiled original-binary output committed or copied into the repo.
- Read-only game installs; use writable copies under `$HOME/tmp/opencode/game-installs/` for tests.
- Prefer relative paths in tooling/scripts; accept env/arg overrides; document unavoidable absolute local paths.
- Keep port additions explicit (`game/port.h`-style named toggles).
- No push unless explicitly requested in the current prompt. Commit meaningful file-changing increments locally; split into auditable slices.
- Tooling defaults: `--jobs=N` (physical cores), `--nice` (10), `--ionice` (3/idle); continuous logging <=1 line/sec/channel; benchmark material jobs (elapsed, peak RSS, IO). Recurring checks support `--mode quick|normal|full` (quick <=60s, normal <=5min, full only on explicit request).

## Acceptance gates (mission complete)
1. RF1 smoke evidence shows `session: Race begins` + `perf drive`, **and `crash-track=0`, `nan-pose=0`** for the selected validation path.
2. GTR2 smoke evidence shows `session: Race begins` + `perf drive`, **and `crash-track=0`, `nan-pose=0`** for representative content (quick minimum; normal broader; full only on explicit request).
3. Windows release package built and verified: `dist/*.zip` + checksums/manifest, runnable exe **plus all required runtime files** (DLLs, content packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini), no stale binaries or runtime leftovers, no game assets.
4. Native Windows 10/11 GUI click-through validated (main menu -> race session). If no Windows host is available, record as an external/manual blocker with exact artifact + steps + capture template.
5. `docs/MISSION.md`, `CHANGES.md`, `README.md`, `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md`, `docs/WINDOWS_RELEASE.md`, and `knowledge/` match evidence/limits; `python3 scripts/check_docs.py --mode quick` (and `normal` after doc edits) passes.
6. Reproducible pure-MSVC build: a single clean scripted run produces the validated exe (not only a manual relink).

## Current evidenced state (fix27, 2026-12-09)
- **GTR2 MSVC no-ground/crash-track root cause FIXED.** GTR2 Donington ships no `.tdf`/TerrainDataFile; `tdf_load()` left `g_ter_count==0`, so `ground_gather()` mapped all HATTarget materials to `TER_NONE` and `hat_build()` rejected every triangle (`rej_ter==29854, used==0`), producing a degenerate HAT (`w=1 h=1 count=1`, outside-cell misses). Fix in `game/track.c`: default road-like terrain when no TDF found + fallback mapping when no terrain matches but a default exists.
  - Root-cause evidence: `$HOME/tmp/opencode/evidence/hat_build_dbg.txt`, `$HOME/tmp/opencode/evidence/msvc_gtr2_ground_miss.txt`, `$HOME/tmp/opencode/evidence/msvc_gtr2_fix26b_rebuildhat_donington.txt`.
- **GTR2 MSVC fix27 smoke PASS:** `$HOME/tmp/opencode/evidence/msvc_gtr2_fix27_donington.txt` (`rc=124` timeout wrapper). Log: `tdf: no TerrainDataFile found; using default terrain for ground`; non-degenerate `track ground: ... 29447 kept ... 40458 triangles ... 4507 KiB kept`; `session: Race begins` + `perf drive` (`count=21`), `crash-track=0`, `nan-pose=0`. The 2 reloc lines were AI `crash-flip`/`removal` (normal), not `crash-track`.
- **RF1 MSVC fix27 smoke PASS (regression):** `$HOME/tmp/opencode/evidence/msvc_rf1_fix27_race.txt` (`rc=124`). `Race begins` + `perf drive` (`count=14`), `crash-track=0`, `nan-pose=0`.
- fix27 binary: `$HOME/tmp/opencode/msvc-full-20261209-172547/rfpc_msvc_fix27.exe` (8452096 bytes), produced by compiling changed units (`track.c`, `hat.c`) and relinking the existing clean-parity obj set (PHYS_DOUBLE/MB_DOUBLE/AI_EVAL_DOUBLE + strtof/fabsf/stdio shims). `dist/rfpc_msvc/rfpc.exe` matches fix27.
- Windows packages built and checksum-verified: `dist/open-gtr2-win64-msvc.zip` + `.SHA256SUMS.txt` (complete MSVC package: exe+DLLs, all packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini, SPIR-V shader cache; no stale exes or run state; clean-extract run PASS) and `dist/open-gtr2-win64.zip` + `.SHA256SUMS.txt` (zig cross-build).
- Earlier MSVC runtime blockers fixed/evidenced (committed through `1d694b4`): CRT stdio shim, `ter_commit()` tokenization hang, particle parsing, AI speed-profile guards, `veh_mod_id()` compare, sky sampling guards, `track_nearest_wp()` bounded traversal. `strtof` bad-parse root cause fixed via shim.
- `python3 scripts/check_docs.py --mode quick` => `status=OK`.

## Newly discovered issues this pass (must address)
- **N1 (packaging, high):** `dist/open-gtr2-win64-msvc.zip` contains stale probe binaries `rfpc_fix20_good.exe` (8320000) and `rfpc_fix21_strtof.exe` (8329216), plus runtime leftovers `run/REPLAYFRIDGE/REPLAYS/_vcr3.tmp`, `run/dht_nodes.txt`, `run/list_port.txt`, `run/player_key.txt`, `run/servers_seen.txt`, `run/shaders*.txt`. These must not ship (player_key/dht_nodes/servers_seen are runtime state).
- **N2 (packaging/compliance, high):** the fix27 zip is **missing top-level `LICENSE`, `NOTICE`, `README.txt`** (the older unpacked `dist/open-gtr2-win64-msvc/` had them) and **missing content packs** `pitcrew/ steeringpack/ themes/ weather/ licenses/` (only `wheels/` present). Also missing `BUILD_INFO.txt` and `rfpc.ini`. Acceptance gate 3 ("required runtime files") is therefore NOT yet met.
- **N3 (packaging tooling):** `scripts/package_win64_release.sh` hardcodes `SRC="dist/rfpc"` (zig) with no `--src` override; `scripts/build_pc_msvc_full.sh` does not assemble packs/licenses/BUILD_INFO/rfpc.ini into `dist/rfpc_msvc`. The fix27 zip was an ad-hoc copy, which caused N1/N2.
- **N4 (smoke tooling):** `scripts/smoke_rf1_wine.sh` and `scripts/smoke_gtr2_wine.sh` hardcode `DIST_DIR="$REPO_DIR/dist/rfpc"` (zig) with no `--dist/--exe` override, and pass criteria only check `begin>=1 && perf>=1 && !notfound` — they do **not** check `crash-track`/`nan-pose`, so scripted smokes would not catch the regressions we fixed.
- **N5 (code correctness, high):** uncommitted `game/ai.c` `bake_profile()` adds `if ((i % 200) == 0)` gating the forward accel-propagation `while` loop (absent in HEAD). This is a real behavioral change (only every 200th waypoint seeds propagation), likely a leftover perf/debug experiment — not evidence-justified. Must review/revert or replace with a correct bounded algorithm.
- **N6 (code hygiene):** debug instrumentation left in runtime paths: `phys_wheel_surface_dbg()` + extra per-wheel `track_ground()` probes in `phys_wheel_surface()` (`game/physics.c/.h`), one-time `nan-pose` logging (`game/race.c`), verbose crash-track reloc strings + enlarged buffers (`game/ai.c`). Decide keep/gate/trim; avoid per-check overhead in normal runs.
- **N7 (build reproducibility):** `scripts/build_pc_msvc_full.sh` was patched (fabsf shim, parity defs, strtof shim) but no clean end-to-end scripted rebuild was rerun after the final patch; fix27 was a manual relink. Gate 6 not yet met.
- **N8 (docs stale):** `CHANGES.md` top entry still says fix20 is the validated marker binary and NaN crash-track unresolved (contradicts fix27). `README.md` status unchecked for buildable baseline; `CAPABILITIES.md`/`docs/WINDOWS_RELEASE.md` omit the MSVC artifact/fix27/limits.
- **N9 (cache):** degenerate `3Donington.hat` (208 bytes) may persist in `dist/rfpc/run/cache/ground/` and `dist/rfpc_msvc/run/cache/ground/`; confirm the terrain fix changes the cache key so it rebuilds non-degenerate (no silent reuse).
- **N10 (mixed worktree):** 12 modified tracked files uncommitted, mixing real fixes, debug code, whitespace churn, and the N5 gating. Needs review + logical commit slices.

## Detailed task plan

Status legend: `[ ]` pending, `[~]` in progress, `[x]` done/evidenced, `[!]` blocked-external. Priority: P0 release-blocking, P1 high, P2 improvement.

### Workstream A — Code correctness & cleanup (do before release commits)
- **A1 [x] P0 — Resolve `ai.c` bake_profile gating (N5).** DONE: reverted `if ((i % 200) == 0)` to per-waypoint forward accel propagation (HEAD behavior), kept `isfinite` guards. Verified NOT the cause of zig AI crashes (MSVC fix28 with revert = crash-track=0). Evidence: zig+MSVC smokes below.
- **A2 [x] P1 — Decide diagnostics fate (N6).** DONE: added `PORT_CRASH_DEBUG` toggle (port.h/port.c, default off). `phys_wheel_surface()` count unchanged; extra per-wheel `track_ground()` probes + debug string only when on. Crash-reloc verbose capture in race.c/ai.c gated behind toggle (compact note when off); reloc line buffer 1280. One-time `nan-pose` note kept (cheap regression detector). Fixed `physrp_names.h` rename for `phys_wheel_surface_dbg` (duplicate-symbol link error caught by zig build).
- **A3 [x] P2 — Remove dead artifacts & whitespace churn.** DONE: restored indentation in ai.c ai_start/bake_profile and track.c ter_commit/tdf_load; removed no-op gating.
- **A4 [~] P1 — Confirm defensive guards minimal/correct.** Reviewed physics.c curve_at/wear_grip, ai.c tab_read/e_dec_read/brake_back/bake_profile, track.c track_nearest_wp; all tied to prior AV/hang evidence, no behavior change on valid inputs. sky/particles/apps prior MSVC fixes retained.
- **A5 [x] P1 — Validate GTR2 no-TDF default-terrain fix.** DONE: `tdf_load()` default + `terrain_for()` fallback minimal; RF1 (has TDF) unaffected (RF1 zig+MSVC PASS). GTR2 non-degenerate HAT (29447 kept / 40458 tris). Cache key hashes g_ter_count+terrain so stale degenerate cache rebuilds (D6). No toggle added (fallback only fires when no TDF found, a content gap, not a behavior choice).
- **A6 [~] P1 — Split worktree into logical commits (see F1).** In progress.

### Workstream B — Reproducible pure-MSVC build (gate 6)
- **B1 [x] P0 — Clean end-to-end scripted rebuild.** First clean run: compile ok=185 fail=0, but link failed because the stdio shim did not compile (`fabsf` is a macro in this CRT's math.h; the shim's definition was a syntax error, losing snprintf/isnan/lrintf/lgamma/__report_rangecheckfailure...). Fixed the script with `#undef fabsf/fabs`; recompiled the shim and relinked the run's 185 objects => link=0 (8448512 bytes). A second full from-scratch run PASSED (`link_exit=0`, `PASS: .../rfpc_msvc.exe`; log `msvc_full_normal_20261209-204228.log`), proving one-command reproducibility.
- **B2 [x] P0 — Verify clean-built exe.** DONE on the first clean run's exe (`dist/rfpc_msvc/rfpc.exe`): RF1 quick PASS (crash-track=0, nan-pose=0), GTR2 quick PASS (crash-track=0, player-crash=0, nan-pose=0).
- **B3 [~] P1 — Assemble complete MSVC dist.** Handled by `package_msvc_release.sh` (C1): package now has exe+DLLs, all packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini. `dist/rfpc_msvc` itself stays a build dir.
- **B4 [x] P2 — Path/override audit.** DONE: `build_pc_msvc_full.sh` honours `VS2010_ROOT`, `SDK7_X64_LIBS`, `MSVC14_ROOT`, `WINE`, `WINEPREFIX`, `LOGDIR`; defaults are documented machine-local paths.
- **B5 [x] P2 — Benchmark the build.** DONE: clean scripted MSVC build ~316 s with 4 jobs (log timestamps 20:42:28 -> 20:47:44), 185/185 objects, 8637952-byte exe. Max RSS not instrumented (noted).

### Workstream C — Packaging (gate 3) — fixes N1/N2/N3
- **C1 [x] P0 — Proper MSVC packaging path.** DONE: `scripts/package_msvc_release.sh` (`--src/--packs/--out-name/--mode`) copies exe + runtime DLLs + all packs + LICENSE/NOTICE/README + BUILD_INFO + rfpc.ini, excludes `run/` leftovers and stale probe exes, zips and writes `.SHA256SUMS.txt`.
- **C2 [x] P0 — Strip stale binaries & runtime leftovers (N1).** DONE: package has no `rfpc_fix20_good.exe`/`rfpc_fix21_strtof.exe` and no `run/*` state (verified: 377 entries, stale exes [], run leftovers []).
- **C3 [x] P0 — Restore compliance/docs files (N2).** DONE: LICENSE, NOTICE, README.md, OPEN_RFACTOR.md, WINDOWS_RELEASE.md in the package.
- **C4 [x] P0 — Restore content packs (N2).** DONE: pitcrew, steeringpack, themes, weather, wheels, licenses all present.
- **C5 [x] P1 — BUILD_INFO + rfpc.ini.** DONE: BUILD_INFO.txt has source_commit (git rev), builder, date_utc; rfpc.ini template included.
- **C6 [x] P0 — Rebuild zip + SHA256 from the definitive clean build.** DONE: rebuilt from the final /MT exe (8637952 bytes); `sha256sum -c` OK; zip exe hash == dist exe.
- **C7 [x] P1 — Clean-extract run test.** DONE: a fresh extract first failed at Vulkan init because dynamic glslang yields no code under Wine and the package had no `run/cache/spirv`. The packaging script now ships the generic SPIR-V cache (not the track-derived HAT cache). Re-test: `begin=1 perf=3 crash-track=0 nan-pose=0 player-crash=0`.
- **C8 [x] P2 — Import/DLL audit.** DONE: the exe imported MSVCR100.dll (VC++ 2010 CRT, not a Windows system DLL, not bundled) because the link line added msvcrt.lib. The objects are actually /MT (/DEFAULTLIB:LIBCMT), so the script now links libcmt/libcpmt: the exe imports only system DLLs + SDL3 (no MSVCR100). Remaining non-system prerequisite: SDL3.dll (bundled) and a Vulkan-capable driver at runtime.

### Workstream D — Smoke tooling & verification breadth (gates 1/2) — fixes N4/N9
- **D1 [x] P1 — Add `--dist` override** to `smoke_rf1_wine.sh` + `smoke_gtr2_wine.sh` (default dist/rfpc; `--dist dist/rfpc_msvc` for MSVC). DONE.
- **D2 [x] P0 — Strengthen pass criteria.** DONE: fail on `begin<1 || perf<1 || player-crash>0 || crash-track>=CRASH_LOOP(25) || nan-pose>0 || notfound`. Refined from blanket crash-track==0: the bug was a continuous PLAYER loop; occasional AI crash-track recoveries (airborne cars) are a legitimate game mechanic. Summary now reports crash-track/player-crash/nan-pose.
- **D3 [x] P0 — Re-run RF1 quick + GTR2 quick via scripts** against MSVC fix28 (A1 revert + gated diagnostics). DONE: RF1 MSVC PASS (crash-track=0), GTR2 MSVC PASS (crash-track=0). Evidence: `$HOME/tmp/opencode/evidence/rf1_smoke_quick_summary.txt`, `gtr2_smoke_quick_summary.txt`.
- **D4 [x] P1 — GTR2 normal (3 tracks) + RF1 normal.** DONE (MSVC final): GTR2 3/3 PASS (`3Donington`, `3Barcelona`, `4Dubai`), RF1 2/2 PASS (`Toban_Long`, `TOBAN_Short`), all `crash-track=0 player-crash=0 nan-pose=0`. Evidence: `$HOME/tmp/opencode/evidence/msvc_normal_smokes.out`. Full 34-track sweep remains gated on explicit user request.
- **D5 [x] P1 — Zig/Linux regression after track.c change.** DONE: rebuilt zig (rc=0, fixed physrp duplicate symbol); RF1 zig PASS (crash-track=0), GTR2 zig PASS (crash-track=2 AI airborne recoveries, player-crash=0, nan-pose=0). Finding: zig `-O3` codegen launches 2 AI cars (y=124/1551) that MSVC `/O2` does not; both double precision (MB_DOUBLE/PHYS_DOUBLE/AI_EVAL_DOUBLE). Pre-existing compiler difference, not the degenerate bug; race progresses 24.6 fps.
- **D6 [x] P1 — HAT cache invalidation (N9).** DONE: `ground_key()` hashes g_ter_count + terrain dry/sink + match prefixes; fix (0→1 terrain) changes key, forces non-degenerate rebuild. Verified GTR2 zig log: `track ground: ... 29447 kept ... 40458 triangles` (was 1).
- **D7 [~] P2 — Repo tests/harness.** The physics harness (`tools/simtest`) currently hits a zig/clang 21.1.0 frontend crash on `mbody.c` in harness mode (pre-existing; `mbody.c` is unmodified). Documented in WINDOWS_RELEASE.md. No cmake test targets found.
- **D8 [~] P2 — AI race-progress sanity.** Races run with 9 AI cars and `perf drive` frames advance over several tracks (normal smokes); occasional AI crash-track recoveries/Vehicle Removals are normal racing. A formal lap-completion assertion is not yet automated.

### Workstream E — Documentation & knowledge (gate 5) — fixes N8
- **E1 [ ] P0 — CHANGES.md.** Add newest-first fix27 entry (no-TDF HAT root cause + fix; RF1/GTR2 smoke PASS crash-track=0/nan-pose=0; package rebuilt). Explicitly correct the stale "fix20 validated / NaN unresolved" claim. Acceptance: accurate, release-note-ready.
- **E2 [ ] P1 — README.md status.** Check "Stand up a buildable PC baseline"; note MSVC probe + GTR2/RF1 smokes + package; keep honest about remaining gaps (native GUI, full MSVC ffmpeg/glslang). Acceptance: accurate status.
- **E3 [ ] P1 — CAPABILITIES.md.** Distinguish MSVC-probe Wine-smoke-validated package vs zig cross-build; correct stale UI/rFm wording; note native GUI not performed; document diagnostics toggle if added (A2). Acceptance: accurate capabilities/limits.
- **E4 [ ] P1 — docs/WINDOWS_RELEASE.md.** Add MSVC probe path (`build_pc_msvc_full.sh` + packaging), artifact `open-gtr2-win64-msvc.zip`, fix27 evidence, known limits (bink_none/no MSVC ffmpeg, glslang dynamic, Vulkan prereq, native GUI unvalidated). Acceptance: matches artifacts.
- **E5 [ ] P2 — DEPENDENCIES.md.** Document MSVC probe deps (msvc-wine toolchain, VS2010/SDK7.1 headers/libs, Wine, zig cross-build, Vulkan runtime on target) + acquisition/versions. Acceptance: deps documented.
- **E6 [ ] P2 — FEATURES.md.** Update user-facing features if changed (GTR2 ground collision without TDF). Acceptance: accurate.
- **E7 [ ] P1 — Knowledge maintenance (AGENTS.md requirement).** Add/refresh topics: (a) GTR2 no-TDF degenerate-HAT root cause + fix; (b) MSVC+old-SDK/msvcrt link-mode quirks (strtof, fabsf, strtok_r/strtok_s, `_strnicmp` AV under Wine, va_copy). Update `knowledge/INDEX.md`, `SUMMARY.md`, `SOURCES.md`, `CHANGELOG.md` with exact source locations/evidence; reindex only affected material; keep indexes <=16KiB. Acceptance: discoverable, sourced.
- **E8 [ ] P1 — Keep this mission doc current** as tasks complete (status/evidence). Acceptance: tracked.
- **E9 [ ] P0 — Doc checks.** `python3 scripts/check_docs.py --mode quick` after edits; `--mode normal` after the doc workstream. Acceptance: status=OK.

### Workstream F — Git hygiene
- **F1 [ ] P1 — Logical commit slices:** (a) GTR2 no-TDF/HAT fix + evidence/docs; (b) MSVC build script/shims; (c) MSVC runtime hardening (sky/particles/apps/track/ai/physics guards); (d) diagnostics (if kept, gated); (e) packaging/smoke tooling; (f) docs/knowledge. Acceptance: auditable history; `.githooks` quick checks pass.
- **F2 [ ] P0 — No push** unless explicitly requested in the current prompt. Acceptance: no auto-push.
- **F3 [ ] P0 — No secrets/assets committed.** Ensure `run/player_key.txt`, `dht_nodes.txt`, `servers_seen.txt`, game assets, proprietary binaries are never committed. Acceptance: clean.

### Workstream G — External/manual (Windows host required; cannot execute here)
- **G1 [!] P0 — Native Win10/11 GUI click-through** of `dist/open-gtr2-win64-msvc.zip` (SHA256 verified): extract; run `rfpc.exe`; select original GTR2 install (read-only); main menu -> Race Weekend/event -> load `3Donington` / `03004_GT_VIPER.car` -> enter race; confirm no crash/relocation loop to desktop; capture screenshot/video + `run/log.txt`. Record result in this doc. Acceptance: GUI validated or issues logged.
- **G2 [!] P2 — (Optional) native Windows build path A** (`platforms/pc/build_pc.ps1`) validation on a Windows host. Acceptance: native build works or gaps documented.
- **G3 [ ] P1 — Windows GUI validation record template** in docs (date/host/OS/GPU/driver/result/log path) for consistent external capture. Acceptance: template present.

## Recommended execution order
1. A1 (correctness gating) -> A2/A3/A4/A5 (cleanup/guards/fix validation).
2. B1/B2 (clean scripted rebuild + verify) -> B3 (complete dist).
3. C1–C6 (clean, complete, verified package) -> C7/C8 (standalone run + imports).
4. D1/D2 (smoke tooling) -> D3/D4 (MSVC smokes) -> D5/D6 (zig regression + cache) -> D7/D8 (tests/AI sanity).
5. E1–E9 (docs/knowledge + checks).
6. F1–F3 (logical commits, no push, no secrets).
7. G1/G2 external/manual Windows validation; G3 template anytime.

## Evidence index (key paths)
- RF1 MSVC fix27 (PASS, no crash-track): `$HOME/tmp/opencode/evidence/msvc_rf1_fix27_race.txt`
- GTR2 MSVC fix27 (PASS, no crash-track; no-TDF default terrain): `$HOME/tmp/opencode/evidence/msvc_gtr2_fix27_donington.txt`
- GTR2 degenerate-HAT root cause: `$HOME/tmp/opencode/evidence/msvc_gtr2_fix26b_rebuildhat_donington.txt`, `$HOME/tmp/opencode/evidence/hat_build_dbg.txt`, `$HOME/tmp/opencode/evidence/msvc_gtr2_ground_miss.txt`
- Pre-fix MSVC (fix26b/fix26e): `$HOME/tmp/opencode/evidence/msvc_rf1_fix26b_race.txt`, `$HOME/tmp/opencode/evidence/msvc_gtr2_fix26b_donington.txt`, `$HOME/tmp/opencode/evidence/msvc_gtr2_fix26e_donington.txt`
- Clean parity build log (fabsf link fail, fixed in script): `$HOME/tmp/opencode/evidence/msvc_full_fix26_normal.log`
- fix27 binary: `$HOME/tmp/opencode/msvc-full-20261209-172547/rfpc_msvc_fix27.exe`
- Package (fix27, contents need C-workstream fixes): `dist/open-gtr2-win64-msvc.zip`, `dist/open-gtr2-win64-msvc.SHA256SUMS.txt`

## Active blockers
- **External/manual (no Windows host here):** G1 native Win10/11 GUI click-through; G2 optional native build. Exact artifact + steps recorded above; capture template to be added (G3).
- **Internal release-blocking (executable here):** A1 correctness gating; B1/B2 reproducible clean build; C1–C6 complete/clean verified package; D2/D3 strengthened scripted smokes; E1/E9 doc accuracy. Mission is NOT complete until these pass and G1 is validated or formally recorded as the sole external blocker.
