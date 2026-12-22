# The finished original results file (2026-12-21): format and the class question

Captured byte-exactly as `evidence/an2/raceresults_finished_20261221.od.txt` (od -c; the raw file
holds NUL bytes, so the tracked copy is the hexdump - CRLF, the 12 NUL bytes in the gMa header line,
blank line before `[END]`).

How it was produced (am_diff `ORIG_AUTOPILOT=1`, `a672338`/`eb4e84b`; 6-lap solo race on 4Imol,
time acceleration, then CONTINUE off the post-race monitor):
- The pause menu's rows at 1280x1024 are Continue, Restart, Save, Quit, Replay, **Autopilot On**,
  Hide Menu (~53 px apart); the highlighted row is orange and was verified after every Down key
  (row 3 -> 4 -> 5). Enter on Autopilot On, then K (time acceleration).
- The race finished (monitor: 6 laps, 0:11:40.468, best 1:51.72), CONTINUE left the results page
  and GTR2 then wrote the final file (the entry-time file is 288 B; the final one 480 B).

## The full format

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

## The class question (Category/classes mapping)

**The original's per-driver standings carry NO class/category field.** The `[Slot000]` keys are
Driver, Vehicle, VehicleNumber, Team, Penalty, Laps, LapDistanceTravelled, BestLap, RaceTime -
there is no `Category`, no `Classes`, no class string anywhere in the file. So for GTR2 results
there is nothing to map `classes=` onto: the mapping question was an RF1-XML artefact (the port's
inherited `<Category>`/`<CarType>`/`<CarClass>` fields), not a GTR2 feature. The port's
`CarType`/`CarClass` stay the inherited RF1 feature; for GTR2 drop-in fidelity the INI writer
(GTR2's own format) is the artefact that matters, and it has no class field.

## Remaining AN2 results work

- Implement the GTR2 INI writer in the port next to the XML (AN2 results §3.3), at the same trigger
  (results page left), with the `[Slot000]` standings per driver.
- `RaceMode` values: race 3, practice 5 observed; qualifying/warm-up not yet collected.
- The `Aids` 9 booleans' meaning is still not established.
