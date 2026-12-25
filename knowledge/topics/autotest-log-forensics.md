# Autotest runs and log forensics (how to reproduce and read an experiment)

Operational recipe for driving `rfpc.exe` without a human, and a dictionary of the log
lines worth reading. Learned the hard way on 2026-12-10 while root-causing K11.

## Build

```sh
./scripts/build_pc_linux.sh --mode release --jobs 8
```

- CMake `RUNTIME_OUTPUT_DIRECTORY` is `dist/rfpc` (`platforms/pc/CMakeLists.txt:23`), so the
  exe lands at **`dist/rfpc/rfpc.exe`** directly — there is no copy step.
- Incremental (2 files + link) is ~30-60 s; a full build is minutes. `--clean` wipes
  `build/pc-linux/release`. Also restores glslang/mingw DLLs into `dist/rfpc`.
- Verify a probe actually compiled in: `strings -a dist/rfpc/rfpc.exe | grep -c <marker>`.

## Run (Wine)

```sh
cd dist/rfpc && DISPLAY=:77 \
  WINEPREFIX=${TMPDIR:-/tmp}/open-gtr2/wineprefix-gtr2 WINEDEBUG=-all \
  timeout 60 $HOME/wine/bin/wine rfpc.exe \
  --root ${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam --loglevel 2
```

`timeout` returning 124 is normal — the game runs until killed. Output goes to the run's
`log.txt`; stdout/stderr are worth redirecting to an evidence file because `log_line()`
echoes every line (`plat_log_echo`).

## `autotest.txt` words (parsed in `game/main.c` ~5716)

| Word | Effect |
|---|---|
| `track=<name>` | load that track (`3Barcelona`, `Toban_Long`, ...) |
| `veh=<file.car>` | the player's car |
| `race` | start a race session (`session: Race begins`) |
| `drive` | **start driving — this is what calls `place_on_grid()`** |
| `fxdrive` | the fx/AI driver takes the car (used by the smokes) |
| `carlog` | 4 Hz per-car lines (`carlog: t .. car <id> ..`) |
| `simlog[=N]` | the per-step `sim <n> ai<k> ...` lines (`N` selects the step stride) |
| `hatdump` | write `run/hatdump.bin` (HAT ground dump, see `gtr2-ground-hat.md`) |
| `cmd=<...>`, `shots=`, `menushots=` | scripted input / screenshots |
| `padline[=S[:T]]` | test-only simulated driver: pure-pursuit of AI dry line, measured front-wheel lock, Brake Help speed, shifts; half-second steering/tyre/off-line logs and lap summary |

**Critical lesson:** `race` alone leaves every car in the garage (`st=1`, `ST_GARAGE`) and
`place_on_grid()`/`start_field(1)` never runs. Two diagnostic runs produced *nothing* before
`drive` was added. Always include `drive` (and `fxdrive`) when probing grid placement.

`padline_drive()` is in `game/inputtest.c:664–804`; `game/main_drive.c:538–540` applies its
gear changes. It computes a 0.7 s pure-pursuit target on the AI dry line, derives steering lock
from actual front-wheel angles versus `stepin_steer()`, obtains wheelbase from
`phys_water_wheels()`, and uses `ai_brake_help_speed()` plus RPM-based shifts. It is an existing
test-only control reference, **not** a Driving School implementation: the measured lap driver
completed at 70–75% of line speed but left the track or spun on some laps above 75%
(`docs/PORTING_PC.md` §55.4). The B8 follower now logs requested versus measured steering so
these models can be compared before controller changes.

The real smokes write this recipe — `scripts/smoke_gtr2_wine.sh` (search `result pass=`; pin a line number and it drifts).

## Log rotation destroys evidence — copy first

`log_line()` (`main.c:104`) calls `fs_rotate(path, 3)` on first write: `log.txt` ->
`log_1.txt` -> `log_2.txt` -> `log_3.txt`, **deleting the previous `log_3.txt`**. A 5 MB
`log_3.txt` holding the only `sim` trace of a launch was silently destroyed by the next
run. Copy anything you still need into `evidence/` *before* running again.

Also: `log_hold()` buffers lines into `g_log_kept` and `log_release()` **drops them all if
`g_log < 0`** (log not opened yet). `glview_log()` has no level filter, so if a line you
expect is missing from both `log.txt` and stdout, the call never happened — check the
control flow, not the logger.

