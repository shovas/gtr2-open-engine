# G002 port arm: lateral g against held steer (2026-12-21)

`cornerdrive=100,50,0.6,STEER,2` on 4Imol, 03064_NGT_PORSCHE_GT3, n=3 per steer.
Metric: mean logged lateral g over the last 1 s of the corner hold, surf 0/0/0/0 required.

| steer | runs | corner window | mean lat g | spread | notes |
|---:|---|---:|---:|---:|---|
| 0.35 | 3 | ~2.0 s | 0.729 g | 0.011 | full 2 s hold, all clean (`t_g002_port_result.md`) |
| 0.50 | 3 (steer05_n1-3) | 0.7-1.2 s | 0.772 g | 0.047 | stopped by "wheel off the dry surface"; one surf sample at the stop |

- The port's corner response rises from 0.729 to 0.772 g (+0.043 g) for +0.15 steer at a 50 km/h entry; the 0.5-steer windows are short and looser (the car leaves the dry surface sooner), so the second point is less precise.
- The port arm has no original counterpart at a matched held steer (the original's key is binary full lock, mean 0.860 g at ~100 km/h) - this curve documents the port's own response only.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/g002/steer05_n{1,2,3}.stdout`.
