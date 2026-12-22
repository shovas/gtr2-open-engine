# Brake-temperature check: the entry "confound" is cold-brake fade (confirmed, 2026-12-21)

The analysis's decisive check (`brake_entry_confound_review_20261221.md` §3), run after adding
`bt_fl..bt_rr` (`rfWheel.brakeTemp`, C) to `tools/telemread.c` (`c31a8ee`).

GT3, 4Monza, dry, n=1 per arm (runs 760 hold-7, 761 hold-12):

| arm | brake press | speed at press | front disc at 100 km/h | rear disc at 100 km/h | 100->0 |
|---|---:|---:|---:|---:|---:|
| hold-7 (run760) | 16.13 s | 109.3 km/h | **36.5 C** | 33.5 C | 2.753 s |
| hold-12 (run761) | 21.12 s | 174.0 km/h | **125.9 C** | 101.4 C | 2.399 s |

- Predicted by the analysis: hold-12 ~100-150 C and hold-7 ~20-40 C -> **cold-brake fade confirmed**.
  The discs differ by ~90 K exactly at the start of the measured window; with the GTR2 HDV fade
  (BrakeOptimumTemp=450, BrakeFadeRange=450), f(36 C) ~ 0.505 vs f(126 C) ~ 0.59, a ~1.17 torque ratio
  matching the observed decel ratio ~1.15. The physics is the game's law, not a defect.
- Max disc temp in the runs: 90.2 C (hold-7) / 175.0 C (hold-12).

## Consequences

1. The dry entry-speed effect is brake thermal history: 100->0 times are only comparable when the disc
   state at the 100 km/h crossing matches. **The clean protocol is: brake at the measurement speed
   (press at ~100 km/h) so every arm starts cold.**
2. The wet/dry ratios 1.09-1.16 AND the matched-recipe table 1.18-1.28
   (`am2_port_brake_wet_factor_matched_20261220.md`) remain confounded by disc temperature: in wet
   the car arrives at 100 km/h from a lower speed, hence with colder discs. Do not carry any of these
   as an established wet factor until re-measured with the brake-at-100 protocol.
3. Unaffected: the coast wet-vs-dry result (~1-2 %, no brakes) and the wcond semantics
   (rain = (C-0.70)/0.30).
4. The same control applies to the future original-vs-port brake row.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run760/`, `run761/`.