## Where to put a probe

- `game/ai.c` includes **no** logging header by default; add `#include "glview.h"` and call
  `glview_log(line)` with a `snprintf`-built buffer (same pattern as `race.c`).
- `game/track.c` already includes `glview.h`.
- `glview_set_log()` is swapped to `sv_log` during the survey test word and restored after
  (`apps.c:8846/8856`), so survey runs send lines elsewhere.

## Log line dictionary

| Line | Meaning |
|---|---|
| `session: Race begins (type 7, 9 AI); start standing, start location 0, walkthrough 1` | session start; `start location` = `g_start_loc` |
| `sim <n> ai<k> st= v= x= y= z= yaw= wp= lap= ... g= ... rpm= ...` | `ai_debug_line()` (`ai.c:15222`) |
| ↳ `st` | `Bot.state`: **0 ST_GRID, 1 ST_GARAGE, 2 ST_PIT, 3 ST_STOP, 4 ST_TRACK** (`ai.c:44`) |
| ↳ `g` | `b->grid` = **grid slot + 1** (so `g=1` is slot 0) |
| ↳ `wp` | waypoint index; `wp=0` for a car the racing line does not cover |
| `carlog: t <T> car <ID> <V> m/s at <x> <y> <z> [lap <L>]` | 4 Hz; **ID -1 = the player**; the K5 path assertions parse this |
| `reloc: <n> t=.. <car> why=crash-track\|crash-flip from (..) to (..) moved .. m` | the relocator's journal — absence of a line means the relocator did not act |
| `incident: <name>(<id>) reported contact (1.00) with Track (t ..)` | logged contacts |
| `gridplace:` / `gridstage:` / `track_grid:` | placement probes added in `38433ff` (temporary, K11) |
| `ord=4:0/0/2/0,...,P:0/0/2/0` (in the `Y=` status line) | running order by place; `P` = player |
| `slot=9` (in the `Y=` status line) | the player's grid slot (`g_weekend.grid_slot`) |
| `spin: car kind (<who>): <car>: ... sphere 0.00 0.54 0.10 r 2.58` | **collision sphere radii** — r≈2.5-2.58 m per car |
| `track: ... ground 43276, walls 88660, ... grid 104, pits 52, collision 115049` | track build totals (`grid 104` = `g_grid_count`-class count, not AIW slots) |
| `collision check: ... AIW read ...` | collision/AIW load completed |
| `perf drive:` / `perf monitor:` | 5 s performance summaries for a driving/monitor session |

## Error-path tests need a shadow root, and directory permissions are not the guard

To break one file of a **read-only game install** without touching it: `cp -rs <install> <shadow>`
(GNU: real directories, symlinks to every file — 3985 symlinks/226 dirs in ~0.1 s), then omit or
replace entries *in the shadow*. Before writing anything into a shadow entry, `rm` the symlink
first, or the write goes through it to the original.

The trap this cost a repair: the install's **directories** are `dr-xr-xr-x`, so `mv` fails with
`Permission denied` and it looks untouchable — but the **files** are `-rw-r--r--`, so a `dd` or
`>` redirection writes straight through to the original. `GTR2Steam/.../Donington.gtr` lost its
first 9 bytes (`GMOTORMAS10` → `CORRUPTED10`) exactly this way; it was repaired by writing the
9 magic bytes back (`conv=notrunc`, size unchanged) and restoring the mtime from a sibling file.

Always finish a mutation run with an install-wide scan:
`find <install> -newermt '<session start>' -type f` → must be empty, plus a size/mtime check of
every file the harness named.

## `fxdrive` is an effects script, not a driver (why `player-crash` flickers)

`fxdrive_step()` (`game/main.c:941`) drives the player with a **fixed 15 s input loop** — its own
comment says so: *"6 s of full throttle … 4 s of full throttle on **full lock** (a slide: tyre
smoke and skids)"*. The code sets `in->forced = 1` and `in->steer = 1.0f` for `ph` in `[240,480)`.
It never reads the racing line, and `race_start_drive()` (what the `drive` word calls) only puts
the player in the car — it does **not** drive it. So **`fxdrive` is the only thing moving the
player in a smoke, and it deliberately slides.**

Consequence, measured against the game's own `HAT_Dedicated` ground:

