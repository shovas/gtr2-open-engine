# Knowledge Summary

## Project state (verified)
- Open-GTR2 is a bootstrap documentation/scaffold repo; no engine source/build scripts yet.
- Goal: clean-room port of `../Open-rFactor` targeting GTR2 (ISI/SimBin 2006), reading a user-owned GTR2 install (read-only).

## Key facts
- Parent reference: `../Open-rFactor` (Open-rFactor 0.8.0, GPL-3.0-or-later, PC build via Windows/CMake/zig/ninja/Vulkan SDK; common game code in `game/`, PC platform in `platforms/pc/`).
- Local resource pool: `/home/agentshare` contains ISI docs/tools, GTR2 conversion/runtime tools, simwiki files, and `gtr2.1` decomp/rebuild research (reference-only; not clean-room source).
- Hard constraints: clean-room only; no game asset/binary redistribution; relative paths by default; machine-local absolute paths (`../Open-rFactor`, `/home/agentshare`) documented as exceptions.

## Open questions / next decisions
- MVP scope for Open-GTR2 (first playable GTR2 path vs. menu/content parity).
- How to structure the Open-GTR2 codebase relative to Open-rFactor (fork/copy-in/adapt) while preserving GPL/NOTICE obligations.
- Which GTR2 format/behavior deltas vs rFactor 1 must be handled first (content loading, vehicle/track formats, UI, physics constants). 
