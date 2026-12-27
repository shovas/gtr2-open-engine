# Open-GTR2

Open-GTR2 is an open-source port of [Open-rFactor](https://github.com/retromodding90/Open-rFactor) targeting **GTR 2 - FIA GT Racing Game** (ISI/SimBin, 2006) instead of rFactor 1.

The engine builds and runs on Windows x64 (a local pure-MSVC build under Wine, and a zig cross-build): GTR2 and rFactor 1 both load tracks and run race sessions, and GTR2's own menus now load from its UIData archives. Current work is the next-steps plan in [docs/MISSION.md](docs/MISSION.md) — the round-3 plan (workstreams AF–AK: upstream sync, evidence durability, sweep findings, verification depth, tooling/CI hardening, closeout) plus the carried-open tasks (AE1's GMT-decode verification, benchmarks, multiplayer PoCs) — which also holds the current evidenced state.

## About Shovas

I'm Shovas and I do a lot of things around tech, software, web, video games, modding, and more.

Visit my site to see what I'm up to:

https://www.shovas.ca/

“For God so loved the world that he gave His one and only Son,
that whoever believes in Him shall not perish but have eternal life.”
– John 3:16, Holy Bible. Visit https://selah.ca/free-gift to learn more.

## Support My Work

You can help support my work or just show your appreciation by PayPal, Ko-fi, Buymeacoffee.com, Liberapay, Bitcoin, Litecoin, Dogecoin, or Ripple.

Visit https://www.shovas.ca/wiki/Support to support me.

Thank you!

## Status

- [x] Repository initialized
- [x] Open-rFactor reference documented
- [x] Local `/home/agentshare` and `../isimotor` resource maps documented
- [x] License/NOTICE baseline established (MPL-2.0 for the code since the Open-rFactor 0.8.1 rebase, CC BY-SA 4.0 for docs/knowledge; upstream attribution/modified-version obligations recorded)
- [x] Bootstrap/doc-check tooling added (`scripts/bootstrap.sh`, `scripts/check_docs.py`)
- [x] Initial knowledge topics and codebase/MVP decision recorded
- [x] Open-rFactor `0.8.0` (`152bfc8`) baseline source snapshot imported (Open-GTR2 docs/license/scripts preserved)
- [x] Stand up a buildable PC baseline (Linux cross-build via zig, and a local pure-MSVC probe build under Wine)
- [x] Create writable local test copies of `../isimotor/GTR2Steam` and `../isimotor/RF1Vanilla` (under `${TMPDIR:-/tmp}/open-gtr2/game-installs/`; the originals stay read-only)
- [x] Identify/implement first GTR2-specific deltas with evidence (GTR2 `.trk` scenes, `GMOTORMAS10` archives, no-TDF ground fix, GTR2 menus + profile flow, packaging)
- [x] RF1 and GTR2 race/drive smokes pass under Wine (`session: Race begins`, `perf drive`, `nan-pose=0`; RF1 `crash-track=0`, GTR2 `player-crash=0` with the crash count under the loop threshold — AI cars are still occasionally relocated by known track-surface holes, tracked (K11 closed) in [knowledge/topics/gtr2-ground-hat.md](knowledge/topics/gtr2-ground-hat.md), where the remaining holes are recorded as inherited content gaps)
- [x] Two Windows release zips (zig cross-build + pure-MSVC) with checksums and truthful `BUILD_INFO` provenance
- [ ] Native Windows 10/11 GUI click-through (needs a Windows host — template in [docs/WINDOWS_RELEASE.md](docs/WINDOWS_RELEASE.md))
- [x] Final release rebuild + verification from the final committed HEAD (tracked in [docs/MISSION.md](docs/MISSION.md) as V8 — rebuilt and verified after the session's last commit, `evidence/v8_closeout.txt`)

See [docs/MISSION.md](docs/MISSION.md) for the current plan and evidenced state; [docs/PLAN.md](docs/PLAN.md) is the historical working plan.

## Project principles (inherited from Open-rFactor)

- **Clean-room, evidence-based porting.** Behavior comes from observable game behavior, file formats, telemetry, and legally owned copies — not copied original source code.
- **Read-only source game installs.** The port should read an existing user-owned GTR2 installation; never modify or redistribute original game assets.
- **Determinism over "feel".** When behavior differs from the original, fix toward the original with evidence; prefer reproducible checks.
- **Feature toggles are explicit.** Open-rFactor gates port additions in `game/port.h`; keep that discipline for GTR2-specific additions.

## Reference material

- [docs/OPEN_RFACTOR.md](docs/OPEN_RFACTOR.md) — thorough documentation of the local `../Open-rFactor` codebase (architecture, build, commands, layout, constraints).
- [docs/AGENTSHARE.md](docs/AGENTSHARE.md) — map of `/home/agentshare` resources relevant to GTR2/Open-GTR2 work.
- [docs/ISIMOTOR.md](docs/ISIMOTOR.md) — map of local `../isimotor` ISI-motor asset library (game installs, tools, docs; external-mount symlink).
- Local Open-rFactor checkout: `../Open-rFactor` (git: `https://github.com/retromodding90/Open-rFactor`, `main`).

## Repository layout (current)

| Path | Purpose |
|---|---|
| `README.md` | Project overview and status |
| `AGENTS.md` | High-signal instructions for coding agents working in this repo |
| `docs/AGENT_EXECUTION_DISCIPLINE.md` | Working discipline for those agents (strategy, review triggers, evidence, escalation) |
| `scripts/` | Bootstrap/check tooling (`bootstrap.sh`, `check_docs.py`) |
| `docs/OPEN_RFACTOR.md` | Open-rFactor reference notes |
| `docs/AGENTSHARE.md` | `/home/agentshare` resource map |
| `docs/ISIMOTOR.md` | `../isimotor` ISI-motor asset library map |
| `docs/MISSION.md` | Current mission, gates and task plan (the source of truth) |
| `docs/PROGRESS_REPORTING.md` | Progress metric definitions and report command |
| `docs/PLAN.md` | Working plan and status |
| `knowledge/` | Persistent project memory (index/summary/sources/topics/changelog) |

## Legal / safety notes

- Do **not** copy proprietary GTR2/rFactor assets, binaries, or decompiled original source into this repository.
- GTR2 and rFactor content must come from a user's own legally obtained installation.
- When using reverse-engineering/reference material from `/home/agentshare`, respect each project's license and keep clean-room boundaries clear (see `docs/AGENTSHARE.md`).
- Repository license: MPL-2.0 (`LICENSE`) for the code, CC BY-SA 4.0 for `docs/` and `knowledge/`, since the rebase onto Open-rFactor 0.8.1; a file may say otherwise (`game/jca_tables_gpl2.c` and the wtcced-derived tools are GPL-2.0-or-later, `scripts/make_release.sh` and `scripts/smoke_windows.ps1` are GPL-3.0-or-later) — see `THIRD_PARTY_NOTICES.md`. `NOTICE` carries the Open-rFactor attribution/modified-version obligations.