- the player is pushed **past the road edge**: near x=−128 the drivable band ends at **z=−189.5**
  and the player loops at **z=−192.25** (2.75 m beyond); near x=−390 the band ends at
  **z=−192.2** and it loops at **z=−196** (3.8 m beyond);
- the game's HAT has **0 triangles** covering those points (nearest centroid 3.7–5.7 m), and so
  does ours — so this is *inherited* content behaviour, not a build bug;
- the relocator's target is always **on** the road (covered in both builds), but the scripted
  slide drives the car straight back off it → a `why=crash-track` loop, one relocation every
  ~1.2–1.7 s;
- AI cars never go there (they follow the AIW line), so `player-crash` moves while the AI counts
  do not.

So a smoke failure of the form `player-crash=N` with `crash-track` otherwise low is usually the
**harness steering the car off the road**, not the simulation failing. `fxdrive` exists to make
tyre smoke and skids appear; it is a poor companion to a crash criterion. Removing it would
break K5's `player_path >= 20` (nothing else drives the player), so the two assertions are in
tension wherever the shipped ground stops at the road edge.

## Method that worked

1. **Reproduce and pin the exact instant** (`sim` steps around the event).
2. **Check the obvious suspect first and record the negative result** — HAT heights were
   dumped and found *correct*, HAT winding found *uniform*, `tris_overlap` found *faithful*.
   Those negatives are why attention moved to placement.
3. **Diff the anomaly against a control** — here, 8 correct cars vs 1 wrong one. The
   uniform `(+2.3, -0.02)` offset across the eight is what made `(+8.97, -2.10)` stand out.
4. **Instrument stage by stage** (`after_snap` vs `after_plant`) instead of reasoning from
   the end state; this isolated `plant()` in one rebuild.
5. **Read the numbers as data**: deriving `q` from the observed displacement and solving
   back for `front_z` turned a positional symptom into a single wrong scalar.

## Running a smoke against a package extract (learned the hard way, 2026-12-10)

- **The `DIST_OVERRIDE` env var does not work.** Both race smokes and the UI smoke start with
  `DIST_OVERRIDE=""`, which wipes anything exported by the caller; only the **`--dist DIR` flag**
  (parsed later) survives. Passing `DIST_OVERRIDE=... ./scripts/smoke_...` silently runs against
  `dist/rfpc` instead — two "clean extract" tasks (K1/K2) were nearly recorded on wrong evidence
  because of it. Symptom: the extract's `run/` stays empty while `dist/rfpc/run/` gains case dirs.
- **A cold extract needs more wall time than a warm dist.** Each fresh case dir re-copies
  `UserData` (59 files) and warms texture/shader caches, so only ~30 s of driving happened inside
  a 150 s budget (`perf=6`, `ai_path=416` -> K5 movement FAIL). The same runs PASS at
  `--timeout 300` (`perf=55`, `ai_path=5611`). Rule: use ~2x the warm timeout for a first run in
  a new dist/extract.
- **The SPIR-V cache must be present in every run dir.** Wine cannot rely on runtime shader
  compilation: a run dir without `run/cache/spirv` logs
  `shaders: basic program … does not compile` (empty error) then
  `vulkan: the basic program cannot be made … nothing could be drawn` and exits with
  `Vulkan could not be initialised` — the smoke then reports `begin=0 perf=0`, which looks like a
  game failure but is a missing cache. `smoke_gtr2_wine.sh` seeds it (J4); `smoke_rf1_wine.sh`
  did not and now does; the UI smoke keeps it across its deliberate `run/` reset.
- **The zig exe can compile shaders at runtime, the MSVC exe cannot** (it logs
  `glslang 16.7.0 loaded` yet yields no code). So the same blank-screen symptom appears only on
  the MSVC artifact: the UI smoke passed on `dist/rfpc` (`colors=35049`) and rendered 470 colours
  on the extract. Both packages ship `run/cache/spirv` and the verifier checks it, so end users are
  unaffected — but never assume runtime compilation works when validating a package.
- **Field size is part of the test's identity.** `mode_opponents()` reads the profile's
  `APP_SPINBOX_GAMEOPT_OPPONENTS` (options live in `rfvita_options.ini`; absent -> default), and
  runs were observed with **9 AI and 15 AI** on the same track. A crash count is only comparable
  between runs with the same field: Barcelona gave `crash-track` 23 / 63 / 207 across runs.
  Record the `session: Race begins (type 7, N AI)` line with any crash number.
