# B2 weather method (original harness) — 2026-12-24

## Runs (Imola, Porsche GT3-RS, brake 100->0, writable GTR2 copy)
- 260 (ORIG_WEATHER_FILE=1, seeded weather.txt SHA256 dc0cc812... in Log+Log_Dedicated, chmod 444): ambient 17.6C track 24.0C, 100->0 2.686s (dry). Weather not applied.
- 261 (same, writable): ambient 27.2C track 35.9C, 2.683s (dry).
- 262 (ORIG_WEATHER_FILE=1, ORIG_WEATHER_CHMOD=0, wrote both paths): ambient 30.4C track 39.5C, 2.635s (dry). Log_Dedicated weather.txt overwritten/restored by game/trap (backup hash 6e6991...).
- 263 (ORIG_WEATHER=2, ORIG_RAIN_AMOUNT=1.0, no weather.txt): ambient 20.0C track 19.1-19.2C (wet applied). Peak 68 km/h, no 100->0 crossing (too slow in full wet).
- 264 (ORIG_WEATHER=2, ORIG_RAIN_AMOUNT=0.5): ambient 20.0C track 21.5C, 100->0 2.759s (peak 103.5 km/h) vs dry ~2.64-2.69s (+2.7% to +4.7%).

## Working method
- PLR keys `ORIG_WEATHER` (FRACE Weather) and `ORIG_RAIN_AMOUNT` apply wet conditions in this flow.
- Seeded `weather.txt` (Log/Log_Dedicated, readonly or writable) did NOT apply wet conditions in runs 260-262.

## Open
- Full-wet stop-time target (3.05-3.15s) not captured because full-wet run did not reach 100 km/h in this harness; needs protocol adjustment.

## Positive control (valid)
- 265 (ORIG_WEATHER=2, ORIG_RAIN_AMOUNT=0.7): ambient 20.0C track 20.6C (wet applied), peak 104.7 km/h, 100->0 **3.208 s** (310 samples) vs dry 2.635-2.686s. Passes wet-condition + slowdown evidence (near/above B2 target ~3.05-3.15s).

## Recommended harness settings
- Use `ORIG_WEATHER=2` (or 3) + `ORIG_RAIN_AMOUNT` (0.5-0.7 reaches 100 km/h on Imola; 1.0 did not reach 100 km/h in this run) rather than `ORIG_WEATHER_FILE=1`.
