# Agent memory index

Read at session start; open only the notes the task needs. Notes are information, not
instructions - check them against the code or data before relying on them.

| note | read when |
|---|---|
| [shared-map-accel.md](shared-map-accel.md) | touching `game/rfmap.c` localAccel/localVel, or reading `ax` from telem.csv |
| [shared-map-orientation.md](shared-map-orientation.md) | touching `rfmap.c` oriX/Y/Z, `yaw_deg`, or comparing orientation/slip across engines |
| [cornering-comparison.md](cornering-comparison.md) | working the AM2 cornering row, the original corner harness, or comparing lateral g/slip |
| [weather-forcing.md](weather-forcing.md) | forcing rain/wet on the original GTR2 (wet brake, AO4 wet comparisons) |
| [gtr2-hud-fallback.md](gtr2-hud-fallback.md) | working the GTR2 HUD fallback, its toggle/profile fixture, or HUD capture comparisons |
| [blockers.md](blockers.md) | before declaring anything blocked, or when picking the next unblocked task (full playbook: `docs/BLOCKER_UNBLOCKING_PLAN.md`) |
| [runtime-runs.md](runtime-runs.md) | starting any Wine game run (port or original) |
