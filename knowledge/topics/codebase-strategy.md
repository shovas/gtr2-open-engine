# Codebase strategy (decision)

## Decision (2026-12-08)
Use **Option B+: import a clean Open-rFactor baseline snapshot into this repo, then adapt for GTR2** (fork-structured in git history, but not a live GitHub fork workflow).

### Why
- Open-rFactor is the proven parent engine; rebuilding from scratch wastes evidence already encoded there.
- A snapshot import gives a buildable baseline and keeps Open-GTR2 history auditable in one repo.
- We can still diff against `../Open-rFactor` (canonical local reference) and selectively port upstream fixes.

### Rejected / deferred
- **Live fork tracking as primary workflow**: useful later, but this workspace already has a local reference repo and no upstream PR flow.
- **Minimal reimplementation**: too slow/risky given Open-rFactor already solves most engine concerns.

## Compliance requirements (must do during import)
- **Adopt the licence the upstream version carries** — MPL-2.0 for the code (Open-rFactor 0.8.1 `ec971ca`, merged 2026-12-11), CC BY-SA 4.0 for docs/knowledge — and preserve Open-rFactor NOTICE section-7 terms. (Was "keep GPL-3.0-or-later" while the baseline was 0.8.0; superseded by Option B, `upstream-licensing.md`.)
- Preserve "Open-rFactor, by retromodding90" attribution and upstream URL in notices/docs/about.
- Mark Open-GTR2 as modified/different (name/notices/docs); do not present as Open-rFactor release. **Done 2026-12-11:** `game/project.h`'s `PROJECT_MODIFIED` is `Open-GTR2` — the log opens `Open-GTR2, modified from Open-rFactor, ...` (NOTICE 7(b)/(c); verified by rebuild + RF1 quick smoke). Note: upstream relicensed 0.8.1+ to MPL-2.0; our 0.8.0 baseline was GPL until the 2026-12-11 rebase merged 0.8.1 and the tree became MPL-2.0 — see `upstream-licensing.md`.
- Record imported upstream version/commit in `CHANGES.md` and knowledge.

## MVP (proposed 2026-12-08 — **ACHIEVED**; kept as the historical record)
1. Buildable PC baseline from imported Open-rFactor code (Windows toolchain). **→ done (zig cross-build + local pure-MSVC under Wine).**
2. Run against RF1Vanilla copy as regression baseline. **→ done (the RF1 race/drive smokes; still the standing control).**
3. Add GTR2 install detection/content loading slice (read-only `../isimotor/GTR2Steam` copy) behind explicit port toggles. **→ done.**
4. Reach menu / basic session load for GTR2 evidence capture. **→ done, and far past it: GTR2's own menus/profile flow load, the click-through reaches a race, all 34 tracks and 145 cars have raced; the release mission closed at `23394cd` (`docs/MISSION_ARCHIVE.md`).**

## First GTR2 deltas to investigate
- Root marker/config differences (`UIData/UI.OSC` vs GTR2 layout), executable/config naming.
- Content/package differences (`.gtr`/`.scn`/track formats, vehicle `.veh`/`.hdv` expectations, MAS usage).
- UI/menu assets and strings.
- Physics/AI constants only after evidence (do not guess). 

## Verification for import phase
- `python -I tools/check_build.py` / PC build per Open-rFactor docs passes on Windows.
- RF1 smoke/regression still works.
- GTR2 copy loads to first observable milestone with logs/evidence.