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

## Phase 5 — Engine bring-up (blocked/next)
- [x] `scripts/import_openrfactor_baseline.sh` prepared (dry-run shows upstream `0.8.0` / `152bfc8`).
- [x] Baseline import executed (Open-rFactor `0.8.0` / `152bfc8` source snapshot imported, `.git` excluded; Open-GTR2-owned docs/license/scripts/knowledge preserved by import script).
- [ ] Build on Windows toolchain (CMake/zig/ninja/Vulkan SDK) per Open-rFactor docs.
- [ ] RF1Vanilla regression baseline.
- [ ] GTR2Steam adaptation slice with evidence.

## Not feasible in this session / environment
- Windows PC build/Vulkan SDK validation (this host is Linux, no Vulkan SDK toolchain configured here).
- Actual game runtime tests (needs Windows + game installs copied to writable location + user-owned assets).
- Network push (only on explicit user request in current prompt). 
