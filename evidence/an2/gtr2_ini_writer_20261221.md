# AN2 results: the port writes the GTR2 INI results file (2026-12-21)

`game/results.c` `gtr2_ini` (called from `results_session_close` beside the XML; `track_gdb_path` added
in `game/track.c/.h` for the Scene/AIDB strings).

Validation run (`ini_test1`: 4Imol, GT3-RS, short race closed by quitafter): the results folder holds the
XML (`2026_12_21_20_56_21-00SR.xml`), `BatchTemplateSR.ini` AND **`raceresults.txt` (465 B)** - the
inherited XML feature unchanged.

## Field-by-field against the captured original (`an2/raceresults_finished_20261221.md`)

| field | original | port | |
|---|---|---|---|
| first line | `//[[gMa1.000f (c)2004    ]] [[` + 12 NUL + `]]` | originally emitted no NUL bytes | correction below |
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
- Next: the Race Weekend journey validation (AN2 results §3.4) once a full session with laps is run.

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

## Full Race Weekend journey: PASS with the INI assertions (2026-12-21)

`journey` autotest (4Imol, GT3-RS, `sesmins=0.5 laps=1 opponents=6 carlog`), fresh run dir, then
`scripts/m3_journey_check.py`:

```
transitions: ['1->5', '5->6', '6->7']
GTR2 INI: raceresults.txt slots=7
results XMLs: 4 in .../Results
session XML ...S1.xml: 7 drivers   ...SQ.xml: 7 drivers   ...SW.xml: 7 drivers
race XML ...SR.xml: 7 drivers, player at P7, grid present
M3 JOURNEY CHECK: PASS (transitions, finish+menu, XMLs, positions, player)
```

- The inherited XML journey assertions still pass alongside the new INI file (AN2 results §3 requirement).
- The INI holds 7 `[SlotNNN]` entries with driver/vehicle/number/team, and a finished car's
  `RaceTime=0:01:54.320` (so RaceTime is populated when the session records it; the earlier
  0 value was an unfinished car).
