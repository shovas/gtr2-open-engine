# G004: the port writes the GTR2 INI results file (2026-12-21)

`game/results.c` `gtr2_ini` (called from `results_session_close` beside the XML; `track_gdb_path` added
in `game/track.c/.h` for the Scene/AIDB strings).

Validation run (`ini_test1`: 4Imol, GT3-RS, short race closed by quitafter): the results folder holds the
XML (`2026_12_21_20_56_21-00SR.xml`), `BatchTemplateSR.ini` AND **`raceresults.txt` (465 B)** - the
inherited XML feature unchanged.

## Field-by-field against the captured original (`an2/raceresults_finished_20261221.md`)

| field | original | port | |
|---|---|---|---|
| first line | `//[[gMa1.000f (c)2004    ]] [[` + 12 NUL + `]]` | same | = |
| Game / Version | GTR2 / 1.100 | GTR2 / 1.100 | = |
| TimeString | `YYYY/MM/DD hh:mm:ss` | same form | = |
| Aids | `0,1,0,1,0,1,1,1,1` | `0,1,0,1,0,1,1,1,1` | = (the mapping hypothesis reproduces the sample exactly) |
| RaceMode | 3 (race) | 3 (race) | = |
| Scene / AIDB | `GAMEDATA\LOCATIONS\IMOLA\4IMOL.TRK/.AIW` | same | = |
| Race Length | 0.060 | 0.100 | value from the port's setting (the original's was the summary slider) |
| Track Length | 4920.2456 | 4920.2456 | = |
| [Slot000] Driver/Vehicle/VehicleNumber/Team | Shovas / Porsche GT3-RS / 3064 / AB Motorsport | same | = |
| Penalty | 0 | 0 | fixed 0 (no source) |
| Laps | 6 | 0 | the short run made no laps |
| LapDistanceTravelled | 4892.466309 | 0.000000 | NOT plumbed (no source in the results data) |
| BestLap / RaceTime | 1:56.514 / 0:11:48.868 | 0:00.000 / 0:00:00.000 | no completed laps in the short run; the formats match (m:ss.mmm / h:mm:ss.mmm) |
| [END] | yes | yes | = |

## Assumptions still open (recorded, not hidden)

- `Aids`: the mapping (the profile's 9 aids in file order, the first four written one lower) is a
  hypothesis that fits the single captured sample exactly.
- `RaceMode` for qualifying/warm-up/test day: written as the practice-family 5 until an original sample exists.
- `LapDistanceTravelled` and `Penalty` are placeholders.
- Next: the Race Weekend journey validation (G004 §3.4) once a full session with laps is run.

## Update: populated fields from a driven session (`ini_laps3`)

A port race with the port's own AI driving (`cmd=Toggle_AI_Control@8+0.2`, Donington/Viper, 200 s) closed with:

```
[Slot000]
Driver=Shovas
Vehicle=Chrysler Viper GTS-R
VehicleNumber=3004
Team=Force One Festina
Penalty=0
Laps=2
LapDistanceTravelled=0.000000
BestLap=1:30.125
RaceTime=0:00:00.000
```

- `Laps` and `BestLap` are real session values; `BestLap` follows the original's m:ss.mmm format.
- `RaceTime` stays 0:00:00.000 for a car still running at session close (the original's value was a finished car's total); the format is asserted either way.
- `LapDistanceTravelled` and `Penalty` remain placeholders (no source plumbed).
- The `cmd=` parser note: a control name with spaces needs the underscore form (`Toggle_AI_Control`; `name_is` maps `_` to a space) or the longest-match parser (`cb837be`).
- The journey checker asserts the INI's sections, keys and the BestLap/RaceTime formats (`31d400a`); on this run's results dir it reports `GTR2 INI: raceresults.txt slots=1`.
