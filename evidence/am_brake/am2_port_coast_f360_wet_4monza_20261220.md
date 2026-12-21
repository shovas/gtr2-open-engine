# AM2/AO4 port in-gear coast in wet vs dry (Ferrari 360, 2026-12-20, 4Monza)

Port-only, second car for the wet coast comparison (GT3: `am2_port_coast_gt3_wet_4monza_20261220.md`).

`scripts/am_brake.sh --engine port --n 3 --start 655 --mode coast --coast-gear ingear --track 4Monza --veh 03058_NGT_FERRARI_360.car --wcond 1.0`

Script band 165->145: BAND_MISSING (wet peak 140.8/140.4/140.8) - wet acceleration tops out below the band, as with the GT3.

## Surf-0 windows: wet (655-657) vs dry (580-582)

| window | dry dt | dry decel | wet dt (spread) | wet decel | dt ratio | decel ratio |
|---|---:|---:|---:|---:|---:|---:|
| 140->130 (peak edge) | 0.822 s | 3.437 m/s² | 0.839 s (0.017) | 3.370 m/s² | 1.020 | 0.981 |
| 135->125 | 0.844 s | 3.305 m/s² | 0.833 s (0.034) | 3.257 m/s² | 0.987 | 0.986 |

All windows surf 0.0 clean on both sides.

## Reading

Same picture as the GT3: wet changes in-gear coast-down by only ~1-2% (slightly lower decel) while wet braking is clearly longer (GT3 brake wet/dry 1.114). Coast-down in this range is aero + drivetrain drag, not grip-limited. Two cars now agree.

Port-only; original-side comparison blocked. Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run655-657/`.
