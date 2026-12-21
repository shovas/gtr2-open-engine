# AN2: Category/Classes reference investigation (2026-12-20)

## Finding
- `game/results.c` reads `Category` and derives `CarType` = last comma component; `CarClass` = DisplayClassOverride or CarType fallback. Same as `../Open-rFactor/game/results.c`.
- GTR2 `.car` files (sampled NGT Porsche 996 GT3 RS, Ferrari 360) contain `classes="FULL, 2003, NG_2003, ..."` and no `Category=` key.
- RF1 `.veh` contains both `Category="Kodi,2005 ZR"` and `Classes="SRGP 2005 ZR AType"` (different fields/semantics).
- Open-rFactor treats `Classes` as the vehicle class-membership list split at spaces/commas/tabs (apps.c:1187/2426/2472/8040: "VEH Classes", "VehicleClassSetting (the VEH's Classes)"). So GTR2 `classes=` maps to RF1 `Classes` (membership/filter list), not to RF1 `Category` (hierarchy giving CarType).

## Conclusion
No safe mapping from GTR2 `classes=` list to results `CarType/CarClass` without original GTR2 results-file evidence. Leaving empty (current behavior) is honest; guessing would risk wrong values. Blocked on original-format evidence.

## Update 2026-12-21: the original results FORMAT found (INI text, not XML)

The original GTR2 writes its results as INI-style text under `UserData/Log/Results/` (and the
dedicated server's `Log_Dedicated/Results/`), not XML. Available samples after today's original
runs:
- `UserData/Log/Results/raceresults.txt` (today's race, 4IMOL):
  `//[[gMa1.000f (c)2004 ]]` header line, `[Header]` (Game=GTR2, Version=1.100, TimeString, Aids),
  `[Race]` (RaceMode=3, Scene=GAMEDATA\LOCATIONS\IMOLA\4IMOL.TRK, AIDB=...4IMOL.AIW,
  Race Length=0.100, Track Length=4920.2456).
- `UserData/Log_Dedicated/Results/Probe_*_Practice1.txt`: same structure, RaceMode=5.

Consequences:
- The port's results output is RF1-family XML (`evidence/an2/port_quitafter_cleanexit_SR.xml`), a
  different FORMAT from the original's INI text - a real fidelity gap for the results row (AN2/M3),
  independent of the class mapping.
- The per-driver standings section (which would carry the class/category strings) is absent from
  every available original file: the race is killed rather than finished, so the mapping stays
  blocked until an original results file with standings is produced (a finished or properly exited
  original race).

## Update 2026-12-21 later: AI-finish attempt (run 151) - standings still not written

Tried to make the original write a results file WITH standings: `No AI Control=0` in the profile (applied - `[fix] No AI Control="0"`), the summary DISTANCE slider clicked to its minimum (10 % -> 6 %), then key `i` (Control - Toggle AI Control = DIK 23) after entering the cockpit, 240 s wait.

Outcome: the car never moved (finish.png: still at the grid, dash 3:53.5, race running); `raceresults.txt` was rewritten at session ENTRY (16:34:42) with `Race Length=0.060` but still only `[Header]`/`[Race]` - no standings section. The AI toggle did not take (reason unknown; the key press may be ignored outside multiplayer, or the binding differs).

Conclusion: the standings section needs a genuinely finished race (6 % of the race at ~100 s/lap is ~10 min with the AI actually driving) or the dedicated server; both are larger units. The mapping stays blocked with the format gap already recorded (XML vs INI).

## Update 2026-12-21: AI toggle is a dead end (run 152, key-delivery diagnostic)

`ORIG_AI_DEBUG=1`: screenshots before/after `m` (Change View, visibly observable) and after two `i` presses. `ai1_after_m` differs from `ai0` (the m key is delivered and changes the view), while `ai2_after_i` shows the car still stationary at the grid (000 km/h, lap 0:06.6) - the Toggle AI Control key does nothing in this single-player session even with `No AI Control=0`. The AI-finish route to a standings file is therefore closed without further guessing; the remaining routes are the dedicated server (needs AI cars configured) or a finished/or properly exited race (a larger unit).

## Update 2026-12-21: AI-finish route closed (run 153)

Retry with two `i` presses (the sequence that left `control=1` in run 152), 12 distance-slider clicks and a 360 s wait: finish.png at race time 5:51.8 still shows the car stationary at the grid (000 km/h), and the game then ended ("game died after DRIVE"). `raceresults.txt` was rewritten at entry (17:01:18) again with only [Header]/[Race].

Verdict: the AI-control toggle does not put the car under AI driving in this single-player configuration (the control flag flips but the car never launches). The standings-file routes left are the dedicated server with AI cars or a properly exited race - both larger units. The Category/classes mapping remains blocked; the format gap (original INI text vs port XML) is recorded and stands.

## The end-state evidence: the known PlayerFile::Restart crash

After run 153, `UserData/Log/trace.txt` ends at `plrfile.cpp 3833: Entered PlayerFile::Restart()` - the documented restart crash signature already recorded in am_diff's comments (minidumps 06:18:08/06:24:18 from earlier probes). The original cannot complete the session-end restart in this setup, so no standings section can be written until that crash is fixed - which is the real blocker, and a separate unit.
