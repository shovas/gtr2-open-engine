# AN2: Driving School content/engine gap (2026-12-20)

Bounded content inspection (no engine change).

- Content: `${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/GameData/DrivingSchool/` contains 20 `*.dst` lesson files + matching `*.txt` UI text files.
- `.dst` format (sample `Basics - Braking.dst`): plain key-value block:
  ```
  DrivingSchool
  {
    Track = 4Magny
    Car = 03118_NG3_ELISE.CAR
    Filter = B1
  }
  ```
- Engine: `grep -rn "\.dst\|DrivingSchool" game/*.c game/*.h` = no matches (no parser, no session flow). Confirms AN1/MISSION row 13 MISS.
- UI shells exist in `UIData/gtr2ui.mnu` (`APP_BUTTON_DRIVINGSCHOOL_*`, `DRIVERSCHOOL_ABOUTASSIST`) per AN1.

Gap remains MISS (content present, UI shell present, engine handler/parser absent). No fix attempted without reference behavior evidence.
