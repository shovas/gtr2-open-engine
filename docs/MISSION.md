# Current Mission (Open-GTR2)

_Last updated: 2026-12-10 15:43:37 -0500_

## Mission (active)
Deliver a Windows 10/11 x64 Open-GTR2 release that runs original GTR2 content (primary: `../isimotor/GTR2Steam`) via clean-room, evidence-backed behavior, with RF1 (`../isimotor/RF1Vanilla`) as regression canary.

This file is the **source of truth** for the current mission status and the detailed next-steps plan. `AGENTS.md` points here. Work the tasks in the phase order below (or by priority/dependency), keep each task's status and evidence current, and do not mark the mission complete until every acceptance gate is met or explicitly recorded as an external/manual blocker.

## How to use this document
- **Status legend:** `[ ]` pending, `[~]` in progress, `[x]` done/evidenced, `[!]` blocked (external/manual).
- **Priority:** `P0` release-blocking, `P1` high-value release quality, `P2` hardening/coverage/improvement.
- **Evidence convention:** keep commands and raw logs under `$HOME/tmp/opencode/evidence/`; use stable task-prefixed names (`h4_clickthrough.log`, `i9_final_build.log`, ...). Do not commit evidence logs or game assets.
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
3. **Windows release package:** `dist/*.zip` + checksums/manifest; runnable exe plus all required runtime files (DLLs, content packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini); no stale binaries, probe exes, or runtime state; no game assets; provenance matches the source actually built — including an **exe-embedded build commit for both toolchains**.
4. **Native Windows 10/11 GUI click-through:** main menu -> race session validated on a Windows host. If no host is available, record as an external/manual blocker with exact artifact, steps, and capture template.
5. **Documentation:** `docs/MISSION.md`, `CHANGES.md`, `README.md`, `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md`, `docs/WINDOWS_RELEASE.md`, `docs/PLAN.md`, and `knowledge/` match evidence/limits; `python3 scripts/check_docs.py --mode quick` and `--mode normal` pass.
6. **Reproducible pure-MSVC build:** a single clean scripted run produces the validated exe (not only a manual relink), with truthful toolchain/provenance metadata (embedded version/commit honored by the verifier).

### Acceptance-gate status (2026-12-10 12:34)
| Gate | Status | Remaining work |
|---|---|---|
| 1. RF1 smoke | **Met for tested binaries** | Re-confirm on the final artifact + clean extract (K1). |
| 2. GTR2 smoke | **Quick PASS after K12; normal FAILs the crash criteria (K11 P0)** | K12 fixed (`c7e5f2c`, movement assertions pass); K11 mechanism 1 root-caused 2026-12-10 (a car model's `front_z=-8.750` mis-poses it into its neighbour's collision sphere — `fc466c4`), **fix pending**; mechanism 2 (surface holes) open. Then K2 on the final artifact. RF1 green and `crash-track=0`. |
| 3. Windows package | **Structurally met; provenance mostly met** | Final rebuild from final HEAD with both exe stamps (I8 done, I9 pending); final audit (L1). |
| 4. Native Windows GUI | **Wine-side click-through evidenced (H4); native run external** | N1 on a Windows host with the final artifact. |
| 5. Documentation | **Nearly met** | All listed docs updated and `check_docs` quick/normal PASS; `--mode full` run at closeout (M12). |
| 6. Reproducible MSVC build | **Met except final one-command proof** | `make_release.sh` chain acceptance run = I9 (J6 pending that run). |

## Current evidenced state (2026-12-10 12:34)
- **Repository:** `HEAD 28e2fb0`, clean tree; pushed through `9b72d72`; **9 local commits unpushed** (`eae4971`, `1686c8b`, `e34d6b5`, `7a5f248`, `96a3974`, `585fe10`, `87e2a86`, `99db3e0`, `28e2fb0`). Push only on an explicit current-prompt request; the pre-push hook prints the commit count.
- **Engine/content:** RF1 quick + normal PASS; GTR2 quick + normal 3/3 PASS; all `crash-track=0`, `player-crash=0`, `nan-pose=0`. **K3 (2026-12-10): all six missing variants now evidenced** — `3Anderstorp`, `3Enna`, `GPHockenheim` PASS; `3Monza` (1 player relocation), `3Spa` (2 player relocations, same spot), `4Zhuhai` (1138 AI relocations through 7 ground holes in a 30x30 m area; player=0) FAIL the crash criteria — specific failures documented, root-cause tracked as K11. `nan-pose=0` everywhere.
- **MSVC build (J1/J2/I8/J3, all evidenced):** from scratch at `--jobs 8`: **4 m 50 s** (11:33:42→11:38:31, `ok=185 fail=0`, `link_exit=0`); `--jobs 1`: **5 m 50 s** (`ok=185 fail=0`, `link_exit=0`) — acceptance `jobs8 <= jobs1` met. Children run under `nice -n 10 ionice -c 3` (observed: child NI=19 from shell 12, ionice class `idle`). The exe embeds `0.8.0 (e34d6b5)` (`orf_version.h` generated by the build). `--out` staged a runnable dist (exe + 9 DLL allowlist + packs + 173-entry SPIR-V cache, no probe exes/state) that passed both race smokes. Logs: `evidence/j1_jobs8.log`, `evidence/j1_jobs1.log`.
- **Packages:** `dist/open-gtr2-win64-msvc.zip` (550 entries, `source_commit=18bdd1e`) and `dist/open-gtr2-win64.zip` (551 entries, `exe_build_commit=307a336`) — both **behind HEAD** (docs/tooling commits only; zero `game/`/`platforms/` changes since). Verify PASSes only with `--allow-head-diff`; the final rebuild (**I9**, via `make_release.sh`) closes this. Both lack FFmpeg/Bink (documented decision, H6).
- **Provenance:** `BUILD_INFO.txt` records full commit/branch/dirty(+hash)/toolchain/exe hash+size; **both toolchains now embed the build commit** (I8: MSVC `orf_version.h` added; zig had it via `version.cmake`). Dirty tree refused unless `--allow-dirty`. Verifier (`verify_release_artifact.sh`) PASSes on both zips incl. the extract path (re-tested after J9 edits).
- **GTR2 menu/profile:** `archives 5 files 394`, `layers 51 attrs 204 fonts 31`; first-profile popup → Accept → `CONTROL_KEYS_SIMMAIN`; player list/LOAD/DELETE; `proftest=H3TEST` creates+deletes. UI smoke re-verified PASS after J4 edits (`colors=47658`).
- **Click-through (H4, new):** `gtr2nav` presses the real menu buttons — Race Weekend → LOAD CIRCUIT → `MONITOR_SINGLE` → Next Session — and reaches `session: Race begins (type 7, 15 AI)` from MAIN MENU with **no `nav: no page`**; `smoke_gtr2_ui_wine.sh --mode full` asserts it and saves a screenshot per step (24 shots). It drove two port fixes (the mode buttons now set the game mode; `nav_open("MONITORPAGE")` resolves to GTR2's monitor pages) and one first-start fix (skip the install's 4.4 GB `Log_Dedicated` minidumps in the UserData copy).
- **K5 movement assertions (new):** race smokes assert `green >= 1`, AI path >= 2000 m, player path >= 20 m (AI lap max recorded). RF1 PASS (`green=1 ai_lap_max=1 ai_path=4593 player_path=368`); **GTR2 quick now FAILS by design** (`ai_path=1161 player_path=1`) because GTR2 cars never move after the green on any track tried — caused by GTR2 engine/tyre files never loading (K12, **fixed** in `c7e5f2c`). Post-fix: GTR2 quick PASS (`ai_path=3361 player_path=67`), RF1 unchanged; GTR2 normal still FAILs on ground-quality crash-tracks (K11 P0). Gate 2 claims quick only until K11 + K2.
- **Tooling (all landed):** `build_pc_msvc_full.sh` has a real bounded compile pool with per-object logs + fail-fast abort (J1), applied `nice`/`ionice` (J2), `--out` staging (J3), and generates `orf_version.h` (I8); race smokes run cases concurrently with per-case `run/<name>` dirs seeded with the SPIR-V cache, support `--tracks`, env-`LOGDIR`, and trap-kill their Xvfb (J4); `make_release.sh` orchestrates the whole release (J6, acceptance run = I9); the entire scripts/hooks/simtest surface is `shellcheck` default-severity clean with strict arg validation (J9).
- **Docs:** all of README/FEATURES/CAPABILITIES/DEPENDENCIES/WINDOWS_RELEASE/CHANGES/.github templates/knowledge INDEX+SUMMARY+CHANGELOG updated to evidence; 3 new knowledge topics; `check_docs --mode normal` PASS (137 links). `README.md~` removed; `.gitignore` covers build outputs/runtime state/game extensions; 818 tracked files, no assets/secrets.
- **External blocker:** native Windows 10/11 GUI validation cannot be executed on this Linux host (N1; template exists in `docs/WINDOWS_RELEASE.md`).

