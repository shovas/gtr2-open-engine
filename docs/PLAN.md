# Plan and status

Plan created from the documentation review; progressed without blocking on decisions (best-judgment decisions recorded).

## Phase 0 — Compliance & safety
- [x] License decision: GPL-3.0-or-later for Open-GTR2 materials; preserve Open-rFactor GPL/NOTICE section-7 obligations on import/adaptation. (`LICENSE`, `NOTICE`, `README.md`) **Superseded 2026-12-11:** the user chose Option B — rebase onto Open-rFactor 0.8.1 (`ec971ca`) so the code is MPL-2.0 and docs/knowledge CC BY-SA 4.0 (`docs/MISSION.md` workstream P; `knowledge/topics/upstream-licensing.md`).
- [x] Safety ignore rules added (`.gitignore`) for common game assets/binaries/build outputs.
- [x] Add mechanical pre-commit/CI guard for proprietary/binary patterns when CI/tooling expands. **Done 2026-12-13 (workstream V7):** `scripts/check_tracked_assets.sh` (four rules: R9's game-asset extension list, executable/artifact extensions, binary content outside the `packs/`+`themes/` allowlist, `__pycache__` paths) — runs in `.githooks/pre-commit`, in `ci_preflight.sh`, and by hand; positive + four planted-violation negative tests in `evidence/v7_asset_guard.txt`.

## Phase 1 — Repo bootstrap mechanics
- [x] `scripts/bootstrap.sh` sets `core.hooksPath=.githooks` and prints local reference paths.
- [x] `scripts/check_docs.py` validates required files, markdown links, and key consistency.
  - Supports `--mode quick|normal|full` (default normal), `--jobs` (default physical cores), `--nice` (10), `--ionice` (3), <=1/sec progress, elapsed/max RSS.
  - Evidence: `python3 scripts/check_docs.py --mode quick` => OK; `--mode normal` => OK.

## Phase 2 — Reference knowledge
- [x] Knowledge skeleton + topics created: `open-rfactor-porting.md`, `local-test-installs.md`, `authoritative-copies.md`, `codebase-strategy.md`.
- [x] Knowledge index/sources/summary/changelog updated.
- [ ] Deep index ISI docs archive / simwiki PDFs / conversion tool internals into topic files (ongoing; **first bounded pass 2026-12-14** — both archives mapped with exact paths in `knowledge/topics/isi-simwiki-archives.md`).

## Phase 3 — Test-install workflow
- [x] `scripts/prepare_test_install.py` validates source and plans/copies writable test installs outside repo (dry-run default; `--execute` required for copy). Evidence: dry-run against `../isimotor/GTR2Steam` resolved source and found `GameData`.
- [x] Actually create local writable copies of `../isimotor/GTR2Steam` and `../isimotor/RF1Vanilla` — **done** under `${TMPDIR:-/tmp}/open-gtr2/game-installs/` (the originals stay read-only; every Wine smoke runs from these, see `README.md` status and `knowledge/topics/wine-setup.md`).

## Phase 4 — Strategy / MVP decision
- [x] Decision recorded: import clean Open-rFactor baseline snapshot into this repo, then adapt for GTR2; keep GPL/NOTICE obligations. (`knowledge/topics/codebase-strategy.md`)
- [x] MVP defined: buildable PC baseline, RF1 regression, then GTR2 install/content-loading slice behind explicit port toggles.

## Phase 5 — Engine bring-up (bring-up complete; its two unchecked items below are U1 and workstream Y)
- [x] `scripts/import_openrfactor_baseline.sh` prepared (dry-run shows upstream `0.8.0` / `152bfc8`).
- [x] Baseline import executed (Open-rFactor `0.8.0` / `152bfc8` source snapshot imported, `.git` excluded; Open-GTR2-owned docs/license/scripts/knowledge preserved by import script).
- [x] Linux cross-build succeeded (`scripts/build_pc_linux.sh`, ziglang+cmake+ninja, minimal Vulkan SDK headers + glslang DLL): produced `dist/rfpc/rfpc.exe` (PE32+ x64 Windows GUI).
- [x] RF1Vanilla smoke under Wine: rfpc.exe initialized Vulkan (GTX 1060), loaded RF1 content/menu, ran until timeout (evidence: `rfpc_rf1_2.log`).
- [x] GTR2Steam detection/bootstrap (Wine): GTR2 root detected (`gtr2ui.mnu`/`GTR2.exe`), stub menu loaded when no `UI.OSC`, `~Mods Folder Only` disabled for GTR2 loose installs, `.car` vehicles scanned from `GameData/Teams`, GTR2 `.gdb` tracks cataloged without `.scn`. Evidence: autotest boot log shows `catalog: 145 vehicles, 34 tracks ... 145 accepted`, track selected (`3Donington`), then load stops at `SCN not found for ...3Donington.gdb` because GTR2 tracks use binary `.trk` (not rFactor `.scn`).
- [x] GTR2 `.trk` scene loading (real text path): GTR2 `.trk` CUBEASF/SCN-like scenes are loaded as track scenes (not stubbed). Donington evidence: `using GTR2 .trk scene text`, `686/686 meshes`, `collision check: complete ... 167687 triangles ... kept 167687`, `grid 104, pits 52`, then `session: Race begins (type 7, 9 AI)` and repeated `perf drive` with track batches drawn.
- [x] GTR2 vehicle/session bootstrap (minimal): opponent pool fallback for no-rFm added; `.cas` graphics fallback + GameData search added; GMOTORMAS10 (GTR2 `.gtr`) parsing fixed; GTR2 GMT 2.10 parser now reads geometry/indices plus UV streams and material-table texture names/stages. MAS search has a GTR2 fallback for unresolved MAS names.
- [x] GTR2 texture/material resolution and broader smoke coverage (evidenced, Wine autotest): GTR2Steam `.gdb` track variants swept with Viper load real text `.trk` geometry/collision/textures and run drivable race sessions (`Race begins`, repeated `perf drive`, 9 AI cars). At this phase's time 28 of the 34 had recorded evidence; **V4 (2026-12-13) later completed the sweep — all 34 raced, 30/34 PASS, the four failures triaged as inherited content gaps** (`docs/MISSION_ARCHIVE.md`, V4; current state in `docs/MISSION.md`). Additional cars sampled earlier (BMW M3 GTR, Porsche 996 Cup) also pass on representative tracks. Remaining gaps: some missing cross-ref/shared textures, GTR2 material/shader fidelity.
- [x] Binary `.trk` gap assessed: no binary-like `.trk` files found in GTR2Steam `GameData/Locations` or `../isimotor` scan; sampled GTR2 `.trk` files are text (CUBEASF/comment-style). Loader keeps explicit fallback/stub for true binary `.trk` (unobserved).
- [x] Minimal no-autotest GTR2 bootstrap evidenced (Wine): detects GTR2 install, loads its menu from `UIData/gtr2ui.mnu` and its UIData archives, scans catalog (`145 vehicles, 34 tracks`); with no profile it opens GTR2's forced profile popup. It does NOT auto-select a track and start a race on its own (an earlier claim to the contrary was wrong; the menu is what a no-autotest start shows). CLI/env selection (`--track/--veh/--race/--drive`, `RFPC_TRACK/RFPC_VEH`) can start a chosen GTR2 track/car without `autotest.txt` (evidence: Barcelona+Porsche 996 Cup). GTR2 UI/mod flow: H3/H4 closed in `docs/MISSION_ARCHIVE.md`; the mod flow end to end is now task Y2 in `docs/MISSION.md`.
- [ ] Full Windows toolchain validation (native Windows build).
- [x] RF1Vanilla regression baseline (Wine, autotest race/drive): Toban_Long + form06_01.veh started `session: Race begins (type 7, 9 AI)` and produced repeated `perf drive` frames (track batches/cars drawn). (Not Windows-native.)
- [ ] GTR2 adaptation complete (**track/car coverage DONE 2026-12-14**: all 34 install tracks raced — V4, 30/34 with the four failures triaged as inherited content gaps — and all 145 `.car` files raced on a reference track with 145/145 passing after re-runs — W1/W2; `--cars all` is the re-run command). Remaining: ~~full GMT UV/material/texture fidelity~~ — **the gap list closed 2026-12-15** (Y1 dispositioned every A/B/C row in `evidence/y1_fidelity_gaps.md`; AE1 then decoded the material tail and verified it against the gate smokes — what remains is pixel-level parity, which needs a capture host); GTR2 mod flow's **archive half proven** (Y2, 2026-12-14 — `knowledge/topics/gtr2-mod-flow.md`), its UI half needs the absent launcher (R7). **Binary-TRK: not needed for any locally available content — decided 2026-12-14 (Y3)**, 380 `.trk` files scanned (34 test-install + 346 `isimotor` library), **0 binary** (all ASCII scene-text/CUBEASF banners; RF1Vanilla and agentshare hold none) — `evidence/y3_trk_scan.txt`; the stub at `game/track.c:1464` stays as the contingency for mod content that does not exist locally yet.

## Not feasible in this session / environment
- Windows PC build/Vulkan SDK validation (this host is Linux, no Vulkan SDK toolchain configured here).
- Actual game runtime tests **on a native Windows host** — the Linux/Wine runtime tests run routinely from the writable copies since PLAN:23; what remains is the Windows host itself (U1).
- Network push (only on explicit user request in current prompt). 
