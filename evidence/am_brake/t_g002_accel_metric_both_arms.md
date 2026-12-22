# G002: the same window rule on both arms (mean lateral g, 1 s at onset + 0.75 s)

Metric: mean lateral g over [corner onset + 0.75 s, + 1.75 s]; surf 0/0/0/0 required.

| arm | runs | speed in window | held steer | mean lat g | spread |
|---|---|---:|---|---:|---:|
| port (cornerdrive 0.35) | port_ax_n1-3 | ~65-72 km/h | 0.35 steady | **0.661 g** | 0.015 |
| original (accelerometer |ax|) | 163-165 | 125-132 km/h | binary, max 0.19-0.42 oscillating | **0.976 g** | 0.448 |

- Port values from the cornerdrive log (lat g = v*dpsi/dt), surf clean, n=3.
- Original values from the shared map's |ax|, one run surf-contaminated (164, excluded -> n=2 mean 0.964, same spread).
- **Not a grip verdict**: speed, held steer and its stability all differ; the original's spread (0.448) dwarfs the port's (0.015), and the port's steady 0.35 lock at ~70 km/h cannot be compared with the original's oscillating lock at ~128 km/h. What the table now shows is that the metric and window rule are the same on both sides.

## Recorded anomaly: the port's map localAccel was ~0 in these runs

The port's shared-map `localAccel` (the rfmap velocity-difference estimate, `game/rfmap.c`) read 0 in 698 of 699 rows of `port_ax_n1.csv`, while speed/steer/position updated normally - unlike the am_brake runs, whose `ax` is well populated (e.g. the neutral-coast anomaly note). The port's lat g above is therefore from the log (heading rate), not the map. The cause is not investigated here; recorded for the planner.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/g002/port_ax_n{1,2,3}.{csv,stdout}`.