## Problems and open items found (2026-12-10 investigation) — status
1. MSVC provenance hole (no embedded commit) → **RESOLVED by I8** (`7a5f248`).
2. Both zips behind HEAD → **open until I9** (final rebuild).
3. Mission doc stale → **RESOLVED** (this doc, kept current — M1).
4. Tooling flags cosmetic (MSVC `--jobs`/`--nice`/`--ionice`, smoke `--jobs`) → **RESOLVED by J1/J2/J4** (`7a5f248`, `96a3974`).
5. Smoke hygiene (hardcoded LOGDIR, `/tmp` Xvfb, no trap, shared run dir) → **RESOLVED by J4**.
6. No orchestrator / no staging → **RESOLVED by J3/J6** (`7a5f248`, `87e2a86`); J6 acceptance run = I9.
7. Docs false/stale claims → **RESOLVED** (M2/M5/M6/M7/M8/M10; `585fe10`, `99db3e0`).
8. UI smoke thin (full==normal; race-entry path unproven) → **RESOLVED by H4** (`8526cfc`, `8e023f3`, `2664e7f`, `aaddd7c`): `--mode full` runs the click-through with per-step screenshots; acceptance PASS (`race_begins=1 nav_nopage=0 shots=24`).
9. No clean-extract race/UI smoke recorded; `carlog` unused; 6 tracks unevidenced → K3 **done**; K1/K2/L8/K5 **open**.
10. `SPIRV.dll` discrepancy (zig-only, no importer found) → **open (L4)**.
11. Minor: shellcheck findings → **RESOLVED (J9, `28e2fb0`)**; `README.md~` → removed; `VS2010_ROOT` odd default → documented (J7 remainder: override test); UI smoke `full`==`normal` → open (H4).
12. **New (K3):** ground holes on `3Monza`/`3Spa`/`4Zhuhai` → **open (K11)**; diagnostic assets mapped in `knowledge/topics/gtr2-ground-hat.md`.
13. **New (K5):** GTR2 cars never moved after the green (RF1 raced on the same build) → **RESOLVED by K12** (`c7e5f2c`: GTR2 `.eng`/`.tyr` extensions). Follow-on exposed: at race pace the GTR2 ground flings cars/holes (crash-track 32-46, one player hop) → **open (K11 P0)**.

## Detailed task plan

