# AM2/AO4 port neutral-coast in wet (GT3, 2026-12-21, 4Monza)

`scripts/am_brake.sh --engine port --n 3 --start 800 --mode coast --coast-gear neutral --track 4Monza --veh 03064_NGT_PORSCHE_GT3.car --wcond 1.0`

Script band 165->145: BAND_MISSING (wet peak 141.8-142.5).

## Windows (wet runs 800-802 vs dry neutral 545-547)

| window | dry decel (surf bad) | wet decel (surf bad) | clean pair |
|---|---:|---:|---|
| 140->130 | 5.507 m/s² (11/11/11) | 1.103 m/s² (0/0/0) | no (dry surf-mixed) |
| 135->125 | 5.684 m/s² (10/12/11) | 1.334 m/s² (11/11/5) | no |
| 130->120 | 5.503 m/s² (5/8/5) | 1.616 m/s² (24/24/17) | no |
| 125->115 | 5.381 m/s² (0/3/0) | 1.306 m/s² (21/21/28) | no |

## Reading

- No clean dry/wet pair exists for neutral coast: the neutral car leaves the road (4Monza's straight end) inside these windows, and in the dry its off-road excursion inflates the decel (5.4-5.7 m/s² - the same surf2 transient documented in `evidence/ao2/am2_neutral_coast_lower_window_anomaly.md`).
- The wet neutral-coast decel in the first clean window is 1.103 m/s² (140->130), in line with the dry neutral clean segment at higher speed (~1.3 m/s² from the 165->157 segment) - i.e. neutral coast is dominated by aero/drag and is not measurably wet-sensitive.
- Recorded as breadth data with no clean comparison; not promoted.
