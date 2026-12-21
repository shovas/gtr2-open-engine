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
