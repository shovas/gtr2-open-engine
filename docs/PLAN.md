# Plan and status

Plan created from the documentation review; progressed without blocking on decisions (best-judgment decisions recorded).

## Phase 0 — Compliance & safety
- [x] License decision: GPL-3.0-or-later for Open-GTR2 materials; preserve Open-rFactor GPL/NOTICE section-7 obligations on import/adaptation. (`LICENSE`, `NOTICE`, `README.md`)
- [x] Safety ignore rules added (`.gitignore`) for common game assets/binaries/build outputs.
- [ ] Add mechanical pre-commit/CI guard for proprietary/binary patterns when CI/tooling expands.

## Phase 1 — Repo bootstrap mechanics
- [x] `scripts/bootstrap.sh` sets `core.hooksPath=.githooks` and prints local reference paths.
- [x] `scripts/check_docs.py` validates required files, markdown links, and key consistency.
  - Supports `--mode quick|normal|full` (default normal), `--jobs` (default physical cores), `--nice` (10), `--ionice` (3), <=1/sec progress, elapsed/max RSS.
  - Evidence: `python3 scripts/check_docs.py --mode quick` => OK; `--mode normal` => OK.

## Phase 2 — Reference knowledge
- [x] Knowledge skeleton + topics created: `open-rfactor-porting.md`, `local-test-installs.md`, `authoritative-copies.md`, `codebase-strategy.md`.
- [x] Knowledge index/sources/summary/changelog updated.
- [ ] Deep index ISI docs archive / simwiki PDFs / conversion tool internals into topic files (ongoing).

## Phase 3 — Test-install workflow
- [x] `scripts/prepare_test_install.py` validates source and plans/copies writable test installs outside repo (dry-run default; `--execute` required for copy). Evidence: dry-run against `../isimotor/GTR2Steam` resolved source and found `GameData`.
- [ ] Actually create local writable copies of `../isimotor/GTR2Steam` and `../isimotor/RF1Vanilla` (user said later; requires destination choice and disk/time).

## Phase 4 — Strategy / MVP decision
- [x] Decision recorded: import clean Open-rFactor baseline snapshot into this repo, then adapt for GTR2; keep GPL/NOTICE obligations. (`knowledge/topics/codebase-strategy.md`)
- [x] MVP defined: buildable PC baseline, RF1 regression, then GTR2 install/content-loading slice behind explicit port toggles.

## Phase 5 — Engine bring-up (in progress)
- [x] `scripts/import_openrfactor_baseline.sh` prepared (dry-run shows upstream `0.8.0` / `152bfc8`).
- [x] Baseline import executed (Open-rFactor `0.8.0` / `152bfc8` source snapshot imported, `.git` excluded; Open-GTR2-owned docs/license/scripts/knowledge preserved by import script).
- [x] Linux cross-build succeeded (`scripts/build_pc_linux.sh`, ziglang+cmake+ninja, minimal Vulkan SDK headers + glslang DLL): produced `dist/rfpc/rfpc.exe` (PE32+ x64 Windows GUI).
- [x] RF1Vanilla smoke under Wine: rfpc.exe initialized Vulkan (GTX 1060), loaded RF1 content/menu, ran until timeout (evidence: `rfpc_rf1_2.log`).
- [x] GTR2Steam detection/bootstrap (Wine): GTR2 root detected (`gtr2ui.mnu`/`GTR2.exe`), stub menu loaded when no `UI.OSC`, `~Mods Folder Only` disabled for GTR2 loose installs, `.car` vehicles scanned from `GameData/Teams`, GTR2 `.gdb` tracks cataloged without `.scn`. Evidence: autotest boot log shows `catalog: 145 vehicles, 34 tracks ... 145 accepted`, track selected (`3Donington`), then load stops at `SCN not found for ...3Donington.gdb` because GTR2 tracks use binary `.trk` (not rFactor `.scn`).
- [x] GTR2 `.trk` scene loading (real text path): GTR2 `.trk` CUBEASF/SCN-like scenes are loaded as track scenes (not stubbed). Donington evidence: `using GTR2 .trk scene text`, `686/686 meshes`, `collision check: complete ... 167687 triangles ... kept 167687`, `grid 104, pits 52`, then `session: Race begins (type 7, 9 AI)` and repeated `perf drive` with track batches drawn.
- [x] GTR2 vehicle/session bootstrap (minimal): opponent pool fallback for no-rFm added; `.cas` graphics fallback + GameData search added; GMOTORMAS10 (GTR2 `.gtr`) parsing fixed; GTR2 GMT 2.10 parser now reads geometry/indices plus UV streams and material-table texture names/stages. MAS search has a GTR2 fallback for unresolved MAS names.
- [x] GTR2 texture/material resolution and broader smoke coverage (evidenced, Wine autotest): 14 tracks / 3 cars all load real text `.trk` geometry/collision/textures and run drivable race sessions (`Race begins`, repeated `perf drive`, 9 AI cars): Donington+Viper (`210/212 tex`), Barcelona+BMW M3 GTR (`247/247`), Dubai+Porsche 996 Cup (`281/281`), Monza+Porsche 996 Cup (`343/343`), Hockenheim GP+Viper (`403/404`), Spa+BMW M3 GTR (`394/396`), Enna+Porsche 996 Cup (`361/366`), Zhuhai+Porsche 996 Cup (`222/222`), Brno+BMW M3 GTR (`300/302`), Magny-Cours+Viper (`299/299`), Oschersleben 2007+Porsche 996 Cup (`305/308`), Valencia GP+Porsche 996 Cup (`273/289`), Imola 2007+Viper (`543/547`), Estoril+BMW M3 GTR (`378/380`). No failing case found in sampled set. Remaining gaps: some missing cross-ref/shared textures, GTR2 material/shader fidelity.
- [x] Binary `.trk` gap assessed: no binary-like `.trk` files found in GTR2Steam `GameData/Locations` or `../isimotor` scan; sampled GTR2 `.trk` files are text (CUBEASF/comment-style). Loader keeps explicit fallback/stub for true binary `.trk` (unobserved).
- [x] Minimal no-autotest GTR2 bootstrap evidenced (Wine): detects GTR2 install (no `UI.OSC`), loads minimal stub menu, scans catalog (`145 vehicles, 34 tracks`), and (when no `autotest.txt`) auto-selects a default catalog track/vehicle and starts a drivable race session (evidence: Anderstorp+BMW M3 GTR, `Race begins`, repeated `perf drive`). CLI/env selection (`--track/--veh/--race/--drive`, `RFPC_TRACK/RFPC_VEH`) can start a chosen GTR2 track/car without `autotest.txt` (evidence: Barcelona+Porsche 996 Cup). Full original GTR2 UI/mod flow still not implemented (no native GTR2 UI assets/rFm in GTR2Steam).
- [ ] Full Windows toolchain validation (native Windows build).
- [x] RF1Vanilla regression baseline (Wine, autotest race/drive): Toban_Long + form06_01.veh started `session: Race begins (type 7, 9 AI)` and produced repeated `perf drive` frames (track batches/cars drawn). (Not Windows-native.)
- [ ] GTR2 adaptation complete (remaining: real binary-TRK support if needed elsewhere, full GMT UV/material/texture fidelity, GTR2 UI/mod flow, broader track/car coverage).

## Not feasible in this session / environment
- Windows PC build/Vulkan SDK validation (this host is Linux, no Vulkan SDK toolchain configured here).
- Actual game runtime tests (needs Windows + game installs copied to writable location + user-owned assets).
- Network push (only on explicit user request in current prompt). 
