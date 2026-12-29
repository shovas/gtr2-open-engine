# Sources

| Source | Type | Description | Authority / notes | Status |
|---|---|---|---|---|
| [Simwiki, “GTR2 Weather”](https://www.simwiki.net/wiki/GTR2_Weather) | community-maintained GTR2 weather notes | Claims that GTR2 generates `UserData\Log\weather.txt` each race and only Changeable weather consumes it | Secondary/user-maintained hypothesis only; conflicts with some project-local historical observations. Do not use as engine specification without original GTR2 verification | Consulted 2026-12-28 for AM3 weather provenance reassessment |
| [Crew Chief GTR2 Enhancements Project manual](https://thecrewchief.org/downloads/gtr2/GTR2_CC_EP.pdf) | third-party plugin manual | Documents `-cclsr` last-saved-race loading and lists a changeable-weather patch among always-enabled fixes | Primary authority for the plugin's documented behavior, not for stock GTR2; plugin weather impact on AM3's file-read path is unknown, so the route is rejected for stock-baseline evidence | Examined 2026-12-29; `evidence/am3/ccgep_saved_race_route_reassessment_20261229.md` |
| [OverTake, “GTR2 Launcher”](https://www.overtake.gg/threads/gtr2-launcher.298259/) | community forum thread | A CCGEP author comment recommends `-cclsr` as a last-save shortcut | Secondary corroboration only; not a GTR2 implementation specification | Consulted 2026-12-29; `evidence/am3/ccgep_saved_race_route_reassessment_20261229.md` |
| `/home/agentshare/simwiki-files/gtr2-manual.txt` | OCR of original GTR2 user manual | Driving School section: Observe demonstrates a correctly executed skill; Train is ungraded; Attempt is rated toward a golden gear | Local reference copy; OCR quality is rough, cross-checked with the public manual text. No game code/assets copied | Examined for B8 mode contract (2026-12-26) |
| [4Gamer, “GTR 2” review](https://www.4gamer.net/review/gtr2/gtr2.shtml) | contemporary game review | Reports course record/braking guidance and a simultaneous model/ghost car in Driving School | Secondary observation, not an implementation spec; use only to guide original runtime comparison | Examined for B8 OBSERVE/ghost expectations (2026-12-26) |
| [JKSPE 2024, “Development and Verification of Curvature-based Path Tracking Control Algorithm to Enhance High Speed Driving Stability in Autonomous Vehicles”](https://www.jkspe.or.kr/journal/view.php?number=6993) | research paper | Curvature feedforward plus LQR feedback for high-speed path tracking; compares with Pure Pursuit and Stanley in CARLA | Algorithmic alternative only; different vehicle/simulator, so no direct GTR2 performance claim | Examined for B8 strategy (2026-12-26) |
| `$HOME/open-gtr2-backups/` (3 bare mirrors) | local git mirrors | Pre-scrub recovery copies of this repo's history: `backup_before_path_scrub.git` (`6d1509a`), `backup_before_tmp_scrub.git` (`93216f5`), `backup_before_home_norm.git` (`32faefa`) | Recovery-only; moved out of `$HOME/tmp` by the 2026-12-15 clean-out (they were over the tmp policy's asset class) | Verified readable 2026-12-15 |
| `github.com:shovas/gtr2-open-engine.git` (this repo's `origin`) | git remote (SSH) | The repository's GitHub remote: the scrubbed history force-pushed 2026-12-14, fresh-clone-verified | **Fresh clones/fetches from this host need the repo's `core.sshCommand`** (`ssh -i $HOME/.ssh/gtr2-open-engine.git.github -o IdentitiesOnly=yes` — a deploy key whose private half never enters the repo; discover it with `git config core.sshCommand`). Without it a plain `git clone git@github.com:…` fails `Permission denied (publickey)` — hit and diagnosed 2026-12-15, when `ls-remote`/push worked (repo config) but a fresh clone did not | Pushed through the scrubbed line (force-pushed 2026-12-14; the tip advances only with explicit pushes - do not chase hashes); **private, public-flip pending - see `docs/MISSION.md`'s External section** |
| `../Open-rFactor/` | local git repo | Open-rFactor engine source (v0.8.0, `main`, `152bfc8`) | Primary implementation reference; GPL-3.0-or-later at that commit (upstream's 0.8.1 `ec971ca`, which Open-GTR2 merged, is MPL-2.0). Read-only. | Indexed (high-level): see `../docs/OPEN_RFACTOR.md` |
| `/home/agentshare/isimotor/Open-rFactor/` | local git repo (public upstream clone) | Open-rFactor at **0.8.1** (`ec971ca`, tag `v0.8.1`): MPL-2.0 `LICENSE`/`NOTICE`, rewritten `THIRD_PARTY_NOTICES.md` | **Primary authority for upstream's relicensing** (0.8.0 stays GPL per its NOTICE); read-only; updated perms 2026-12-11 | Examined (2026-12-11): see `topics/upstream-licensing.md` |
| `${TMPDIR:-/tmp}/open-gtr2/reference/Open-rFactor/` | local git clone | Same public upstream cloned on this host (`github.com/retromodding90/Open-rFactor`, HEAD `ec971ca`) | Convenience read-only copy for diffs (`152bfc8..ec971ca`) | Examined (2026-12-11) |
| `${TMPDIR:-/tmp}/open-gtr2/wtcced/` (from `aluigi.altervista.org/papers/wtcced.zip`) | third-party source archive | wtcced 0.3.5 — origin of our JCA Blowfish tables | Authoritative for their licence: GPL-2.0-or-later headers in `wtcced.c`/`utils.c`; Schneier/di-mgt "may be freely distributed" note in `blowfish.c` | Examined (2026-12-11) |
| `../Open-rFactor/README.md` | doc | Build/run/features/constraints | Authoritative for project claims/build entry point | Examined |
| `../Open-rFactor/docs/CONTRIBUTING.md` | doc | Contribution/CI/check policy | Authoritative | Examined |
| `../Open-rFactor/cmake/sources.cmake` | build config | Canonical source lists/PC compile defs | Authoritative | Examined |
| `/home/agentshare/` | local dir | Shared GTR2/ISI research/tooling resources | Machine-local, read-only; mixed licenses/clean-room risk (notably `gtr2.1`) | Indexed (map): see `../docs/AGENTSHARE.md` |
| `/home/agentshare/gtr2.1/AGENTS.md`, `README.md` | docs | GTR2 decomp/recompile project notes | Reference-only evidence; NOT clean-room source | Examined (summary only) |
| `../isimotor/GTR2Steam/GTR2.exe` | owned PE32 binary | GTR2 1.1000 executable, SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`; weather init/session callsites and path-template references | Primary binary evidence for instruction/call/string facts; read-only tools only; do not copy/reproduce proprietary code | Examined 2026-12-29, targeted strings/objdump/radare2 references; report `evidence/am3/fuel_weather_source_reproducibility_20261229.md` |
| `../agentshare/gtr2.1/src/engine_core/0x000333d0_M_Game_Init.c`, `0x00033570_M_Game_Restart.c`; `../agentshare/gtr2.1/src/track_weather/0x001a5990_M_Weather_ReadWeatherFile.c`, `0x001a7a30_M_Weather_InitSessionWeather.c`, `0x001a21f0_M_Weather_LoadWeatherConfig.c`, `0x001a1d60_M_Weather_LoadWeatherData.c` | local Ghidra-derived analysis files | Semantic names and weather-block/temperature field interpretation for the binary call path | Reference-only, original-binary-derived output; labels are analysis, not PE symbols; no code copied into this repo | Examined 2026-12-29 at bounded function excerpts; cross-checked call targets/strings in owned PE; report `evidence/am3/fuel_weather_source_reproducibility_20261229.md` |
| `/home/agentshare/gtr2-agent-tools/README.md` | doc | GTR2 runtime automation toolkit | Reference for evidence capture workflows | Examined (summary only) |
| `/home/agentshare/gtr2-agent-conv/AGENTS.md` | doc | ISIMotor->GTR2 conversion scripts | Reference for format conversion research | Examined (summary only) |
| `/home/agentshare/isimotor/ISI-Documentation-Archive/` | docs | ISI format/physics/graphics/sounds docs | Primary ISI-family reference | **Indexed** (first bounded pass): `topics/isi-simwiki-archives.md` |
| `/home/agentshare/simwiki-files/` | docs/PDFs | GTR2 manuals/setup/modding guides | Useful behavior/format reference | **Indexed** (first bounded pass): `topics/isi-simwiki-archives.md` |
| [BlimeyGames, “GTR2 MoTeC i2 Pro Beginners Guide”](https://www.blimeygames.com/files/GTR2%20MoTeC%20i2%20Pro%20Beginners%20Guide.pdf) | secondary GTR2 telemetry guide | Illustrates `Fuel Level [l]` and `Fuel Used per Lap [l]` channels in GTR2 Analysis, including a displayed sample | Useful as an optional independent readback lead only; not an implementation specification and not evidence about this project's shared-memory field semantics | Examined 2026-12-28, pages 6 and 23 |
| `../isimotor` (`/sb4tbusb/agent-assets/isimotor`) | local asset library (symlink) | Large ISI-motor corpus: GTR2Steam/RF1Vanilla/GTL/Race07 installs, rfactortools, conversion tools, docs, quickbms, scratch | Machine-local, read-only, root-owned, external mount; proprietary game assets present | Indexed (catalog): see `../docs/ISIMOTOR.md` |
| `../isimotor/GTR2Steam/` | game install | Primary GTR2 target reference (stock install layout) | Read-only; proprietary assets | Top-level examined: `knowledge/topics/local-test-installs.md` |
| `../isimotor/RF1Vanilla/` | game install | rFactor 1 reference install | Read-only; proprietary assets | Top-level examined: `knowledge/topics/local-test-installs.md` |
| `game/inputtest.c:36–59, 664–804`, `game/main_drive.c:538–540`, `game/physics_state.c:242–268`, `game/stepin.c:435–469` | project source | Existing `padline` simulated path driver, actual wheel-angle access and prior normalized steering input | Steering-method reference only; runtime limits/results in `docs/PORTING_PC.md` §55 and `docs/PORTING.md` ("The pad's steering by the force feedback") | Examined 2026-12-25 |
| `../isimotor/GTR2Steam/GameData/DrivingSchool/**/*.dst`, `**/*.ds` | stock game lesson data | Category descriptors, lesson metadata and instructor samples | Proprietary, read-only; facts summarized without copying assets | Examined 2026-12-25: 20 categories / 142 lessons — `topics/gtr2-driving-school.md` |
| `../isimotor/GTR2Steam/GameData/Locations/**/*.gtr`, `../isimotor/GTR2Steam/GameData/Locations/**/*.trk` | owned GTR2 track MAS archives and scene files | `STLITE*.GMT`, `PTLIT*.GMT`, and `OBJ_STARTLIGHTS.GMT` material/mesh association plus Brno scene instance links | Proprietary, read-only; selected members decompressed in memory and parsed without copying assets | Examined 2026-12-27: 15,492 selected members scanned, 51 token hits, Brno light-material records and `3Brno.trk` instances — `topics/gtr2-binary-reverse.md` |
| `../isimotor/GTR2Steam/UserData/defviews.cam` | original user camera configuration | `LocalCam=COCKPIT` FOV, position, and orientation offsets used as the nominal AO5 reference | Read-only proprietary install data; values recorded, file not copied | Examined 2026-12-27 — `topics/gtr2-camera-pose.md` |
| `game/race_cameras.c` | port source | Vehicle `default.cam` lookup, `LocalCam` parsing, `vc_fixed()` fallback, and runtime `camlog` | Authoritative for port implementation; no GTR2 assets copied | Examined 2026-12-27 — `topics/gtr2-camera-pose.md` |
| `../isimotor/GTR2Steam/GameData/Locations/*/*.AIW` and `../isimotor/RF1Vanilla/.../Toban_Long_24.AIW` | game data (binary + embedded text) | Track AIW: `[GRID]` start poses (`GridIndex`/`Pos`/`Ori`), `[ALTGRID]`, racing line, AI parameters | Authoritative for grid/layout evidence; used as GTR2-vs-RF1 control; read-only proprietary | Examined: `[GRID]` of `3Barcelona.AIW` (35+ slots, no `[ALTGRID]`) and Toban's 22 slots — `knowledge/topics/gtr2-grid-placement.md` |

## Upstream sync routine (T2, recorded 2026-12-12)

Our history and `retromodding90/Open-rFactor`'s are **unrelated**: the 0.8.0 baseline was imported as a
snapshot, never merged, so `git merge upstream/main` refuses with *"fatal: refusing to merge unrelated
histories"*. **A sync is therefore a cherry-pick, not a merge.** (Remote: `upstream` =
`https://github.com/retromodding90/Open-rFactor.git`.)

1. `git fetch upstream`.
2. See what is new. **`git log --oneline HEAD..upstream/main` is useless here** — with unrelated histories it
   lists *every* upstream commit. Instead take the commit we last synced from (recorded in
   `knowledge/CHANGELOG.md`) and run `git log --oneline <that-sha>..upstream/main`, or diff the files that
   matter: `git diff --stat <that-sha> upstream/main -- <paths>`.
3. Take what we want (tools, docs, a fix we need) with `git cherry-pick -x <sha>` so upstream's author, message
   and the provenance of the pick are kept. Record the shas in `knowledge/CHANGELOG.md`.
4. Prove the sync landed with the **files**, not the history: `git diff HEAD upstream/main -- <the taken files>`
   must be empty for each one.
5. Re-run `./scripts/ci_preflight.sh --mode normal` (Q5's recorded run is the reference); re-run the race
   gates too if any `game/` file moved.
6. Never rewrite upstream's commits, and never take a name from their **private** repository as if it were ours
   (task R7 lists the nine).

**Worked example — the first sync, 2026-12-12:** upstream's `63c6c25` and `18a0db3` fixed the two things that
broke CI here (`tools/code_quality.py`, which `ec971ca` shipped syntactically broken, and
`tools/filefuzz/whole_ai.c`'s missing `#include "../../game/ai_formwatch.c"`). Cherry-picked as `34fd903` and
`504921b`; both files then matched `upstream/main` byte for byte; `compileall` and `filefuzz` went from failing
to green. Evidence: `evidence/q1_upstream_merge.log`.

**Drift check:** `git log --oneline <last-sync-sha>..upstream/main` empty means we are caught up on the
commits; the file diff above proves it for the files themselves.
