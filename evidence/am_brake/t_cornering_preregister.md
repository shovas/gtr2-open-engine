# cornering pre-registration: cornering grip row, port arm (2026-12-21)

Written before the runs.

- **Corner / entry point:** 4Imol AI path point 100 (placement), heading on along the path.
- **Entry speed:** 50 km/h (pursuit-tracked to the line; off ~1 m at entry per test 8).
- **Corner inputs:** throttle 0.6, steer 0.35 (left, +), no brake, gear 1.
- **Hold:** 2 s (the car reaches the 3 m guard at ~2 s, so the hold ends cleanly).
- **Arms:** n=3 port runs, same car (03064_NGT_PORSCHE_GT3), same track, same recipe.
- **Measured quantity:** mean lateral g over the last 1 s of the corner hold (from the 0.1 s log), and the
  speed at the hold's end. Valid only if all four wheels read DRY (surf 0) throughout the hold.
- **Prediction (direction, port-internal):** the lateral g rises through the hold as speed builds
  (constant steer, increasing speed); mean over the last 1 s expected ~0.7-0.8 g from test 8. The row's
  cross-engine comparison (original arm) needs the original-side cornerdrive equivalent (am_diff key
  holds), a following unit.
