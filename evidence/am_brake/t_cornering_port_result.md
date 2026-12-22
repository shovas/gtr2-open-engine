# cornering cornering row, port arm: result (2026-12-21)

Against the pre-registration (`t_cornering_preregister.md`), n=3 runs of
`cornerdrive=100,50,0.6,0.35,2` on 4Imol, 03064_NGT_PORSCHE_GT3.

| run | corner window | lines | end speed | mean lat g (last 1 s) | surf != DRY |
|---|---|---:|---:|---:|---:|
| n1 | 12.70-14.73 s | 25 | 75.6 km/h | 0.734 g | 0 |
| n2 | 12.67-14.73 s | 25 | 75.3 km/h | 0.731 g | 0 |
| n3 | 12.70-14.73 s | 26 | 75.4 km/h | 0.723 g | 0 |

- **Mean lateral g (last 1 s of the hold): 0.729 g, spread 0.011 g** across the three runs.
- End speed consistent (75.3-75.6 km/h, spread 0.3).
- All three ended with "hold done" (no off-line or surface guard trips), all four wheels DRY on every
  logged sample of the hold.
- Matches the pre-registered expectation (~0.7-0.8 g; lat g rising as speed builds at constant steer).

This is the port arm only. The row's original arm needs the original-side cornerdrive equivalent
(key-based steer hold through am_diff), a following unit; F0 unblocked original runs.
Raw: the `measure_n1`–`measure_n3` scratch outputs (not retained here).
