# Current Mission (Open-GTR2)

_Last updated: 2026-12-09 19:32:27 -0500_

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
- Package checksum verified: `dist/open-gtr2-win64-msvc.zip` + `dist/open-gtr2-win64-msvc.SHA256SUMS.txt` (`sha256sum -c` OK). **But package contents are incomplete/regressed — see C-workstream.**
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
- **A1 [ ] P0 — Resolve `ai.c` bake_profile gating (N5).** Inspect intent of `if ((i % 200) == 0)`; check git blame/session notes. Either revert to per-waypoint forward accel propagation (HEAD behavior) or, if it was a perf/hang mitigation, replace with a correct single-pass/bounded algorithm and justify with a benchmark + RF1/GTR2 AI sanity. Acceptance: no unexplained behavioral gating; AI speed profile correct; smokes still PASS. Evidence: diff + smoke logs + (if perf) before/after timing.
- **A2 [ ] P1 — Decide diagnostics fate (N6).** Options: gate `phys_wheel_surface_dbg()`/extra `track_ground()` probes behind a `game/port.h` debug toggle or compute only on relocation; keep one-time `nan-pose` note; trim verbose reloc strings/buffers to a documented size. Acceptance: no per-check overhead in normal runs; diagnostics available when enabled; documented in CAPABILITIES/port.h.
- **A3 [ ] P2 — Remove dead artifacts & whitespace churn.** Drop no-op edits and indentation-only changes in `ai.c`/`track.c` so the diff is minimal and auditable. Acceptance: clean diff.
- **A4 [ ] P1 — Confirm defensive guards minimal/correct.** Review `physics.c` curve_at/wear_grip finite+index guards; `ai.c` tab_read/e_dec_read/brake_back/bake_profile isfinite guards; `track.c` track_nearest_wp bounded traversal + NaN-safe compares; `sky.c` map_at/noise_at; `particles.c` parsing; `apps.c` veh_mod_id. Acceptance: each tied to prior AV/hang evidence; no behavior change on valid inputs.
- **A5 [ ] P1 — Validate GTR2 no-TDF default-terrain fix.** Confirm `tdf_load()` default + `terrain_for()` fallback is minimal, does not affect RF1 (has TDF), and consider an explicit port toggle (e.g. `PORT_DEFAULT_TERRAIN_NO_TDF`) per repo discipline. Acceptance: GTR2 non-degenerate HAT; RF1 unchanged; toggle documented if added. Evidence: fix27 GTR2/RF1 logs + zig regression (D5).
- **A6 [ ] P1 — Split worktree into logical commits (see F1).** Acceptance: auditable slices, hooks pass.

