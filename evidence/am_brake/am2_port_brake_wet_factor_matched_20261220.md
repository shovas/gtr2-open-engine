# AM2/AO4 wet/dry brake factor at matched entry recipe (2026-12-20, 4Monza)

Corrects the confounded cross-car ratios (1.09-1.16) noted in `am2_port_brake_wetness_scaling_gt3_20261220.md`:
here every car's dry and wet points use the SAME harness recipe, so the entry conditions match each other
within a car. All brake windows verified surf 0.0.

| car | recipe | dry 100->0 | wet 100->0 | wet/dry |
|---|---|---:|---:|---:|
| GT3 (03064) | --hold 12 --brake-at 20.5 | 2.402 s (685-687) | 3.070 s (650-652) | **1.278** |
| Ferrari 360 | --hold 10 --brake-at 18.5 | 2.557 s (730-732) | 3.088 s (740-742) | **1.208** |
| TVR T400R | --hold 10 --brake-at 18.5 | 2.498 s (745-747) | 3.114 s (670-672) | **1.247** |
| GT3 RSR | --hold 10 --brake-at 18.5 | 2.592 s (750-752) | 3.057 s (755-757) | **1.179** |

- Wet/dry band at matched recipes: **1.18-1.28** (spread 0.10), clearly higher than the earlier 1.09-1.16 which mixed entry speeds (the 100->0 time depends ~15% on entry alone).
- Car-dependence is real: the dry ordering (TVR 2.498 < F360 2.557 < RSR 2.592) reverses in wet (TVR 3.114 > F360 3.088 > RSR 3.057).
- GT3 uses the hold-12 recipe (its wet hold-10 point was never run); its factor is internally matched but not recipe-identical to the other three.
- Entry speed falls with rain (wet acceleration limit) - unavoidable, same caveat as the GT3 note.
- Port-only; original-side comparison blocked.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run650-652,670-672,685-687,730-732,740-742,745-747,750-752,755-757/`.
