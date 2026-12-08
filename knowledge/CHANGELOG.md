# Knowledge Changelog

## 2026-12-08 12:45:00 -0500

- Recorded GTR2 runtime progress: text `.trk` (CUBEASF/SCN-like) scenes now loaded as real track geometry; GTR2 GMT parser sets `file_tris` so collision check completes.
- Evidence (Wine autotest, 3Donington): 686/686 meshes, 167687 collision triangles kept, grid 104/pits 52, `session: Race begins (type 7, 9 AI)`, repeated `perf drive` with track batches drawn.
- RF1 regression evidence (Wine autotest, Toban_Long/form06_01.veh): race begins and repeated `perf drive` frames.
- Remaining: binary-TRK support (if encountered), GTR2 GMT UV/material/texture fidelity, GTR2 UI/mod flow, broader coverage, Windows-native validation.

## 2026-12-08 11:28:51 -0500

- Added topics: `open-rfactor-porting.md`, `local-test-installs.md`, `authoritative-copies.md`, `codebase-strategy.md`.
- Recorded codebase/license/MVP decision and local test-copy workflow (GTR2Steam/RF1Vanilla).
- Recorded baseline import: Open-rFactor `0.8.0` (`152bfc8`) snapshot imported into repo (Open-GTR2-owned files preserved).

## 2026-12-08 11:16:50 -0500

- Indexed `../isimotor` (`/sb4tbusb/agent-assets/isimotor`) as a local ISI-motor asset corpus; added `../docs/ISIMOTOR.md` catalog and updated index/sources/summary.

## 2026-12-08 11:08:10 -0500

- Created initial knowledge base skeleton (`INDEX.md`, `SUMMARY.md`, `SOURCES.md`, `topics/`).
- Indexed high-level findings for `../Open-rFactor` (see `../docs/OPEN_RFACTOR.md`) and `/home/agentshare` (see `../docs/AGENTSHARE.md`).
- Recorded bootstrap project state, constraints, and open questions.
