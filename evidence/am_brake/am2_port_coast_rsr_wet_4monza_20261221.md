# AM2/AO4 port in-gear coast in wet vs dry (RSR, 2026-12-21, 4Monza)

Port-only, third car for the wet coast comparison (GT3 and F360: `am2_port_coast_{gt3,f360}_wet_4monza_20261220.md`).

`scripts/am_brake.sh --engine port --n 3 --start 790 --mode coast --coast-gear ingear --track 4Monza --veh 04066_NGT_PORSCHE_GT3RSR.car --wcond 1.0`

Script band 165->145: BAND_MISSING (wet peak 146.2-147.0; the dry RSR peak is 183.8).

## Lower windows (dry runs 710-712 vs wet 790-792)

| window | dry decel (surf bad) | wet decel (surf bad) | wet/dry |
|---|---:|---:|---:|
| 145->135 | 3.297 m/s² (0/0/0) | 3.421 m/s² (0/0/0, spread 0.150) | **1.037** |
| 140->130 | 3.197 m/s² (1/4/9) | 4.098 m/s² (0/0/0) | not comparable (dry surf-mixed) |
| 135->125 | 3.149 m/s² (9/12/18) | 3.554 m/s² (0/0/0) | not comparable (dry surf-mixed) |

## Reading

The only clean pair (145->135) gives wet decel 3.7 % HIGHER than dry - the opposite direction of the GT3 (~1-2 % lower) and F360 (~1-2 % lower), and with a wet spread 3x the dry one. Across the three cars the wet effect on in-gear coast is therefore small (1-4 %) and its sign is not consistent: no reliable wet effect on coast-down is established, consistent with it being aero/drivetrain dominated. Port-only; original-side comparison blocked.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run790-792/` (wet), `run710-712/` (dry).
