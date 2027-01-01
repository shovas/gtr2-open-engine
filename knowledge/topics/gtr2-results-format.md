# GTR2 results format (the original's, observed)

Verified 2026-12-21/22 from the original GTR2 under Wine (read-only install copy): entry-time files from
many runs, and one **finished** race's final file captured byte-exactly
(`evidence/an2/raceresults_finished_20261221.md` + `.od.txt`; `evidence/an2/gtr2_ini_writer_20261221.md`).

## Where and when

- `UserData/Log/Results/raceresults.txt` - one fixed name. Rewritten at each **session entry**
  (header-only: `[Header]` + `[Race]`; TimeString = entry moment), and again when the **results page is
  left** after a race has finished - the final file then carries `[Slot000]` and `[END]`.
- The dedicated server writes the same format under
  `UserData/Log_Dedicated/Results/<RaceName>_<date>_<time>_<Session>.txt` (samples:
  `Probe_2026_11_27_18_06_28_Practice1.txt`, RaceMode=5 practice).
- Not written by a killed session: sessions that die at `PlayerFile::Restart` or are killed after DRIVE
  leave the entry-time header-only file.
- A finished race is reached cleanly with the pause menu's **Autopilot** row + `K` time acceleration and
  leaving the results page (CONTINUE); the local reference tools record the same recipe.

## Exact bytes (od -c) of the finished file

- CRLF (`\r\n`) line endings, INI text.
- First line: `//[[gMa1.000f (c)2004    ]] [[` + **12 NUL bytes** + `]]` (0x00, not spaces).
- Blank line before `[Race]`, before `[Slot000]` and before `[END]`:

```
//[[gMa1.000f (c)2004    ]] [[\0 x12]]
[Header]
Game=GTR2
Version=1.100
TimeString=2026/12/21 20:47:27
Aids=0,1,0,1,0,1,1,1,1

[Race]
RaceMode=3
Scene=GAMEDATA\LOCATIONS\IMOLA\4IMOL.TRK
AIDB=GAMEDATA\LOCATIONS\IMOLA\4IMOL.AIW
Race Length=0.060
Track Length=4920.2456

[Slot000]
Driver=Shovas
Vehicle=Porsche GT3-RS
VehicleNumber=3064
Team=AB Motorsport
Penalty=0
Laps=6
LapDistanceTravelled=4892.466309
BestLap=1:56.514
RaceTime=0:11:48.868

[END]
```

## Field notes

- `Aids`: 9 entries. The port's mapping hypothesis fits the single observed sample exactly: the profile
  `[ DRIVING AIDS ]` entries in file order minus the skipped `Steering Help Functionality` -
  Steering Help, Throttle Control, Brake Help, Antilock Brakes (levels written one lower), Spin
  Recovery, Invulnerability, Autopit, Opposite Lock, Stability Control (as-is). One sample only
  (it reproduces `0,1,0,1,0,1,1,1,1` for the test profile).
- `RaceMode`: observed **3 = race** and **5 = Practice1** (dedicated sample). A later manifest-pinned pre-run header-only snapshot contains **6**, but its writer and session kind are unknown; see [provenance](../../evidence/an2/results_entry_artifact_provenance_20261231.md). Qualifying / warm-up /
  test day were not captured (four attempts failed on the weekend state machine); the port writes 5
  for non-race kinds as a documented assumption.
- `Scene`/`AIDB`: the track's `.TRK`/`.AIW` paths in GTR2 form (uppercase, backslashes, from the GDB).
- `Track Length` = the AIW path length (4 decimals); `Race Length` follows the Race Weekend summary's
  DISTANCE slider (0.100 → 0.060).
- `[Slot000]`: **single-player writes only the player's car** as `[Slot000]` (verified with 5 AI
  opponents on the field too); multiplayer/dedicated slot listing is unobserved.
- `VehicleNumber` = the car number (e.g. 3064 / 3004); `Vehicle` = the car's display name; `Team` =
  the team name.
- `Penalty=0` in every observed file, including a finished race with a deliberate off-track cut and
  with three repeated cuts - not a cut counter; a paid penalty (`secs`) or ballast are candidates but
  unobserved non-zero.
- `LapDistanceTravelled`: a track-dependent value, identical across races at the same track on the
  autopilot line (Imola 4892.466309 = 4920.2456 − 27.779; Monza 5722.563965 = 5782.6401 − 60.076):
  the distance actually **driven** in the last lap (the racing line cuts the AIW centreline). Path
  geometry and grid-offset readings were refuted. The port integrates the driven lap
  (`race_lap_odo_take` → `results_lap_distance`): Donington 3948.669 vs AIW 3987.885 (−0.98 %, the
  same magnitude as the original's lines).
- `BestLap` = `m:ss.mmm`; `RaceTime` = `h:mm:ss.mmm` (0:00:00.000 for a car still running at close).
- **No class/category field** anywhere in the file (the `Category`/`CarClass` mapping question was an
  artefact of the RF1 XML the port inherits).

## The port today

- The port writes the **GTR2 INI** `raceresults.txt` (`game/results.c` `gtr2_ini`, called from
  `results_session_close`) beside the inherited RF1 XML + `BatchTemplate<session>.ini` - the XML
  feature and the M3 journey assertions stay. Single-player writes one `[Slot000]` like the original;
  multiplayer lists every slot. The journey check (`scripts/m3_journey_check.py`) asserts the INI
  sections, keys, formats and slot count; `evidence/an2/gtr2_ini_writer_20261221.md` is the record.
- Still open/residual: `Aids` mapping from one sample; `RaceMode` qualifying/warm-up; `Penalty`
  non-zero; the entry-time header-only write the original does at session entry (the port writes at
  close only); dedicated-server format.

## Reference evidence (read-only, local; checked 2026-12-21)

- The local reference tools (`/home/agentshare/gtr2-agent-tools`) record a finished 3-lap solo Imola
  race driven by the autopilot: `docs/analog-driving.md` 2026-11-23 12:51 (`gtr2-ai-benchmark.py`:
  Race Weekend `!SHORTRACE` + pause-menu **Autopilot** row + `K` time acceleration; ~33 s wall; leave
  the results page) reports BestLap 1:48.565, race time 5:28.8, driver Maserati MC12 of AF Corse
  (printed from `raceresults.txt`). `docs/launcher-and-config.md:122` records a 3-lap Imola race
  clean exit writing `raceresults.txt`.
- The mechanism is the **pause menu's `Autopilot` row** (Escape → highlight Autopilot at canvas
  y≈297 of 800x600 → Enter), then `K` (time acceleration) - not the `i` Toggle AI Control key.

## Retained mode-6 timeline lead (2026-12-31)

A pinned header-only snapshot with RaceMode 6 has recorded metadata temporally correlated with a retained replay PLAY interval, but the earlier run did not capture the result path before/after or its writer; neither authorship nor the meaning of mode 6 is established. See [timeline evidence](../../evidence/an2/results_header_replay_timeline_20261231.md).
