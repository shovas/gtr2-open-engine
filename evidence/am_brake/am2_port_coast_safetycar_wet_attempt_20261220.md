# AM2/AO4 SafetyCar wet coast: not measurable (deviation, 2026-12-20)

`scripts/am_brake.sh --engine port --n 3 --start 650 --mode coast --coast-gear ingear --track 4Monza --veh SafetyCar.car --wcond 1.0`

Result: `BAND_MISSING peak=47.8 coast=762` (650), `peak=46.7` (651), `peak=47.2` (652) - NO VALID RUNS.

Telemetry (run650): the car sits at 0 km/h with throttle held (rpm 6442, gear 0) for ~8 s of the accel phase - launch wheelspin - then crawls to a 47.8 km/h peak, gets to gear 3 at ~14 km/h (rpm ~5470), veers from x=322 to x=280 and stalls (0 km/h by et 22). Surf stays 0.0 throughout (never left the track material). Dry SafetyCar runs 560-562 with the same shift taps reached ~155 km/h peak, so the wet condition is the difference.

- `SafetyCar.tyr` has multiple compounds including Intermediate (`WetWeather=1`) and `WetLatLong=(1.100, 1.100)`, so it is not a simple "no wet tyre" case. Cause of the extreme wet launch wheelspin is unexplained (port behaviour vs content) and there is no original-side observation to decide it.
- No retry with more throttle time: wheelspin, not insufficient hold, is the limit (do not rerun a failed recipe blindly).

Conclusion: wet coast breadth for the SafetyCar is not measurable with this harness. GT3 wet coast remains the wet coast datum (`am2_port_coast_gt3_wet_4monza_20261220.md`). Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run650-652/`.
