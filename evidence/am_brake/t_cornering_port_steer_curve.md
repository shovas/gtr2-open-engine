# cornering port arm: lateral g against held steer (2026-12-21)

`cornerdrive=100,50,0.6,STEER,2` on 4Imol, 03064_NGT_PORSCHE_GT3, n=3 per steer.
Metric: mean logged lateral g over the last 1 s of the corner hold, surf 0/0/0/0 required.

| steer | runs | corner window | mean lat g | spread | notes |
|---:|---|---:|---:|---:|---|
| 0.35 | 3 | ~2.0 s | 0.729 g | 0.011 | full 2 s hold, all clean (`t_cornering_port_result.md`) |
| 0.50 | 3 (steer05_n1-3) | 0.7-1.2 s | 0.772 g | 0.047 | stopped by "wheel off the dry surface"; one surf sample at the stop |

- The port's corner response rises from 0.729 to 0.772 g (+0.043 g) for +0.15 steer at a 50 km/h entry; the 0.5-steer windows are short and looser (the car leaves the dry surface sooner), so the second point is less precise.
- The port arm has no original counterpart at a matched held steer (the original's key is binary full lock, mean 0.860 g at ~100 km/h) - this curve documents the port's own response only.
- Raw: the `steer05_n1`–`steer05_n3` scratch outputs (not retained here).

## Entry-speed x steer grid (with the fixed map, 2026-12-21)

Window rule: corner onset + 0.75 s, 1 s; surf 0/0/0/0.

| entry | steer | log lat g (n) | map abs(ax) (n) |
|---:|---:|---:|---:|
| 50 km/h | 0.35 | 0.661 (n=3 mean) | 0.267 (n=3 mean) |
| 70 km/h | 0.35 | 0.964 (5) | 0.742 (20) |
| 50 km/h | 0.50 | 0.772 (n=3 mean) | - |
| 70 km/h | 0.50 | 1.172 (4) | 1.507 (20) |

- Both metrics rise with entry speed and with steer, as expected for the same car.
- The map estimate and the heading-rate value disagree in a speed-dependent way (map lower at 50 km/h, higher at 70 km/h with 0.5 steer): the map is a local-velocity-difference ESTIMATE with real noise, so the log value stays the primary port number.
- The entry-70 windows are short (the 3 m guard ends the hold at ~1.4 s), so their n is small; the 50 km/h points have full 2 s holds.

## Entry 60 km/h (run port_e60) and the truncation caveat

`cornerdrive=100,60,0.6,0.35,2`: entry 60.5 km/h at t 13.03, stopped at 14.38 (3 m guard), so the pre-registered 1 s window only has ~0.6 s of data.

Recomputed over the common sub-window [onset+0.75, +1.35] s for all entry speeds (single runs):
0.624 g (50), 1.078 g (60), 0.940 g (70) - non-monotonic and noisy (n 3-8).

Conclusion: the higher-entry points are not usable as a curve - the 3 m guard truncates the hold and one run is too noisy. The port arm's tight number stays the entry-50 one (0.729 g, n=3, spread 0.011); the map-based metrics are recorded per point in the grid table but should not be read as a curve.
