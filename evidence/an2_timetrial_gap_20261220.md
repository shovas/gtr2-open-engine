# AN2: Time Trial UI presence vs engine gap (2026-12-20)

- GTR2 UI (`${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/UIData/gtr2ui.mnu`) contains Time Trial UI entries: `APP_BUTTON_GAMEMODESELECT_TIMETRIAL` (line 6142), `RACEDAY_TIMETRIAL` (7881), `FULLGRID_TIMETRIAL` (8131+), `MONITOR_TIMETRIAL` (8354+), `APP_BUTTON_TIMETRIAL_ONLINE_EXCHANGE` (8536).
- Port/engine code has no Time Trial session kind or handling (`grep TIMETRIAL/Time Trial in game/*.c game/*.h` returns nothing; `game/race.h` session kinds are 0 test day, 1-4 practice, 5 qualifying, 6 warm-up, 7 race).
- Conclusion: UI surface exists in content, but engine has no distinct Time Trial session kind/flow (mission inventory row 10 PART). No fix attempted (needs behavior/reference evidence beyond menu presence).
