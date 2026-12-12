# Sources

| Source | Type | Description | Authority / notes | Status |
|---|---|---|---|---|
| `../Open-rFactor/` | local git repo | Open-rFactor engine source (v0.8.0, `main`, `152bfc8`) | Primary implementation reference; GPL-3.0-or-later at that commit (upstream's 0.8.1 `ec971ca`, which Open-GTR2 merged, is MPL-2.0). Read-only. | Indexed (high-level): see `../docs/OPEN_RFACTOR.md` |
| `/home/agentshare/isimotor/Open-rFactor/` | local git repo (public upstream clone) | Open-rFactor at **0.8.1** (`ec971ca`, tag `v0.8.1`): MPL-2.0 `LICENSE`/`NOTICE`, rewritten `THIRD_PARTY_NOTICES.md` | **Primary authority for upstream's relicensing** (0.8.0 stays GPL per its NOTICE); read-only; updated perms 2026-12-11 | Examined (2026-12-11): see `topics/upstream-licensing.md` |
| `$HOME/tmp/opencode/reference/Open-rFactor/` | local git clone | Same public upstream cloned on this host (`github.com/retromodding90/Open-rFactor`, HEAD `ec971ca`) | Convenience read-only copy for diffs (`152bfc8..ec971ca`) | Examined (2026-12-11) |
| `$HOME/tmp/opencode/wtcced/` (from `aluigi.altervista.org/papers/wtcced.zip`) | third-party source archive | wtcced 0.3.5 — origin of our JCA Blowfish tables | Authoritative for their licence: GPL-2.0-or-later headers in `wtcced.c`/`utils.c`; Schneier/di-mgt "may be freely distributed" note in `blowfish.c` | Examined (2026-12-11) |
| `../Open-rFactor/README.md` | doc | Build/run/features/constraints | Authoritative for project claims/build entry point | Examined |
| `../Open-rFactor/docs/CONTRIBUTING.md` | doc | Contribution/CI/check policy | Authoritative | Examined |
| `../Open-rFactor/cmake/sources.cmake` | build config | Canonical source lists/PC compile defs | Authoritative | Examined |
| `/home/agentshare/` | local dir | Shared GTR2/ISI research/tooling resources | Machine-local, read-only; mixed licenses/clean-room risk (notably `gtr2.1`) | Indexed (map): see `../docs/AGENTSHARE.md` |
| `/home/agentshare/gtr2.1/AGENTS.md`, `README.md` | docs | GTR2 decomp/recompile project notes | Reference-only evidence; NOT clean-room source | Examined (summary only) |
| `/home/agentshare/gtr2-agent-tools/README.md` | doc | GTR2 runtime automation toolkit | Reference for evidence capture workflows | Examined (summary only) |
| `/home/agentshare/gtr2-agent-conv/AGENTS.md` | doc | ISIMotor->GTR2 conversion scripts | Reference for format conversion research | Examined (summary only) |
| `/home/agentshare/isimotor/ISI-Documentation-Archive/` | docs | ISI format/physics/graphics/sounds docs | Primary ISI-family reference | Located, not deeply indexed |
| `/home/agentshare/simwiki-files/` | docs/PDFs | GTR2 manuals/setup/modding guides | Useful behavior/format reference | Located, not deeply indexed |
| `../isimotor` (`/sb4tbusb/agent-assets/isimotor`) | local asset library (symlink) | Large ISI-motor corpus: GTR2Steam/RF1Vanilla/GTL/Race07 installs, rfactortools, conversion tools, docs, quickbms, scratch | Machine-local, read-only, root-owned, external mount; proprietary game assets present | Indexed (catalog): see `../docs/ISIMOTOR.md` |
| `../isimotor/GTR2Steam/` | game install | Primary GTR2 target reference (stock install layout) | Read-only; proprietary assets | Top-level examined: `knowledge/topics/local-test-installs.md` |
| `../isimotor/RF1Vanilla/` | game install | rFactor 1 reference install | Read-only; proprietary assets | Top-level examined: `knowledge/topics/local-test-installs.md` |
| `../isimotor/GTR2Steam/GameData/Locations/*/*.AIW` and `../isimotor/RF1Vanilla/.../Toban_Long_24.AIW` | game data (binary + embedded text) | Track AIW: `[GRID]` start poses (`GridIndex`/`Pos`/`Ori`), `[ALTGRID]`, racing line, AI parameters | Authoritative for grid/layout evidence; used as GTR2-vs-RF1 control; read-only proprietary | Examined: `[GRID]` of `3Barcelona.AIW` (35+ slots, no `[ALTGRID]`) and Toban's 22 slots — `knowledge/topics/gtr2-grid-placement.md` |