### Workstream B — Reproducible pure-MSVC build (gate 6)
- **B1 [ ] P0 — Clean end-to-end scripted rebuild.** Run `./scripts/build_pc_msvc_full.sh --mode normal --jobs 4` after current patches; save log to `$HOME/tmp/opencode/evidence/msvc_full_clean_<ts>.log`. Acceptance: `ok=185 fail=0`, `link_exit=0`, fabsf shim resolves, runnable exe produced by one command.
- **B2 [ ] P0 — Verify clean-built exe == fix27 behavior.** RF1 + GTR2 smokes on the scripted-build exe; require `Race begins`+`perf drive`, `crash-track=0`, `nan-pose=0`. If divergent, debug. Acceptance: scripted exe passes; evidence saved.
- **B3 [ ] P1 — Assemble complete MSVC dist.** Extend the build script (or packager C1) to populate `dist/rfpc_msvc` with required runtime files: content packs (`licenses pitcrew steeringpack themes weather wheels`), `LICENSE`/`NOTICE`/`README`, `BUILD_INFO.txt`, `rfpc.ini`. Decide pack source (reuse zig build-generated packs if MSVC build doesn't generate them). Acceptance: dist has all required files.
- **B4 [ ] P2 — Path/override audit.** Ensure `build_pc_msvc_full.sh` uses relative defaults + env/arg overrides (`VS2010_ROOT`, `SDK7_X64_LIBS`, `WINE`, `WINEPREFIX`, etc.); document machine-local exceptions. Acceptance: no undocumented hardwired absolute paths.
- **B5 [ ] P2 — Benchmark the build.** Log elapsed/max RSS/IO per tooling defaults. Acceptance: benchmark recorded.

### Workstream C — Packaging (gate 3) — fixes N1/N2/N3
- **C1 [ ] P0 — Proper MSVC packaging path.** Add `--src PATH` to `scripts/package_win64_release.sh` (or a dedicated `scripts/package_msvc_release.sh`) that copies exe + required DLLs + packs + LICENSE/NOTICE/README + BUILD_INFO + rfpc.ini, and **excludes** `run/` leftovers and stale probe exes. Acceptance: reproducible clean package from `dist/rfpc_msvc`.
- **C2 [ ] P0 — Strip stale binaries & runtime leftovers (N1).** Remove `rfpc_fix20_good.exe`, `rfpc_fix21_strtof.exe` (and `rfpc_msvc.exe` in zig dist) from package sources; never include `run/*` runtime state. Acceptance: zip contains only release files.
- **C3 [ ] P0 — Restore compliance/docs files (N2).** Ensure `LICENSE`, `NOTICE`, `README.txt` (+ `OPEN_RFACTOR.md`, `WINDOWS_RELEASE.md`) in the MSVC package. Acceptance: present.
- **C4 [ ] P0 — Restore content packs (N2).** Ensure `pitcrew/ steeringpack/ themes/ weather/ wheels/ licenses/` present; verify exe loads them (no missing-content fallback). Acceptance: required runtime content present and used.
- **C5 [ ] P1 — BUILD_INFO + rfpc.ini.** Generate `BUILD_INFO.txt` (source_commit, builder=msvc-probe, toolchain, date_utc) and `rfpc.ini` template. Acceptance: metadata present.
- **C6 [ ] P0 — Rebuild zip + SHA256, sync unpacked dir.** Regenerate `dist/open-gtr2-win64-msvc.zip` + `.SHA256SUMS.txt`; `sha256sum -c` OK; make unpacked `dist/open-gtr2-win64-msvc/` match the zip (remove stale 8446976 exe). Acceptance: checksum OK; dir==zip; no stale exe.
- **C7 [ ] P1 — Clean-extract run test.** Extract zip to a fresh dir and run under Wine (no build-tree leftovers); confirm race+drive. Acceptance: packaged exe runs standalone.
- **C8 [ ] P2 — Import/DLL audit.** `objdump -p`/dumpbin the MSVC exe; confirm all non-system DLLs bundled; document Vulkan runtime/driver prerequisite for Win10/11. Acceptance: no missing-DLL failure on clean Windows; prereqs documented.

### Workstream D — Smoke tooling & verification breadth (gates 1/2) — fixes N4/N9
- **D1 [ ] P1 — Add `--dist`/`--exe` override** to `smoke_rf1_wine.sh` + `smoke_gtr2_wine.sh` so they can target `dist/rfpc_msvc` (MSVC) without swapping dirs. Acceptance: scripted MSVC smokes runnable.
- **D2 [ ] P0 — Strengthen pass criteria.** Require `crash-track==0` and `nan-pose==0` in addition to `begin>=1 && perf>=1 && !notfound`; optionally assert AI lap progress / finite relocs. Acceptance: scripted smokes detect the fixed regressions.
- **D3 [ ] P0 — Re-run RF1 quick + GTR2 quick via scripts** against fix27/clean-built MSVC exe; save evidence. Acceptance: PASS with strengthened criteria.
- **D4 [ ] P1 — GTR2 normal (3 tracks) + RF1 normal.** Full 34-track sweep only on explicit user request. Acceptance: normal PASS; full gated.
- **D5 [ ] P1 — Zig/Linux regression after track.c change.** Rebuild `./scripts/build_pc_linux.sh --mode release --jobs 4`; re-run RF1/GTR2 zig smokes (RF1 has TDF, should be unaffected). Acceptance: zig smokes PASS; no regression from default-terrain fix.
- **D6 [ ] P1 — HAT cache invalidation (N9).** Confirm terrain fix changes cache key so degenerate `3Donington.hat` rebuilds non-degenerate in both run dirs; remove stale degenerate caches if needed. Acceptance: non-degenerate cache; no silent reuse.
- **D7 [ ] P2 — Repo tests/harness.** Discover and run any test suite (PHYS_HARNESS / cmake tests) in normal mode. Acceptance: tests pass or gaps documented.
- **D8 [ ] P2 — AI race-progress sanity.** Confirm AI cars complete laps / race progresses on GTR2 fix27 (not just markers). Acceptance: lap progress evidenced.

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
