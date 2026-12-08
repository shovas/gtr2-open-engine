# Knowledge Summary

## Project state (verified)
- Open-GTR2 is a bootstrap documentation/scaffold repo; no engine source/build scripts yet.
- Goal: clean-room port of `../Open-rFactor` targeting GTR2 (ISI/SimBin 2006), reading a user-owned GTR2 install (read-only).

## Key facts
- Parent reference: `../Open-rFactor` (Open-rFactor 0.8.0, GPL-3.0-or-later, PC build via Windows/CMake/zig/ninja/Vulkan SDK; common game code in `game/`, PC platform in `platforms/pc/`).
- Local resource pools: `/home/agentshare` (curated docs/tools/decomp research) and `../isimotor` (large external-mount ISI game/tool corpus including `GTR2Steam`, `RF1Vanilla`, `GTLSteam`, `Race07*`, conversion tools). See `docs/AGENTSHARE.md`, `docs/ISIMOTOR.md`.
- Hard constraints: clean-room only; no game asset/binary redistribution; relative paths by default; machine-local absolute paths (`../Open-rFactor`, `/home/agentshare`, `../isimotor`) documented as exceptions.

## Open questions / next decisions
- MVP scope for Open-GTR2 (first playable GTR2 path vs. menu/content parity).
- How to structure the Open-GTR2 codebase relative to Open-rFactor (fork/copy-in/adapt) while preserving GPL/NOTICE obligations.
- Which GTR2 format/behavior deltas vs rFactor 1 must be handled first (content loading, vehicle/track formats, UI, physics constants).
- When to copy in runnable local test copies of `../isimotor/GTR2Steam` and `../isimotor/RF1Vanilla` (most pertinent game folders); keep originals read-only and assets out of git. 
