# AN2 results XML structure spot-check (2026-12-20)

Port-produced results XML compared to RF1-family reference (NOT original GTR2).

- Port sample: `dist/rfpc/run/t18_run/UserData/Log/Results/2026_12_18_01_09_30-11SQ.xml` (GTR2 4Monza, 03064 NGT Porsche GT3)
- RF1 reference: `${TMPDIR:-/tmp}/open-gtr2/game-installs/RF1Vanilla/UserData/LOG/Results/2024_02_27_23_34_35-13ST.xml`

## Observed
- Same rFactorXML/RaceResults schema shape: Setting, PlayerFile, DateTime, TimeString, TrackVenue/Course/Event/Length, GameVersion, ConnectionType, RaceLaps/Time, MechFailRate, DamageMult, Fuel/TireMult, VehiclesAllowed, ParcFerme/FixedSetups/FreeSettings/FixedUpgrades, session block (Qualify/TestDay etc), Stream/Score, MostLapsCompleted, Driver fields.
- Port writes `GameVersion 1.255` (RF1 shows `1.255g`) - version string differs by product.
- GTR2 car (.car) uses `classes=` not `Category=`; port results code reads `Category` (`game/results.c:303`) so CarType/CarClass were empty in sampled port GTR2 result. RF1 .veh has `Category` so RF1 results populate CarType/CarClass. Potential fidelity gap: GTR2 results may expect different class source; **not fixed** (no original GTR2 results XML to confirm expected values).

## Status
Structural comparison only (RF1-family). Original GTR2 results file comparison still missing (no original GTR2 results in install; original harness flake blocks generation).
