# G002 cornering row, original arm: first valid results (2026-12-21)

am_diff `--mode corner`, GT3-RS, 4Imol, full steering lock (the original's key is binary),
pulsed throttle (0.1 s on / 0.2 s off), steer from +5 s of A hold, 4 s hold.
Parser gate: CORNER_VBAR_TARGET=105, TOL=25, spiral rejection (vspan <= 0.15).

| run | n | window t | r (m) | resid | vbar | a_lat | vspan | valid |
|---|---:|---|---:|---:|---:|---:|---:|---|
| 116 | 21 | 80.16-81.15 | 61.70 | 0.019 | 101.6 km/h | 1.315 g | 0.034 | yes |
| 117 | 21 | 80.26-81.25 | 67.77 | 0.053 | 101.8 km/h | 1.203 g | 0.031 | yes |
| 118 | 21 | 80.12-81.07 | 73.51 | 0.099 | 100.0 km/h | 1.071 g | 0.037 | yes |
| 119 | 22 | 82.17-83.16 | 94.67 | 0.189 | 101.2 km/h | 0.850 g | 0.034 | yes |

**n=4 mean 1.110 g, spread 0.465 g** (n=3 for 117-119: mean 1.041 g, spread 0.353 g). Mean speed is consistent (~101 km/h) but the fitted radius varies 62-95 m (34 %): the maneuver is not repeatable enough yet for a tight number.

## Port vs original (row reading)

| arm | maneuver | value | spread |
|---|---|---|---:|
| port (`cornerdrive`) | 0.35 steer, 50->75 km/h hold 2 s, last-1-s mean | 0.729 g | 0.011 g |
| original (`am_diff`) | full lock, ~101 km/h, pulsed throttle, circle fit | 1.041 g (n=3) | 0.353 g |

**Not a grip verdict.** The two arms differ in speed (75 vs 101 km/h mean), held steer (0.35 vs 1.00 - the original key is binary), metric (last-1-s mean of logged lat g vs Kasa circle fit), and the original's spread (0.353 g) dwarfs any between-arm difference the port's precision could resolve. Per G002's own reading rule, a difference in held steer is a steering-model answer, not a grip answer. The port's corner number is the only tight one; the original's is the first valid original-side evidence but too scattered.

## Harness fixes that made this possible (committed)

- `37feb49`: click DRIVE again while the monitor's RACE button (red pixel) is still up - runs 110/115 had scanned a menu as the cockpit.
- `bd717ba`: observe-and-retry the summary session unticks (run114's click missed; monitor opened on qualifying 2).
- `7522773`: pulsed throttle during the hold + parser gate (speed target, spiral rejection).
- `e601c59`: A held through the steer, timings by env.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/g002_orig_corner_{smoke7,n3}.stdout`.
