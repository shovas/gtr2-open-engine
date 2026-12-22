# cornering: cornerdrive mode implemented (port tool, 2026-12-21)

`cornerdrive=K,ENTRY_KMH,THROTTLE,STEER,HOLD[,T[,GEAR]]` in `game/main_drive_tests.c` (+ parser in
`main_autotest_read.c`, call in `main_drive.c`, externs in `main_internal.h`).

- At T s of the session clock (2 without), once green: the player's car is put standing on AI path point K
  heading on (race_test_put, as putwp).
- Entry phase: full throttle in GEAR (1 without), steered by pure pursuit (aim ~10 m along the path,
  direction chosen to agree with the heading), until ENTRY_KMH.
- Corner phase: THROTTLE and STEER (signed, + left) held HOLD s.
- Every 0.1 s: t, speed, gear, rpm, steer, lateral g (v*dpsi/dt), longitudinal g (dv/dt), the four wheels'
  `TERRAIN_SOUND_*` surfaces (phys_probe), position, distance to the nearest path point.
- Stops when the hold ends, any wheel leaves DRY (0), or the car is 3 m off the path (5 m during entry).

## Development record (each step from telemetry)

| test | result | lesson |
|---|---|---|
| 1 | 0 km/h at the rev limiter | race_driving() is true before green; the car is held - added the race_green() guard (as walldrive) |
| 2 | drove off in circles to gravel | nearest path point can belong to a branch running the other way (heading error near pi) |
| 3 | followed the line 0.5-2.7 m but stopped at 76.5 km/h | 3 m entry guard too tight for P-heading tracking |
| 4 | same, stop at 3.17 m | - |
| 5 | entry 80.4 reached; corner stopped at once (3.18 m) | entry leaves the car ~2 m off-centre |
| 6 | corner stopped at 3.30 m | P on heading does not remove lateral offset |
| 7 | corner stopped at 3.39 m | pure pursuit added (aim 10 m ahead) |
| 8 | **corner held t 12.68-14.70 s** | entry 50 km/h: off ~1 m; steer 0.35, lat g 0.24 -> 0.82, speed 50.6 -> 74.9 km/h, surf 0/0/0/0 throughout, stop at 3.05 m off |

## Status

Functional; test 8 is the first sustained-corner log. Raw:
the eight `cornerdrive_test` stdout files (scratch outputs, not retained here).
