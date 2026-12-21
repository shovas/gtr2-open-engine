# AM2/AO4 wetness scaling of brake 100->0 (GT3, 2026-12-20, 4Monza)

## wcond semantics (from the code, `game/race.h` race_test_weather_cond)

The rain strength is `(C - 0.70) / 0.30` by the game's law. So:
- `wcond=0.5` -> negative -> **no rain** (NOT half wet). Measured 2.395 s (spread 0.015, runs 680-682, surf 0.0) vs dry 2.402 s (spread 0.009, runs 685-687) - equal within spread, as expected. The first "non-monotonic" reading was a wrong-value artifact.
- `wcond=0.85` -> rain 0.5. Measured 2.490 s (spread 0.041, runs 690-692, surf 0.0).
- `wcond=1.0` -> rain 1.0. Measured 3.070 s (spread 0.029).

## Monotonic curve (same recipe: --hold 12 --brake-at 20.5)

| condition | rain | entry peak | mean 100->0 | spread |
|---|---:|---:|---:|---:|
| dry | 0 | 183.0 km/h | 2.402 s | 0.009 |
| wcond 0.5 | 0 | 183.0 km/h | 2.395 s | 0.015 |
| wcond 0.85 | 0.5 | 177.0 km/h | 2.490 s | 0.041 |
| wcond 1.0 | 1.0 | 141.0 km/h | 3.070 s | 0.029 |

Stopping time increases monotonically with rain strength (2.40 -> 2.49 -> 3.07 s). The full-wet step is much larger than the half step.

## Entry-speed confound (correction to the earlier cross-car ratios)

The 100->0 time depends strongly on the entry conditions: dry at the default hold (entry ~112 km/h) was 2.757 s vs 2.402 s at --hold 12 (entry ~183 km/h) - a 15% difference with the same car and no rain. The earlier cross-car wet/dry ratios (1.09-1.16) compared dry runs at the default hold with wet runs at --hold 12, so those *ratios* are confounded by entry speed and should not be read as pure wet factors. The relative wet ordering across cars and the qualitative conclusion (wet braking clearly longer, coast nearly unchanged) remain internally consistent (each condition used the same recipe for every car); exact matching of entry speed is impossible in full wet (wet acceleration cannot reach the dry entry speed).

Port-only; original-side comparison blocked.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run680-682/, run685-687/, run690-692/`.