### Workstream H — GTR2 UI correctness
- **H1 [x] P0 — Extend `mas_load()` for `GMOTORMAS10` type-0 archives.** Done (`143c1d0`): type-0 loader (count at 16, directory at 24, data at `24 + count*0x100`, record offset/unpacked/stored at `+4/+8/+12`, name at `+16`, names lowered); raw members point into the archive blob (never freed); classic loader unchanged. Evidence: GTR2 `archives 5 files 394`, RF1 `archives 6 files 629`; knowledge topic `gtr2-mas-gmotormas10.md`.
- **H2 [x] P0 — Validate GTR2 menu art/assets under Wine after H1.** Done: `layers 51 attrs 204 fonts 31` (cap 16→64, `cc8cf02`); screenshots 47k/27k colours. Evidence: `evidence/gtr2_ui_menu_{quick,normal}.png`, `gtr2_ui_*_keylines.txt`.
- **H3 [x] P0 — Map GTR2 first-start profile flow.** Done: forced popup (`a9967c8`) → Accept → `CONTROL_KEYS_SIMMAIN`; `APP_UNIQUE_PLAYERLIST` + LOAD (`8fa2af6`); DELETE on current profile; `proftest=H3TEST` evidence. Topic: `gtr2-menu-profile-flow.md`.
- **H4 [x] P1 — Player-style menu click-through under Wine (and extend UI smoke `full`).** Done (2026-12-10):
  - New autotest word `gtr2nav` (`k_gtr2nav`, `game/main.c`): seeds a profile on a fresh run (the forced popup's Accept, H3's click), picks track+car, then presses the real buttons — `APP_BUTTON_GAMEMODESELECT_GRANDPRIX` (Race Weekend), `APP_BUTTON_CIRCUITSELECT` (LOAD CIRCUIT), then `APP_BUTTON_NEXTSESSION` to the race — one step per 90 frames with a `navtest` state line each.
  - **Two port fixes it drove (both evidenced by probes):** (1) the main-menu mode buttons (`GAMEMODESELECT_GRANDPRIX/PRACTICE/CHAMPIONSHIP`) now set the game mode (`apps_click` + `apps_owns`, `game/apps.c`) — a profile left in mode 5 (multiplayer) used to send LOAD CIRCUIT to `MPRULESSETTINGS`; (2) `nav_open("MONITORPAGE")` resolves to GTR2's own monitor page (`MONITOR_SINGLE` / `MONITOR_MPHOST` / `MONITOR_MPCLIENT`, `game/nav.c`) — GTR2's `.mnu` Do_Pages to `MONITORPAGE` but never defines it (0 references name `MONITOR_SINGLE`: only the game's code can reach it), so the session buttons were unreachable and `nav: no page "MONITORPAGE"` logged.
  - `scripts/smoke_gtr2_ui_wine.sh --mode full` runs the pages check **and** the click-through (fixed 240 s budget), taking a screenshot **per navtest step** (keyed to the step's state line, not a timer). Final acceptance run: `[PASS] ui ... colors=34850` + `[PASS] ui-clickthrough rc=124 race_begins=1 nav_nopage=0 navsteps=24 shots=24`.
  - Also fixed en route: the first-start UserData copy skipped `Log_Dedicated` (4.4 GB of the install's dedicated-server minidumps — it raced the smoke timeout before the log existed), and the pages-run blank shot got a retake loop.
  - Evidence: `evidence/h4_ui_smoke_full3.txt`, `evidence/gtr2_ui_full_steps/step_01..24.png`, `evidence/h4_probe{1,3,4}.stdout`-style logs in `h4_zig_build*.log` + `h4_ui_full_click.stdout`; commits `8526cfc`, `8e023f3`, `2664e7f`, `aaddd7c`. Regressions after the fixes: RF1 quick PASS, GTR2 quick PASS, UI quick PASS (`evidence/k_rf1_quick_after_h4.txt`, `k_gtr2_quick_after_h4.txt`, `h5_ui_quick_after_h4.txt`).
- **H5 [x] P1 — Add GTR2 UI regression smoke.** Done: `scripts/smoke_gtr2_ui_wine.sh --mode quick|normal|full`; private dist copy; fails on archive/layer/font/page/nav/screenshot regressions. Quick PASS (`archives=5 files=394 layers=51 fonts=31 colors=47658` after J4 edits), normal PASS (`colors=27488`). Evidence: `h5_ui_smoke_quick3.txt`, `h5_ui_smoke_normal2.txt`, `j4_ui_smoke_after_edits.txt`.
- **H6 [x] P2 — Decide Bink/FFmpeg policy.** **Decision (2026-12-10): no video playback is shipped.** GTR2's menu background is a BMP, so the menu is complete without Bink; FFmpeg is not bundled (license/DLL/smoke cost for movies/Car Tool only). Recorded in `docs/WINDOWS_RELEASE.md` known limits, `FEATURES.md`, `CHANGES.md`. If a future need arises for movies, revisit as a new task.
  - Evidence: docs diff (`585fe10`), this decision note.
- **H7 [ ] P2 — Harden menu asset decode.** Exercise BMP/TGA decode paths used by GTR2 UIData, missing-texture fallbacks, font atlases, cursor assets; add targeted diagnostics only if failures are observed (recent logs show none — only normal `prof movie` timing lines). Acceptance: no decode errors in H4 logs; visible art/fonts. Evidence: `evidence/h7_assets.log`.

### Workstream I — Release provenance and artifact integrity
- **I1 [x] P0 — Truthful provenance generation.** Done (`970838b`): `scripts/release_provenance.sh` writes full commit/branch/describe/dirty(+hash)/mode/toolchain/host/builder/`exe_version`/`exe_build_commit`/`exe_matches_head`/`exe_sha256`/`exe_bytes`.
- **I2 [x] P0 — Dirty-tree release guard.** Done: package scripts refuse a dirty tree (exit 3) unless `--allow-dirty`.
- **I3 [x] P0 — Rebuild both artifacts from a clean committed HEAD (prior cycle).** Done: zig `307a336`, MSVC `18bdd1e`; both verified. The rerun after this cycle's changes is **I9**.
- **I4 [x] P0 — `scripts/verify_release_artifact.sh`.** Done (`6ca495c`): checksums, contents, forbidden files, BUILD_INFO vs HEAD (`--allow-head-diff`), `dirty=false`, exe hash + embedded commit; `--mode normal` extracts (+ UI smoke with `--root`). Re-tested PASS after J9 edits (extract path). Final `--root` run happens in I9/K1/K2.
- **I5 [x] P1 — Clean MSVC staging.** Done: probes moved to `evidence/msvc_probes/`; J3's `--out` now produces clean stages directly.
- **I6 [ ] P1 — Manifest/checksum consistency.** Cross-check zip exe hash == staged exe hash == BUILD_INFO `exe_sha256` for both packages; record both zip hashes here and in release notes. Acceptance: hashes cross-check end-to-end. Evidence: `evidence/i6_hashes.txt`. Dependencies: I9.
- **I7 [ ] P2 — Evaluate reproducible artifacts.** Build twice, compare exe/zip hashes; document what differs (timestamps/paths/PE headers) and what is deterministic. Evidence: `evidence/i7_repro.txt`.
- **I8 [x] P0 — Embed the build commit in the MSVC exe.** Done (`7a5f248`): `build_pc_msvc_full.sh` generates `orf_version.h` (same three defines as `version.cmake`, from `VERSION` + `git rev-parse --short HEAD`) into the shim include dir; `strings dist/.../rfpc.exe` shows `0.8.0 (e34d6b5)`; verifier's exe-commit check now runs for MSVC zips (rebuild required for the packaged exe to carry it — I9).
  - Evidence: `evidence/j1_jobs8.log` (`orf_version.h: ORF_VERSION_TEXT="0.8.0 (e34d6b5)"`), staged-exe strings check.
- **I9 [ ] P0 — Final rebuild of both artifacts from the final clean HEAD.**
  - After the remaining code/tooling tasks land (H4 if it touches `game/`, K5 smoke parser): clean HEAD → **`scripts/make_release.sh --mode normal`** (zig + MSVC builds with `--out`, package both, verify both) → record hashes. This is also J6's acceptance run.
  - Acceptance: both zips' BUILD_INFO commit == final HEAD, `dirty=false`, exe-embedded commits present for **both** toolchains, checksums verify, `verify_release_artifact.sh` PASS without `--allow-head-diff`.
  - Evidence: `evidence/i9_final_build.log` + `evidence/j6_make_release.log`.

### Workstream J — Build/smoke tooling hardening
- **J1 [x] P0 — Make MSVC `--jobs` real.** Done (`7a5f248`): bounded job pool (`pool_begin`/`pool_job`/`pool_finish`) with per-object logs under `$TMP/objlogs/`, atomic result lines, deterministic sorted summaries, first-failure abort before link; zlib/lua loops pooled too. Acceptance met: `--jobs 1` and `--jobs 8` both build `ok=185 fail=0` and link; jobs8 (4 m 50 s) <= jobs1 (5 m 50 s); main log never interleaves. Evidence: `evidence/j1_jobs1.log`, `evidence/j1_jobs8.log`.
- **J2 [x] P0 — Honor `--nice` and `--ionice`.** Done (`7a5f248`): `PRIO` array applied to every compiler/linker/lib child (`cl_invoke`, `run`, shim compiles); unsupported tools reported; observed NI=19 (shell 12 + 10) and ionice class `idle` on a child; log line `prio=nice -n 10 ionice -c 3`. Evidence: `evidence/j1_jobs8.log` header + priority demo in session log.
- **J3 [x] P1 — Add automatic staging/`--out`.** Done (`7a5f248`): `--out DIR` copies the linked exe as `rfpc.exe`, removes stale probe exes, keeps only the generic shader cache out of any prior `run/` state, copies an explicit 9-DLL allowlist + content packs, warns on anything missing. Acceptance met: staged dist passed RF1 + GTR2 quick smokes (`begin=1`, `nan-pose=0`; fresh-state first run needs `--timeout 180` because first-start copy + load exceed 75 s — documented). Evidence: `evidence/j3_stage_smoke_rf1.txt` (fresh-run FAIL at 75 s — kept as timing evidence), `j3_stage_smoke_rf1_run2.txt` (PASS), `j3_stage_smoke_gtr2.txt` (PASS).
- **J4 [x] P1 — Fix smoke parallelism, filters, and log placement.** Done (`96a3974`): (a) `--jobs>1` with >1 case runs cases concurrently, each in its own `run/<name>` via `--run`, seeded with the SPIR-V cache (Wine cannot compile shaders at runtime); results aggregate in case order; (b) `LOGDIR` env-overridable in all three smokes; (c) Xvfb logs moved to `$LOGDIR` and each smoke trap-kills only the Xvfb it started; (d) `--tracks T1,T2` filter (unknown name = exit 2 with hint). Acceptance evidenced: K3 ran 6 cases at `--jobs 3` in 361 s with clean per-case logs; RF1 quick serial PASS; UI smoke PASS after edits. Evidence: `evidence/k3_missing_tracks/`, `j4_rf1_quick_serial.txt`, `j4_ui_smoke_after_edits.txt`.
- **J5 [x] P1 — Fix `tools/simtest/build.sh`.** Done (`4045a5e`): failures propagate; zig/clang 21.1.0 `mbody.c` crash → host-cc fallback with `-lm`; `--cc`/`SIMTEST_CC`. Evidence: `evidence/j5_simtest.log`; `build/simtest_{zig,gcc}.exe`.
- **J6 [~] P1 — Add `scripts/make_release.sh` orchestrator.** Implemented (`87e2a86`): dirty guard (exit 3) → zig build → MSVC build (`--out dist/rfpc_msvc`) → package both → verify both (mode-mapped) → print hashes + BUILD_INFO provenance; `--mode quick|normal|full` (full requires `--root`), `--jobs/--nice/--ionice`, `--skip-build`, `--out-name`, `--allow-dirty`. Arg/help/error paths tested (rc=2 on bad input); shellcheck-clean. **Acceptance run pending = I9** (one clean-tree command producing both verified zips; `--mode quick --skip-build` timing recorded then).
  - Evidence: `evidence/j6_make_release.log` (at I9).
- **J7 [ ] P2 — Audit hardcoded dependency paths.** Done so far: `DEPENDENCIES.md` documents `VS2010_ROOT` (odd machine default noted), `SDK7_X64_LIBS`, `MSVC14_ROOT`, `WINE`, `WINEPREFIX`, `LOGDIR` + smoke `LOGDIR` env override; `--help` on all release scripts. Remaining: actually exercise overrides from a different path; decide/document `build_pc_msvc.sh` (old probe, kept as a quick compile probe — now logs `target=`). Evidence: `evidence/j7_paths.txt`.
- **J8 [~] P2 — Benchmark matrix.** Partial: MSVC from-scratch `--jobs 1` = 350 s vs `--jobs 8` = 289 s (8 cores, includes per-run header-copy setup). Remaining: peak RSS/IO, smoke timings (serial vs parallel), zig build timing; summarize user-relevant numbers in `CAPABILITIES.md`. Evidence: `evidence/j8_bench.txt`.
- **J9 [x] P2 — Shell/tooling hygiene.** Done (`28e2fb0`): **entire surface (`scripts/*.sh`, `.githooks/pre-push`, `tools/simtest/build.sh`) shellcheck-clean at default severity**; `bash -n`/`sh -n` clean; arg validation strict (bad `--mode/--jobs/--nice/--tracks/unknown` → rc=2 with usage) across build/smoke/package/verify/orchestrator; cleanup traps in smokes. Evidence: shellcheck output in session log; commit `28e2fb0`.

### Workstream K — Verification breadth and correctness
- **K1 [ ] P0 — Final RF1 canary on rebuilt artifact + clean extract.** `smoke_rf1_wine.sh --mode quick` and `--mode normal` against the final MSVC zip's clean extract (+ one zig quick regression); assert `Race begins`, `perf drive`, `crash-track=0`, `nan-pose=0`. Evidence: `evidence/k1_rf1_{quick,normal}.txt`. Dependencies: I9.
- **K2 [ ] P0 — Final GTR2 smoke on rebuilt artifact + clean extract.** Quick + normal (3 tracks) on the final MSVC clean extract; same criteria + no player crash-track loop; UI smoke on the extract. Evidence: `evidence/k2_gtr2_{quick,normal}.txt`. Dependencies: I9, H5.
- **K3 [x] P1 — Cover the six missing track variants.** Done (2026-12-10): `--mode full --tracks 3Anderstorp,3Enna,3Monza,3Spa,4Zhuhai,GPHockenheim --jobs 3` — 6/6 evidenced in 361 s; 3 PASS, 3 FAIL with specific documented failures (coordinates, counts, timing; see evidenced state and K11). Coverage is now 34/34 evidenced. Acceptance met via "specific failure documented"; NaN=0 everywhere. **K5 caveat:** K3 ran before the movement assertions existed — its PASS = markers only; rerun the six with the K5 assertions after K12. Evidence: `evidence/k3_missing_tracks/{run.log,summary.txt}` + per-case `gtr2_*_keylines.txt`.
- **K11 [~] P0 — Root-cause the ground holes AND the post-K12 air ejections (3Monza/3Spa/4Zhuhai + Donington/Barcelona/Dubai at race pace).** (Split from K3; promoted after K12.) **Mechanism 1 (green launch) root-caused 2026-12-10 — see below; fix pending. Mechanism 2 (surface holes) still open.** Determine whether the holes are scene HATTarget gaps our build inherits or a build/probe bug: parse `HAT_Dedicated/*.hat` (prebuilt game format, mapped in `knowledge/topics/gtr2-ground-hat.md`) or dump our HAT (`hatdump` test word + `tools/hatcheck.py`) and compare coverage at the Zhuhai hole coordinates (x 6..34, z -34..-3, y≈-302..-305) and the Monza/Spa spots. Acceptance: cause identified with evidence; fix or documented-as-inherited; GTR2 quick+normal pass the crash criteria (`player-crash=0`, crash-track under the loop threshold).
  - **New evidence after K12 (cars now race):** GTR2 normal FAILS the crash criteria — Donington `crash-track=32`, Barcelona `46`, Dubai `player-crash=1` (RF1 at the same pace: `crash-track=0`). Diagnosis so far separates **two mechanisms**:
    1. **Green-launch explosion (Donington/Barcelona):** at the green instant a subset of cars is ejected vertically from their grid slots (y +30..90 m, v 74-231 m/s within 1 s; other cars stay put at y 6.3) — a contact/penetration impulse, RF1 unaffected. The `hatdump` probe (`dist/rfpc/run/hatdump.bin`, `evidence/k11_hatdump.stdout`) verified our HAT heights are CORRECT (grid y -1.5..6.3 matches the built ground) and that the "no triangle covers it" spots at the cars' airborne positions are sky (red herring). First crash per track: Donington t=17.73, Barcelona t=11.85 (1 s after green).
    2. **Track-level holes (K3's original finding, distinct):** Zhuhai's 7 spots (y≈-302..-305), Monza/Spa player hops and Dubai's 4.76 m player hop (y≈30, `up 0.99`) are genuine missing ground at surface level.
  - **Root cause FOUND for mechanism 1 (2026-12-10, `fc466c4`): one car model's placement front.** `bot_make()` places each car via `track_grid()` then `plant()` -> `phys_place_aiw()`, which poses it at `o = P - M*Q` with `q[1] = front_z + aiw_cgz - go[2]` (`physics.c:9540`). **Slot assignment is proven correct** (`gridplace:` shows `set=1 room=9 pl_grid=9`, nine distinct slots 0..8, `gnum` 1..9). But `04004_GT_SALEEN_S7R.car` reports **`front_z = -8.750`** against **-2.254..-2.515** for the other eight cars, so Q is ~6.4 m out: the car is posed at (199.08, 6.53, -182.36) instead of slot 0 (190.108, 5.951, -180.254) — **3.33 m from its neighbour ai0**, inside that car's r≈2.5-2.58 m collision sphere — and at green ai0 goes `v 0.6 -> 25.1 -> 43.5 m/s`, `y 6.33 -> 6.26 -> 8.33 -> 9.41 -> 10.49` over six sim steps with **no `reloc:` and no `incident:` line**, i.e. the contact solver releasing the stored overlap, not the relocator. Stage probes isolate the move to `plant()` (`after_snap (190.108 6.290 -180.254)` -> `after_plant (199.079 6.534 -182.356)`; every other car moves only `(+2.3, -0.02)`). The HAT is **exonerated**: heights correct, winding uniform (43276/43276 negative-y = convention), RF1's grid flagged too (17.5% vs Barcelona 30.0%), `tris_overlap` faithful to the 0.32 m² cut-stage slivers. Detail: `knowledge/topics/gtr2-grid-placement.md`, `knowledge/topics/gtr2-ground-hat.md`.
  - Next: trace `front_z` for that model — `spin.c:5125` whole-model box vs the `feel.ok` `spec_placement 3.3` refinement at `spin.c:5130` (ten named parts) — fix, rebuild, re-run GTR2 normal; then mechanism 2 (the Zhuhai/Monza/Spa/Dubai surface holes), which is separate and still open.
  - Evidence: `evidence/k12_gtr2_normal.txt`, per-case logs `dist/rfpc/run/{donington_viper,barcelona_bmw,dubai_porsche}/log.txt` (carlog at 4 Hz around the green), `evidence/k11_hatdump.stdout` + `dist/rfpc/run/hatdump.bin`, `evidence/k11_ground_holes/`, **`evidence/k11_gridplace3.stdout`, `k11_gridstage.stdout`, `k11_frontz.stdout`, `k11_hatdump_barcelona2.stdout`, `k11_hatdump_rf1.stdout` + `dist/rfpc/run/log.txt`** (placement probes and front_z table).
- **K4 [ ] P1 — Broaden car-class coverage.** Sample 8–10 cars across GT/G2/NGT/NG3/G3 on representative tracks (load, graphics fallback, race start, drive). Evidence: `evidence/k4_cars/`.
- **K5 [x] P1 — Formal AI lap/progress assertion.** Done (2026-12-10): both race smokes now run `carlog` + `fxdrive` (the port's post-green auto-driver, never used by smokes before) and `go_green()` logs a `green: <session> at <t> s` marker (`game/race.c`). Assertions calibrated on RF1 Toban on this host: **green >= 1, AI lap max >= 1 (recorded), AI path >= 2000 m, player (fxdrive) path >= 20 m**, computed from the carlog trajectories in awk. RF1 PASS evidence: `green=1 ai_lap_max=1 ai_path=4593 player_path=368` (`evidence/k5_rf1_assert.txt`). The stationary-cars negative test is GTR2's live state: `green=1 ai_lap_max=0 ai_path=1161 player_path=1` -> FAIL (`evidence/k5_gtr2_assert_negative.txt`). Deviation noted: carlog has **no player lap field** (the player line carries speed only) and a 150 s window is too short for long laps everywhere, so movement paths are the implemented proxy; laps are recorded when they happen. Evidence: `evidence/k5_carlog_probe2.txt`, `k5_rf1_carlog2.txt`, `k5_logprobe.stdout`.
- **K12 [x] P0 — GTR2's field never races after the green (found by K5).** Fixed (2026-12-10, `c7e5f2c`).
  - **Root cause:** GTR2's engine files are `*.eng` and its tyre files `*.tyr` (rFactor uses `.ini`/`.tbc`); the port only looked for rFactor's extensions, so every GTR2 car loaded with **0 kW / 0 N m** (`physics, reading notes: engine not found (X.INI); engine: no RPMTorque point; tyres not found (…); tyres: the port's default compound`) — cars launched at the green (`st=4`, `thr=0.99`, `brk=0`) but never moved until Vehicle Removal retired them; the player's `fxdrive` shifted gears but stayed put. RF1 on the same build raced (AI 3.4-4.8 km, lap 1), which isolated the cause to GTR2's file extensions.
  - **Fix:** `engine_text()` tries `.INI` then `.eng`; the TBC registry collects `*.tbc` and `*.tyr` (same brand match). Formats were verified identical families (`.eng` = `RPMTorque=` lines, `.tyr` = `[SLIPCURVE]`, `.grb` gears already parsed). GTR2 has **no `.rFm` files at all** (series are `SIM_*.gdb`) — noted for rFm-iterating tools.
  - **Verified:** GTR2 quick PASS with the K5 assertions (`green=1 ai_path=3361 player_path=67`, was `1161/1`); RF1 regression PASS unchanged (`ai_path=4717 ai_lap_max=1`); UI quick PASS after the `content.c` change. Full diagnosis and format table: `knowledge/topics/gtr2-car-physics-files.md`.
  - Evidence: `evidence/k12_gtr2_after_fix.txt`, `k12_rf1_regression.txt`, `k12_ui_regression.txt`, `k12_gtr2_normal.txt`, `k12_upsurvey_gtr2*.stdout`, `k5_logprobe.stdout`, `k12_rf1_logprobe.stdout`.
- **K6 [ ] P2 — Performance regression check.** Extract fps/frame-time from normal smoke logs; MSVC vs zig and across tracks; loose threshold for release notes. Evidence: `evidence/k6_perf.txt`.
- **K7 [ ] P2 — Cache/HAT determinism.** Delete `run/cache/ground`, rerun GTR2 Donington: HAT rebuild non-degenerate (29447/40458), cache key changes with terrain data. Evidence: `evidence/k7_hat.txt`.
- **K8 [ ] P2 — Error-path tests.** Missing TDF, texture, corrupt MAS, missing track/vehicle, no-profile: graceful recovery, no crash/loop. Evidence: `evidence/k8_errors/`.
- **K9 [ ] P2 — Sanitizer/UB pass where feasible.** ASan/UBSan on host-buildable units, or document why not. Evidence: `evidence/k9_sanitize.txt`.
- **K10 [ ] P2 — Full 34-track sweep (explicit request only).** `smoke_gtr2_wine.sh --mode full` with no `--tracks` only when the user explicitly asks. Evidence: `evidence/k10_full/`.

### Workstream L — Packaging and runtime completeness
- **L1 [ ] P0 — Final package content audit.** Both final zips: exe + required DLLs, packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini, generic SPIR-V cache; no `run/` state, probe exes, game assets, secrets; manifest inspected. Acceptance: verifier PASS (quick + normal-with-root) + manifest reviewed. Evidence: `evidence/l1_package_audit.txt`. Dependencies: I9, I4.
- **L2 [x] P1 — FFmpeg/Bink decision and docs.** = H6 (done): no video playback; stated in `CAPABILITIES.md`/`docs/WINDOWS_RELEASE.md`/`FEATURES.md`.
- **L3 [ ] P1 — Clarify the shader stack label.** Add "glslang/SPIRV-Tools DLLs are zig-built and dynamically loaded" to BUILD_INFO's `toolchain=` line (both package scripts) and keep `CAPABILITIES.md` in step; no misleading "fully MSVC" claim. Evidence: `evidence/l3_shader_stack.txt`. Dependencies: I9 (repackage).
- **L4 [ ] P2 — Resolve the `SPIRV.dll` discrepancy.** Verified: zig zip ships a 10 KB `SPIRV.dll`; no importer found in `rfpc.exe`, `glslang.dll`, or any `libSPIRV-Tools*.dll`; MSVC zip omits it; the J3 stage allowlist excludes it. Decide: remove from the zig package (after a `--loglevel 2` run without it) or include in both. Evidence: `evidence/l4_spirv.txt`.
- **L5 [ ] P2 — Runtime prerequisites and portability.** Document Vulkan driver, SDL3, static CRT, Wine vs native, shader-cache behavior; clean-extract run on a path with spaces/non-ASCII if feasible. Evidence: `evidence/l5_runtime.txt`.
- **L6 [ ] P2 — License/NOTICE audit.** Recheck bundled DLL licenses (SDL3, glslang, SPIRV-Tools, libstdc++/libgcc/libwinpthread); NOTICE/README cover them. Evidence: `evidence/l6_licenses.txt`.
- **L7 [ ] P2 — Zip structure/size review.** Single top-level folder, sane compression, no duplicates, expected counts (551/550), size recorded. Evidence: `evidence/l7_zip.txt`.
- **L8 [ ] P2 — Final clean-extract run.** Extract both final zips fresh; quick smokes + `verify --mode normal --root`; no dependency on build-tree state. Evidence: `evidence/l8_clean_extract.txt`. Dependencies: I9, K1, K2.

### Workstream M — Documentation and knowledge
- **M1 [~] P0 — Keep this mission doc current.** Rewritten twice today (plan + status); keep updating as tasks close. Acceptance: no completed task remains `[ ]`; no stale blocker remains.
- **M2 [x] P0 — Update `README.md` status.** Done: both stale unchecked items resolved with evidence (writable test copies; GTR2 deltas), added smoke/package/native-check status lines, points at `docs/MISSION.md`.
- **M3 [x] P0 — `AGENTS.md` points at the current mission doc.** Done (session-start pointer, execution protocol, <=8 KiB).
- **M4 [x] P1 — Reconcile `docs/PLAN.md`.** Done: false auto-start and "all 34 swept" claims corrected (`307a336`); coverage statements link here; historical phases marked.
- **M5 [x] P1 — Update `CHANGES.md`.** Done (`99db3e0`): newest-first entry covering provenance/verifier, MSVC embed/pool/priority/staging, smoke parallelism/`--tracks`, orchestrator, simtest fix, 34/34 coverage + ground-hole known issue, docs truth.
- **M6 [x] P1 — Update `FEATURES.md` and `CAPABILITIES.md`.** Done (`585fe10`): menus/profile flow current; planned list truthful (no video, click-through in progress, 6-track caveat removed — now 34/34 with K11 caveat); MSVC section will gain pool/staging lines at I9 if not already stated (verify at M12).
- **M7 [x] P1 — Update `DEPENDENCIES.md`.** Done (`585fe10`): scaffold claims removed; real zig/MSVC/smoke/packaging/end-user dependency sections with env overrides.
- **M8 [x] P1 — Update `docs/WINDOWS_RELEASE.md`.** Done (`585fe10`): stale known-limits replaced (menu/JCA/video/shader-stack/native wording), harness-crash note removed (J5), verify-package section added; native template retained (N3).
- **M9 [x] P1 — Knowledge maintenance.** Done (`99db3e0`): topics `gtr2-mas-gmotormas10.md`, `gtr2-menu-profile-flow.md`, `release-provenance-tooling.md`; `gtr2-ground-hat.md` extended with K3 holes + diagnostic map; INDEX rows/keywords, SUMMARY state fixed, CHANGELOG entry. Indexes <=16 KiB (INDEX 3221 B).
- **M10 [x] P2 — `.github` audit.** Done (`585fe10`): templates now say GTR2 (rFactor kept only where truthful — canary/version); config.yml untouched per plan. Workflows: audited — launcher steps self-skip (`hashFiles('platforms/pc/launcher/ui/Cargo.lock')` absent here) and the build only runs manually on a private repo (`workflow_dispatch || !private`); inherited but sound, left as is.
- **M11 [x] P2 — Repository housekeeping.** Done: `README.md~` removed; `.gitignore` covers `dist/ build/ run/ logs/ *.log *.exe *.dll` + game-asset extensions + `*~`; 818 tracked files scanned, no assets/secrets/binaries.
- **M12 [ ] P0 — Doc checks.** `--mode quick` after edits (frequently PASS), `--mode normal` PASS (2026-12-10, 137 links, 0.124 s); run `--mode full` once at closeout for knowledge-index freshness; fix any errors. Acceptance: all three modes `status=OK`; record elapsed/max RSS.

### Workstream N — External/manual Windows validation (cannot execute here)
- **N1 [!] P0 — Native Windows 10/11 GUI click-through.** Artifact: final `dist/open-gtr2-win64-msvc.zip` (SHA256 verified). Extract; run `rfpc.exe`; select the original GTR2 install (read-only); navigate MAIN MENU → Race Weekend/event → `3Donington` + `03004_GT_VIPER.car` → enter race; confirm no crash/relocation loop; capture screenshots/video + `run/log.txt`. **Use the record template in `docs/WINDOWS_RELEASE.md` ("Native Windows 10/11 GUI validation record").** Acceptance: GUI validated or exact failure recorded. Dependencies: H4 (Wine-side script informs the manual steps), I9.
- **N2 [!] P2 — Optional native Windows build path A.** Validate `platforms/pc/build_pc.ps1` / `docs/OPEN_RFACTOR.md` on a Windows host; record gaps.
- **N3 [x] P1 — Windows validation record template.** Done: template present in `docs/WINDOWS_RELEASE.md` (date, host, OS build, GPU/driver, artifact SHA256, steps, result, evidence paths) and referenced from N1 here.
- **N4 [ ] P2 — PowerShell smoke companion.** Optional `scripts/smoke_windows.ps1` if a Windows host becomes available; no hardcoded paths. Evidence: `evidence/n4_windows_smoke.txt`.

### Workstream O — Closeout
- **O1 [ ] P0 — Gate audit.** Re-read all six gates; attach exact evidence; mark external/manual blockers explicitly. Acceptance: gate table all `Met` or `External blocker`. Evidence: this doc's gate table + `evidence/o1_gate_audit.txt`. Dependencies: all P0 tasks.
- **O2 [ ] P0 — Final commit slices and audit.** Commit in auditable slices; hooks pass; push only if the current prompt requests it (**9 commits currently unpushed**). Acceptance: clean tree; logical history; no secrets/assets.
- **O3 [ ] P0 — Final evidence/report.** Artifact hashes, smoke results, coverage, known limits, external blockers; `CHANGES.md` final touch; concise report to the user. Acceptance: report references real paths/hashes; no unsupported claims.
- **O4 [ ] P1 — Secrets/assets/ignore audit.** Re-scan tracked files and zips for `player_key.txt`, `dht_nodes.txt`, `servers_seen.txt`, game assets, credentials (baseline scan clean). Acceptance: clean scan.
- **O5 [ ] P1 — Final hash/archive record.** Record final zip SHA256 values and sizes here; keep build logs. Acceptance: hashes match `sha256sum -c`.
- **O6 [ ] P2 — Post-mission backlog.** Deferred items: K10 full sweep, FFmpeg/Bink bundling (if ever needed), literal all-MSVC shader stack, native Windows build (N2), performance tuning, broader car classes, sanitizers, ground-hole follow-ups beyond K11. Acceptance: explicit deferred list.

## Completed workstreams A–G (history)
These were completed before the previous rewrite; they remain the audit trail for the current state.

| Workstream | Outcome | Key evidence |
|---|---|---|
| A — Code correctness & cleanup | Reverted unjustified `bake_profile()` gating; gated CrashRecovery diagnostics behind `PORT_CRASH_DEBUG`; corrected `track_nearest_wp()` NaN comparison; fixed GTR2 no-TDF ground; invalidated stale HAT cache. | `bf5f19f`, `2201324`, `cf528b4`; smoke logs. |
| B — Reproducible pure-MSVC build | Two clean from-scratch builds: 185/185 objects, link exit 0; static CRT; no `MSVCR100.dll`. | `evidence/msvc_full_normal_20261209-204228.log`, `dist/rfpc_msvc/rfpc.exe`. |
| C — Packaging | `scripts/package_msvc_release.sh`; complete package contents; 550 entries; checksums; clean-extract run PASS; import audit system DLLs + SDL3 only. | `dist/open-gtr2-win64-msvc.zip`, `.SHA256SUMS.txt`. |
| D — Smoke tooling/breadth | `--dist` overrides; stronger pass criteria; GTR2 normal 3/3, RF1 normal 2/2; zig quick regression; HAT cache fix verified. | `evidence/msvc_normal_smokes.out`, `evidence/*_smoke_*summary*.txt`. |
| E — Documentation/knowledge | Updated CHANGES/README/CAPABILITIES/WINDOWS_RELEASE/DEPENDENCIES/FEATURES and knowledge topics; `check_docs` quick/normal PASS. | `git log`; `knowledge/topics/gtr2-ground-hat.md`, `knowledge/topics/msvc-probe-build.md`. |
| F — Git hygiene | Local commits, no push: `e5e3216`…`73209ec`; tree clean. | `git log --oneline`. |
| G — External/manual | Native Windows GUI validation remains blocked; steps/template recorded. | `docs/MISSION.md`, `docs/WINDOWS_RELEASE.md`. |

## Execution phases — progress
1. **Phase 1 — integrity quick wins (P0):** ~~I8~~ **done**, ~~H6 decision~~ **done**, ~~M1 rewrite~~ **done**.
2. **Phase 2 — tooling (P0/P1):** ~~J1+J2~~ **done**, ~~J3~~ **done**, ~~J4~~ **done**, ~~J6~~ **implemented (acceptance at I9)**, ~~J9~~ **done**; J7 (override test) and J8 (full matrix) remain as P2 polish.
3. **Phase 3 — UI evidence (P1):** ~~H4~~ **done (acceptance PASS)**; H7 remains.
4. **Phase 4 — final rebuild + verification (P0):** **gated on K11** (the crash criteria must pass at race pace); then I9 (dogfood `make_release.sh --mode normal`) → K1/K2 clean-extract smokes + `verify --mode normal --root` → K5 carlog → K11 (as time allows) → I6 hash cross-check → L1/L3/L4 → L8. (K4/K7/K8 P2 slots in here.)
5. **Phase 5 — docs/knowledge (mostly done):** M12's `--mode full` at closeout; M6 final read-through at M12.
6. **Phase 6 — closeout (P0):** O1 gate audit → O2 commit slices → O5 hashes → O3 final report → O4 secrets re-scan → push only on explicit request → O6 backlog.
7. **External (any time a Windows host exists):** N1 (after Phase 4), N2, N4.
8. **Deferred (P2, explicit request or post-mission):** K6, K9, K10, I7, L5–L7.

Do not run the final rebuild (I9) from a dirty tree. Interim test builds are fine, but final artifacts must come from the committed source and carry matching provenance — including the exe-embedded commit for **both** toolchains.

## Evidence index (key current paths)
- H4 click-through: `$HOME/tmp/opencode/evidence/h4_ui_smoke_full3.txt` (acceptance PASS), `gtr2_ui_full_steps/step_01..24.png` (per-step shots), `h4_ui_full_click.stdout`, probe logs `h4_probe*.stdout`/`h4_zig_build*.log`
- H4 regressions: `evidence/k_rf1_quick_after_h4.txt`, `k_gtr2_quick_after_h4.txt`, `h5_ui_quick_after_h4.txt`
- K5 assertions: `evidence/k5_rf1_assert.txt` (RF1 PASS), `k5_gtr2_assert_negative.txt` (GTR2 FAIL, pre-K12), probes `k5_carlog_probe2.txt`, `k5_logprobe.stdout`, `k12_rf1_logprobe.stdout`
- K12 fix: `evidence/k12_gtr2_after_fix.txt` (GTR2 quick PASS), `k12_rf1_regression.txt`, `k12_ui_regression.txt`, `k12_gtr2_normal.txt` (ground ejections = K11), topic `knowledge/topics/gtr2-car-physics-files.md`
- MSVC builds (J1): `$HOME/tmp/opencode/evidence/j1_jobs8.log` (4 m 50 s), `j1_jobs1.log` (5 m 50 s), both `ok=185 fail=0 link_exit=0`
- MSVC stage (J3): `$HOME/tmp/opencode/stage-j1/` + `evidence/j3_stage_smoke_{rf1,rf1_run2,gtr2}.txt`
- K3 six-track run: `$HOME/tmp/opencode/evidence/k3_missing_tracks/{run.log,summary.txt}`
- J4 regressions: `evidence/j4_rf1_quick_serial.txt`, `j4_ui_smoke_after_edits.txt`
- Simtest: `evidence/j5_simtest.log`; `build/simtest_{zig,gcc}.exe`
- Prior cycle: `evidence/i3_msvc_build.log`, `i3_zig_build.log`, `h5_ui_smoke_{quick3,normal2}.txt`, `h3_proftest2.stdout`, `gtr2_ui_menu_{quick,normal}.png`, `evidence/msvc_probes/`
- Packages: `dist/open-gtr2-win64{,-msvc}.zip` + `.SHA256SUMS.txt` (both behind HEAD until I9)
- GTR2 menu definition (read-only): `$HOME/tmp/opencode/game-installs/GTR2Steam/UIData/gtr2ui.mnu`
- HAT diagnostics: `knowledge/topics/gtr2-ground-hat.md`; `tools/hatcheck.py`; `GameData/Locations/HAT_Dedicated/*.hat` (34 prebuilt, unformatted-parse pending K11)

Planned evidence paths use the task prefix convention; add the actual path to each task when it completes.

## Active blockers and risks
- **External/manual:** native Windows 10/11 GUI click-through (N1) and optional native build (N2); no Windows host here. Template wired (N3).
- **Internal, release-blocking:** **K11 (ground-quality ejections at race pace; GTR2 normal smoke fails)**, final rebuild from final HEAD (I9, with J6 acceptance), clean-extract verification (K1/K2/L8), final package audit (L1), doc-check `--mode full` (M12), closeout (O).
- **Technical risks:**
  - `mas_load()` raw-member ownership: avoid freeing pointers into the archive blob; regression-test RF1 classic MAS.
  - Fresh first-start runs copied the install UserData including 4.4 GB of `Log_Dedicated` minidumps (fixed in `2664e7f`: skipped in the copy); first-start timing is now small, but cold-track runs still need generous `--timeout`.
  - Ground holes (K11) may prove to be inherited scene gaps — then the fix is documentation, not code.
  - "Pure MSVC" is only true for the C engine; glslang/SPIRV DLLs are zig-built (L3 documents at I9).
  - Machine-local VS2010/SDK7.1/Wine paths remain (J7 remainder: override test).
  - Full 34-track sweep (K10) only on explicit user request.
- **Scope discipline:** do not mark the mission complete while any gate is unmet; do not push without an explicit current-prompt request (**9 commits unpushed**); do not commit game assets, runtime state, or secrets.

## Definition of done (closeout checklist)
- [ ] Gate 1: final RF1 clean-extract quick+normal PASS (K1).
- [ ] Gate 2: final GTR2 clean-extract quick+normal PASS (K2) — quick already passes post-K12; **K11 must fix the normal-mode crash criteria**; 34/34 coverage recorded (K3 done, K5-rerun after K12); movement assertion in place (K5 done); ground-hole failures documented/ruled (K11).
- [ ] Gate 3: both final zips checksum-verified, content-audited (L1), provenance matches clean HEAD **with exe-embedded commits for both toolchains** (I8 done, I9 pending); hashes cross-checked (I6).
- [ ] Gate 4: native Windows GUI validated or formally recorded as the sole external blocker with template/evidence (N1/N3); Wine-side click-through evidenced (H4).
- [ ] Gate 5: all listed docs/knowledge accurate (M2–M11 done); `check_docs --mode quick`, `normal`, `full` PASS (M12).
- [ ] Gate 6: one-command clean release run reproduces the validated exe (I9 via `make_release.sh`, J6 acceptance); `--jobs`/`--nice`/`--ionice` honored (J1/J2 done); staged output (J3 done).
- [ ] Working tree clean; logical local commits; push only if explicitly requested (9 commits currently unpushed).
- [ ] Final report includes artifact hashes, smoke/coverage results, known limits, and remaining external blocker (O3).