- Unverified yet: the multi-car slot ORDER (the original's single-car sample cannot show it) and
  `LapDistanceTravelled`/`Penalty` (placeholders).

## Multi-car slot order (checked 2026-12-21)

The journey's race INI and its race XML list the same 7 drivers in the same order:

```
XML  Position 1..7: Boris Derichebourg, Arjan van der Zwaan, Walter Lechner,
                    Christophe Bouchut, Niko Wieth, Alex Caffi, Shovas (player, P7)
INI  Slot000..006:  the same names in the same order
```

So the port writes `[SlotNNN]` in the session's position order, the same order as the XML's Driver blocks. Whether the ORIGINAL puts the player first or lists by position is not known (its captured sample had one car) - recorded as the open question, not assumed.

## RaceMode for qualifying/warm-up: not collected (3 attempts, 2026-12-21)

Attempts with `ORIG_KEEP_Y=663` (keep the Sat-4pm qualifying row ticked) and `ORIG_TICK_Y=663` (click it back on; the harness knobs `a24b045`/`bb9ab43`, guard `34a0366`):
- run190: monitor opened on 'qualifying 2' but the old guard aborted before entering;
- run191: the game had persisted the weekend state - the kept row was already consumed and the session opened on 'race';
- run192: row clicked ON yet the session still opened on 'race' (the weekend state machine is past qualifying).

The entry-time `raceresults.txt` therefore only ever showed `RaceMode=3` (race) plus the dedicated-server sample's `5` (practice). The port writes 3 for race and 5 for the other kinds as a documented assumption until an original sample exists.

## Multi-car original race: the SP results list only the player (runs 195-196)

With 5 AI opponents actually in the field (`ORIG_KEEP_OPPONENTS=1`, `fc9799b`; run196's summary kept them), the finished original race still wrote a single `[Slot000]` - the player's car:

```
[Slot000]
Driver=Shovas
Vehicle=Porsche GT3-RS
VehicleNumber=3064
Team=AB Motorsport
Penalty=0
Laps=6
LapDistanceTravelled=4892.466309
BestLap=1:55.356
RaceTime=0:11:42.211
[END]
```

- So the original's single-player `raceresults.txt` carries the PLAYER's entry only; the `[SlotNNN]` ordering convention between cars does not exist there (it may exist for the dedicated server, unobserved). The port currently lists every driver in `[SlotNNN]` in position order - a divergence to weigh when the writer is next touched (the original's SP file has one slot).
- `LapDistanceTravelled=4892.466309` appears IDENTICALLY in two different races at 4Imol (different BestLap/RaceTime), so it is a track-derived constant (Track Length 4920.2456 - 27.7793), not a measured distance. The port writes 0 (placeholder) until that derivation is understood.

## LapDistanceTravelled: track-dependent (second sample)

| track | Track Length (AIW path) | LapDistanceTravelled | difference |
|---|---:|---:|---:|
| 4Imol | 4920.2456 | 4892.466309 | 27.779291 |
| 4Monza | 5782.6401 | 5722.563965 | 60.076135 |

The offset is NOT a constant: it is the track's. The most consistent reading is that
LapDistanceTravelled is the distance the car actually DROVE in the lap (an odometer along the
racing line, which cuts the AIW path more on some tracks), while Track Length is the AIW's path
length. It is identical across races on the same track (two 4Imol races: the same 4892.466309),
so it is a property of the track's line, not of the race.

To plumb it in the port one would integrate the car's driven distance over the final lap (the
shared map has a lapDist column; the results data does not keep it yet). The port keeps its 0
placeholder until then.

### Which derivation? (two candidates, both track-specific)

The value is identical to 6 decimals across two races at the same track (4892.466309 twice at
4Imol, from races with 0 and 5 opponents), so it is a track-derived constant, not a per-race
odometer - the "driven line" reading is weakened by that exactness:

1. **Path geometry**: the sum of the AIW waypoint segment lengths (the path's actual length)
   against the AIW's declared Track Length - a pure track constant.
2. **Grid to line offset**: the distance from the player's grid slot to the line - also track
   specific, but slot-dependent, and the two 4Imol races had different fields (P1 vs mid-grid)
   with the SAME value, which argues against this one.

Reading 1 is the more consistent with the data; it is not yet verified (a port-side sum over
the loaded path would settle it). The port keeps 0 until then.

### Path-geometry reading refuted by the port's own path model

The port's AIW load line (e.g. the journey's log) reads
`ai aiw: keys read, 1124 points, lap 4920.2 m (track.c 4920.2), lines 1, line at 4920.1, sector 1 1349.5, sector 2 3219.2`
- the main path's length IS the AIW's declared Track Length (4920.2 at Imola), so
LapDistanceTravelled (4892.47) is not the path's geometric length.

An offline sum over the AIW `[Waypoint]` section cannot separate the branches either: it
gives 7106.97 m at Imola and 9363.89 at Monza - the main path plus the interleaved pit path
(~2186 / ~3581 m), which the port's own reader distinguishes (`lines 1`).

So the derivation remains open: the value is a track constant 27.779 m (Imola) / 60.076 m
(Monza) below the path length, and the grid-offset candidate is unverified (the two 4Imol
races both had the player on pole, so their identical value does not rule it out after all -
the earlier argument against it assumed different grid slots). The port keeps 0.

### Grid-to-line candidate refuted too; the driven-line reading is what survives

Measured from the port's own logs against the AIW:
- pole grid position (from `gridplace: d=0 ... pos=`) is ON the path: nearest waypoint distance 0.000 m (Imola -265.184,406.973; Monza 320.415,-363.407), 2-3 m from the path's first point;
- the finish line is at the END of the path (the port logs `line at 4920.1`), so the grid-to-line distance is a full lap, not 27.8/60.1 m.

So both the path-geometry and the grid-offset readings are refuted. What survives: LapDistanceTravelled is the distance the car DROVE in its lap (the racing line, which cuts the AIW centreline), deterministic for the AI's line - which also explains the exact repetition at 4Imol (both races were Autopilot-driven, so the same line): 27.8 m of 4920 at Imola (0.56 %), 60.1 m of 5783 at Monza (1.04 %), both typical racing-line shortenings. The earlier argument that exactness rules this out assumed a human driver; with the same AI line it does not.

Plumbing it in the port is therefore the driven-distance integration over the final lap (still a future unit); the port keeps 0.

## LapDistanceTravelled plumbed (2026-12-21)

The driven-lap odometer now reaches the INI: `session_clock` integrates the player's |v| dt
(`game/race_session.c`, `race_lap_odo_take`), `finish_lap` takes it at the line
(`game/race_results.c`), `results_lap_distance` stores it per car (`game/results.c/h`) and the
INI writer prints it.

Validation (`ini_laps4`, Donington/Viper, AI-driven 2 laps):
`LapDistanceTravelled=3948.669189` for the last completed lap, against the AIW path length
3987.8853 - 39.2 m shorter (0.98 %), the same magnitude as the original's racing-line offsets
(0.56 % at Imola, 1.04 % at Monza). So the placeholder is gone and the value is a real driven
distance, consistent with the surviving derivation.

Fourth attempt (run200, fresh weekend after the finished race): the row click is a TOGGLE on the persisted state, so "clicked ON" can turn an already-on row off; the monitor again opened on 'race' and the entry file again read `RaceMode=3`. Four attempts (190-192, 200) did not produce an entry-time file from a qualifying session: the one qualifying monitor (run190) was aborted before the session opened. Recorded as not obtainable with this harness flow; the port keeps 3 for race and 5 otherwise as a documented assumption.

## The Penalty field: candidates recorded, not guessed (2026-12-21)

Every captured original file has `Penalty=0`, so its meaning is unobserved. What the port already has:
- the race's penalty queue `g_pen[]` (type stop-go / drive-through / time, seconds `secs`, laps to serve; the flag adds `secs + 25` to the race time, `game/race_results.c` pen_line);
- the multiplayer ballast, written in the XML as `<PenaltyMass>` (`game/results.c:682`).

So `Penalty` could be a penalty time (seconds), a count/type, or the ballast - the name is ambiguous and none is evidenced. The writer keeps 0, which matches every original sample. Settling it needs an ORIGINAL race with a penalty (e.g. a deliberate cut) that reaches the results page - a dedicated experiment, not a guess.

### Penalty experiment (run 205): stays 0

Deliberate off-track excursion (A + full left off the road), then Autopilot finished the 6-lap race and the CONTINUE route wrote the final file: `Penalty=0` again (LapDistanceTravelled 4892.466309, BestLap 1:56.118, RaceTime 0:11:46.943).

So the field is 0 even after an off-track excursion in a finished original race - either the game issued no penalty, the field is not a penalty time, or a single cut is not enough. It stays unobserved non-zero; the port keeps 0 (as every sample shows).

## SP slot listing aligned with the original (2026-12-21)

`gtr2_ini` now writes only the player's entry as `[Slot000]` when `net_active()` is false (the
original's single-player behaviour, captured: one [Slot000]); multiplayer keeps every slot.
The journey check asserts exactly one [Slot] section.

Validation (`ini_laps5`, Donington/Viper, AI-driven): the INI holds
`[Slot000] Driver=Shovas ... Laps=2 LapDistanceTravelled=3950.689453 BestLap=1:30.133` and `[END]`
only, and the checker reports `GTR2 INI: raceresults.txt slots=1`.

## Journey rerun with the stricter checker: PASS (2026-12-21/22)

Fresh Race Weekend journey (`journey_ini2`, 4Imol/GT3-RS, 0.5-min sessions, 1 lap, 6 opponents), checker with the exact-one-[Slot] assertion:

```
transitions: ['1->5', '5->6', '6->7']
GTR2 INI: raceresults.txt slots=1
results XMLs: 4 (7 drivers each; race XML player at P7, grid present)
M3 JOURNEY CHECK: PASS (transitions, finish+menu, XMLs, positions, player)
```

So the SP-only INI listing and its assertion hold end-to-end beside the inherited XML journey checks.

### Repeated cuts (run 206): still Penalty=0

Three off-track bursts (`ORIG_CUT_N=3`, `18be749`) then the Autopilot finish: `Penalty=0` again (Laps=6, BestLap 1:56.200, RaceTime 0:11:52.669).

With one cut and three cuts both at 0, the field is not a cut-penalty counter - it may be a served stop-go/time penalty or the ballast, none of which this flow produced. It stays 0 in the port, as in every original sample; a nonzero sample would need a scenario the game actually penalizes (a served penalty or /setmass), which the harness does not script.

**Correction (2026-12-31):** The previous first-line equality claim was wrong: the port used `%s` on a zero-filled array and emitted no NUL bytes. Card99bw adds the twelve bytes and tests the exporter by length; see [header evidence](gtr2_results_header_nul_20261231.md).
