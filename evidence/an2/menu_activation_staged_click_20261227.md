# Original GTR2 staged menu click probe — 2026-12-27

## Method

The owned `UIData/gtr2ui.mnu` `MAIN MENU` page defines
`APP_BUTTON_GAMEMODESELECT_DRIVINGSCHOOL` at canvas rectangle `(50,270)-(390,300)`, with
`Actions="Release"` and target `DRIVERSTANDING_SCHOOL` (lines 6153–6165 in the writable copy).
At 1280×1024, the UI canvas scales to the window as 1.6×1.7067; the attempted center was client
point `(512,486)`. This route used the external navigation tool's measured staged click timing:
30 ms hover, 30 ms held-left, 30 ms after release, then move to a parking point. That differs from
the earlier one-shot `mouse_event` attempts. No further keys or clicks were sent.

## Observation

Before the click, OCR verified `SINGLE PLAYER` and `RACE WEEKEND` on the actual main menu. The
staged click did not yield a Driving School or challenge-page marker. Two seconds later, the
captured display was black with no GTR2 window in the X tree. This does not establish whether the
game closed, crashed, or switched to a non-rendering state; the original trace ended in startup
setup lines and did not identify a fault. Do not treat this as successful navigation or infer a
native-Windows requirement.

## Durable captures

`../open-gtr2-evidence/menu_activation_staged_click_20261227/` contains `before.png`, `after.png`,
and both OCR text files. The existing main-menu launch evidence and probe records remain linked
from `docs/MISSION.md` and `evidence/an2/blocker_report_20261227_worker.md`.
