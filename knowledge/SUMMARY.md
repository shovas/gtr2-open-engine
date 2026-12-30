# Knowledge Summary

## Project state (verified)
- Open-GTR2 builds and packages real Windows binaries today: Linux zig cross-build + local pure-MSVC build under Wine, Wine-validated RF1/GTR2 race smokes and a GTR2 UI smoke, two verified release zips with truthful provenance.
- Goal: clean-room port of `../Open-rFactor` targeting GTR2 (ISI/SimBin 2006), reading a user-owned GTR2 install (read-only). Current plan/status: `../docs/MISSION.md`.

## Key facts
- Parent reference: `../Open-rFactor` (Open-rFactor 0.8.0, GPL-3.0-or-later, PC build via Windows/CMake/zig/ninja/Vulkan SDK; common game code in `game/`, PC platform in `platforms/pc/`).
- Local resource pools: `/home/agentshare` (curated docs/tools/decomp research) and `../isimotor` (large external-mount ISI game/tool corpus including `GTR2Steam`, `RF1Vanilla`, `GTLSteam`, `Race07*`, conversion tools). See `docs/AGENTSHARE.md`, `docs/ISIMOTOR.md`.
- Hard constraints: clean-room only; no game asset/binary redistribution; relative paths by default; machine-local absolute paths (`../Open-rFactor`, `/home/agentshare`, `../isimotor`) documented as exceptions.
- Starting poses come from the binary AIW's `[GRID]` (not the `.grd`); slot assignment across all four `grid_of_slot` builders is verified correct. The K11 green-launch impulse was traced to a single scalar: one car model's `front_z = -8.750` vs `-2.25..-2.52` for the rest, which displaces its placement pose ~6.4 m (`topics/gtr2-grid-placement.md`).
- Evidence paths: tracked summaries under `evidence/` are repository files; private raw bundles live under `../open-gtr2-evidence/` or `${TMPDIR:-/tmp}/open-gtr2/evidence/` and are not committed.
- Headless experiments need `drive` in `autotest.txt` or cars never leave the garage, and each run rotates away the oldest `log_3.txt` — copy evidence out before re-running (`topics/autotest-log-forensics.md`).
- AL2 renderer matrix (2026-12-27): Open-GTR2’s matched 60-frame 1–2 s race span measured 28.6 FPS on GTX 1060/Vulkan vs 3.1 FPS on llvmpipe at 1280x720; use hardware Vulkan for AM rendering comparisons. Original GTR2 WineD3D is stopped at Wine’s zero-video-memory GTR2Config gate on the current Xvfb; no original WineD3D gameplay timing is claimed (`topics/wine-first-windows-testing.md`, `../open-gtr2-evidence/al2_renderer_matrix_20261227/renderer_matrix_20261227.md`).
- AR3 bounded benchmark adapter (2026-12-27): the existing `perf_bench.py` runs through Wine with path conversion and explicit environment; three same-case repeats measured 35.301 ms/frame mean, 0.343 ms sample SD. This is Wine/Linux-only and preserves AI6's no-mandatory-performance-gate decision (`topics/wine-first-windows-testing.md`, `../open-gtr2-evidence/perf_bench_wine_ar3_20261227/adapter_run.md`).

- Original GTR2 replay output (2026-12-30): one completed 4Imol Race Weekend wrote a new HOT LAP `.Vcr` and changed its session `.Vcr`; both gzip streams passed the structural 1.05 probe. This is an output route, not port playback or class-6 semantic proof (`topics/gtr2-replay.md`).

## Decisions (2026-12-08)
- License baseline: **MPL-2.0 for the code and CC BY-SA 4.0 for docs/knowledge** since the 2026-12-11 rebase onto Open-rFactor 0.8.1 (Option B, `topics/upstream-licensing.md`); the original 2026-12-08 decision was GPL-3.0-or-later and applied until then. Upstream attribution/NOTICE obligations preserved either way (`LICENSE`, `NOTICE`).
- Codebase strategy: import clean Open-rFactor baseline snapshot into this repo, then adapt for GTR2 (see `topics/codebase-strategy.md`).
- MVP (historical record — **achieved**): buildable PC baseline, RF1 regression, then GTR2 install/content-loading slice behind explicit port toggles; the release mission closed at `23394cd` and GTR2 now races all 34 tracks and all 145 cars (`../docs/MISSION.md`, `topics/codebase-strategy.md`).

## Open questions (live)
- ~~A two-instance multiplayer race on this host (AA2)~~ **resolved 2026-12-16: both instances raced** (`topics/multiplayer-state.md`, `docs/MISSION.md` AA2); ~~the netsim trial (AA3)~~ **also done 2026-12-16** — the race survived +60 ms / 2 % loss through the relay. Still open there: natsim/netgap/netdht, two-PC/Internet.
- Whether Zhuhai's 0.83 m grid drop is correct-by-content or a missing raised floor - `topics/gtr2-ground-hat.md`.
- Whether GTR2Steam holds mods/custom content beyond stock (Y2 packed only a stock car) - `topics/local-test-installs.md` (the stock install has **no `Mods/` directory**, checked 2026-12-15; a pristine-stock diff still has no reference).

## Resolved (was open)
- ~~The f64 + SC-fix run at the gate protocol was never made~~ **Made and settled (2026-12-12 record, re-checked 2026-12-15):** the run was executed at gate-2 protocol and is what settled the question — `1/7/0 — 3/3 PASS` vs byte 8's `15/2/17`, table in `topics/gtr2-ground-hat.md`; the field is live in `game/track.c:1354` (`memcpy(&y, r + 4, 8)`). The topic's old "honest caveat" and its Remaining line were stale and are corrected.
- ~~Exact first GTR2-vs-rF1 deltas~~ **Largely answered 2026-12-11..14** by `topics/gtr2-car-physics-files.md`, `topics/gtr2-menu-profile-flow.md`, `topics/gtr2-grid-placement.md`, `topics/gtr2-ground-hat.md` (evidence collected from `GTR2Steam`).
- ~~When/where to create writable local copies of `../isimotor/GTR2Steam` and `../isimotor/RF1Vanilla` (outside git).~~ **Resolved:** they exist under `${TMPDIR:-/tmp}/open-gtr2/game-installs/` (every Wine smoke runs from them; `docs/PLAN.md` Phase 3 ticked, `topics/wine-setup.md` "Writable game copies").
- ~~Which duplicate local tool repo copies are authoritative for edits.~~ **Resolved as a default:** every duplicate is **read-only** unless a copy is explicitly designated in a recorded decision (`topics/authoritative-copies.md`); nothing is edited in a duplicate by default.
