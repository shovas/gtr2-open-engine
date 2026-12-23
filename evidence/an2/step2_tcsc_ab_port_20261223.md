# Step 2 TC/SC A/B (planner_review_20261223a) — port-side partial (2026-12-23)

## TC A/B (port, coast maneuver) — not a discriminator
Same maneuver as Arm 1A dry-window (30 km/h entry, throttle 0 after entry = coast, full lock right, hold 2s, offpath 20m, 4Imol/996 GT3, setup_orig.svm). Only TC varied; all other aids 0.

- cm48_tc2 (`Throttle Control=2`, aid `tc2 abs0 sc0 ol0 sh0 bh0`): full-lock 30.4->25.3 km/h, lat 0.49->0.68->0.56 g, lon ~-0.21 g, surf 0. Log `/tmp/open-gtr2/evidence/an2/cm48_tc2/log.txt`.
- cm49_tc3 (`Throttle Control=3`, aid `tc3 abs0 sc0 ol0 sh0 bh0`): full-lock 28.0->23.0 km/h, lat 0.49->0.57->0.46 g, lon ~-0.20 g, surf 0. Log `/tmp/open-gtr2/evidence/an2/cm49_tc3/log.txt`.

Result: no meaningful difference in this coast maneuver (TC has no throttle to cut). A TC discriminator needs throttle applied (planner's Arm 1A throttle-held case), but the 60 km/h throttle-held aids-off Arm 1A went off-surface on both engines (see step1 note). A lower-speed throttle-held TC A/B remains to be designed.

## SC A/B
Not run (port SC level 1 vs 2 needs a maneuver that triggers SC; not executed this turn).

## Original side
Not run (would require fresh original runs 245/246 per plan). ORIG_AIDS_OFF exists in am_diff; TC/SC level override would need small harness extension.

## Context
Step 1 aids-off showed the radius/slip gap persists with all aids off (Arm 1A dry-window: port R +7.4% wider, slip 2.9° more negative at matched 34 km/h; repeatable). So TC/SC level mismatch is a real code-level parity issue (see planner review) but not the sole cause of the observed gap.

## Throttle-held TC discriminator probe (port, 20 km/h entry, steer 0.4, throttle 1.0) — messy
Attempted a dry throttle-held discriminator: `cornerdrive=4,20,1.0,0.4,2.0,2,1,0.15,20.0`.
- tcdisc_tc2 (aid tc2): stayed on dry surf through hold but slid/spun (lat flipped to -1.65 g). Log `/tmp/open-gtr2/evidence/an2/tcdisc_tc2/log.txt`.
- tcdisc_tc3 (aid tc3): similar, ended "wheel off the dry surface" (surf -1) at t=13.50. Log `/tmp/open-gtr2/evidence/an2/tcdisc_tc3/log.txt`.

Not a clean discriminator. Both messy at this point/steer; TC level did not produce a clearly interpretable steady-state difference in this probe. The code-level TC mapping mismatch remains evidenced by planner review (`physics_assembly.c` maps GTR2 TC 2 -> RF1 medium 0.60, GTR2 expects high 0.90) — not re-proven by this runtime probe.
