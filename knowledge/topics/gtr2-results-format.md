# GTR2 results format (the original's, observed)

Verified 2026-12-21 from the original GTR2 run under Wine (read-only install copy).

## Where and when

- `UserData/Log/Results/raceresults.txt` - one file, REWRITTEN at each session entry (the file's TimeString is the entry moment, e.g. `2026/12/21 16:20:06` for a session entered at 16:20).
- The dedicated server writes the same format under `UserData/Log_Dedicated/Results/<RaceName>_<date>_<time>_<Session>.txt` (samples: `Probe_2026_11_27_18_06_28_Practice1.txt`).
- Only the header sections were ever observed: the per-driver standings section never got written here (the session-end `PlayerFile::Restart` crash, `plrfile.cpp:3833` - see `evidence/an2_category_classes_reference_20261220.md`).

## Exact bytes (od -c)

- CRLF (`\r\n`) line endings, INI text.
- First line: `//[[gMa1.000f (c)2004    ]] [[` + **12 NUL bytes** + `]]` (the "padding" is 0x00, not spaces).
- Then:
  ```
  [Header]
  Game=GTR2
  Version=1.100
  TimeString=2026/12/21 17:01:18
  Aids=0,1,0,1,0,1,1,1,1

  [Race]
  RaceMode=3
  Scene=GAMEDATA\LOCATIONS\IMOLA\4IMOL.TRK
  AIDB=GAMEDATA\LOCATIONS\IMOLA\4IMOL.AIW
  Race Length=0.100
  Track Length=4920.2456
  ```
- Blank line between `[Header]` and `[Race]`.

## Field notes

- `RaceMode`: observed 3 = race (`RaceMode=3`), 5 = Practice1 (dedicated sample). Other session kinds unobserved.
- `Scene`/`AIDB`: the track's `.TRK` and `.AIW` paths, GTR2-style (uppercase, backslashes).
- `Track Length=4920.2456` = Imola's, matching the port's XML `<TrackLength>4920.2</TrackLength>` (rounded there).
- `Race Length=0.100` = the race length fraction (the port reads the same `Race Length` setting, `game/apps_career.c:466`); the dedicated run's slider change showed it follows the summary's DISTANCE setting (0.10 -> 0.06).
- `Aids`: 9 booleans; their meaning is NOT yet established (the profile's `[ DRIVING AIDS ]` block has more than 9 entries and the observed 0,1,0,1,0,1,1,1,1 matches no obvious ordering) - do not guess.

## The port today

- The port writes RF1-family XML (`NNNN_MM_DD_HH_MM_SS-XXSR.xml`, `game/results.c`) - a different format. Implementing the original's INI writer needs the Aids mapping and the standings section, both unobserved (in our runs). `HAT_VERSION`-style cache keys are unrelated.

## Reference evidence (read-only, local; Planner 2026-12-21)

- The local reference tools (`/home/agentshare/gtr2-agent-tools`) record a **finished** 3-lap solo Imola race driven by the autopilot: `docs/analog-driving.md` 2026-11-23 12:51 (`gtr2-ai-benchmark.py`: Race Weekend `!SHORTRACE` + pause-menu **Autopilot** row + `K` time acceleration; ~33 s wall; leave the results page — `raceresults.txt` is written then) reports **BestLap 1:48.565, race time 5:28.8, driver Maserati MC12 of AF Corse**. `docs/launcher-and-config.md:122` records a 3-lap Imola race (no opponents, race only) clean exit writing `UserData\Log\Results\raceresults.txt`. So a finished file with a best-lap/time/driver section exists; the header-only files observed here were sessions killed before leaving a results page.
- The reference mechanism is the **pause menu's `Autopilot` row** (Escape → highlight Autopilot at canvas y≈297 of 800x600 → Enter), not the `i` Toggle AI Control key (dead in single-player here). Recipe and mechanics: guidance G004 §2.
