# AM3 fuel-burn pilot (2026-12-28)

## Result

The pilot acceptance criteria for repeated, same-track fuel measurements were met:
three original-GTR2 runs and three Open-GTR2 port runs have valid vehicle/track
identity, 50.000 L initial telemetry, a phase-5 full-throttle window of 13.7–13.8 s,
at least 0.02 L net loss, and no upward fuel step in the measured window. The two
engines' measured temperatures were **not matched**, and the port replicate spread
is larger. **Parity not established.** Capability 6 (fuel, damage and mechanical
failures) remains `INH`.

## Method and conditions

The v2 shared-memory `fuel` field is in litres. The reader's CSV output was changed
from one decimal to three decimals; the column name, position and the other output
fields are unchanged. The existing matched AM1 traces were excluded because their
fuel columns rounded to 0.1 L. `scripts/am_diff.sh` gained opt-in port shared-map
capture (`--telemetry`) and multiple explicit shift timestamps (`--shift-at`), plus
an accelerator release option. These changes let the port map be measured alongside
the existing carlog without changing that metric.

All accepted runs used `SafetyCar.car` at Imola, one player car, the same phase-5
acceleration protocol and a nominal 14 s full-throttle window. Original runs used
the existing `--press-offset 1.5 --hz 20` schedule. Port runs used `--press 11
--release 25 --hz 20`; `Shift_Up` command times `10.0 14.5 15.75 17.25 24.5`
were selected from the observed original gear transitions and the measured
approximately 0.65 s port command-to-gear delay. Shared-map rows were captured at
the runner's available rate (about 20 Hz original and 15 Hz port); comparisons use
the actual recorded timestamps, not an assumed common sample cadence.

Session-start fuel readback was 50.000 L in all six traces. At the start of the
measured full-throttle windows, the observed levels were 49.919 L original and
49.985–49.986 L port (maximum cross-engine difference 0.067 L). Original result
metadata records no explicit `[Race Conditions]` fuel override and labels the
session fuel `default`; the effective 50.000 L value is therefore supported by the
live telemetry, not inferred from the profile. The selected current writable
profile's fuel-consumption multiplier was read as 1.0; the result metadata does not
print that value, so it is context rather than independent runtime confirmation.

For each CSV, the measured interval is the first through last row where `phase == 5`
and `thr >= 0.999`. Fuel loss is first-row fuel minus last-row fuel. The maximum
consecutive upward change was calculated on the same rows. RPM mean is the
arithmetic mean of recorded integer RPM rows. Temperatures are kept as observed;
they were not artificially normalized.

## Accepted runs

All six traces identify `Imola, 2004 FIA GT Championship Round 8`. The original
`result.txt` identity is `control=0 isPlayer=1 vehicle='2003 SafetyCar'`; port
results identify the selected `SafetyCar.car` and its player slot. Both engines
start from the same live 50.000 L session fuel reading.

| Engine / run | Full-throttle window (s) | Rows | Fuel at window start → end (L) | Loss (L) | Max rise (L) | RPM min / mean / max | Gears observed* | Ambient (°C) | Mean track (°C) |
|---|---:|---:|---:|---:|---:|---:|---|---:|---:|
| Original 443 | 79.041–92.792 (13.751 s) | 271 | 49.919 → 49.448 | 0.471 | 0.000 | 1678 / 5328 / 6429 | 0–5 | 20.0 | 27.107 |
| Original 444 | 79.355–93.131 (13.776 s) | 272 | 49.919 → 49.468 | 0.451 | 0.000 | 1706 / 5223 / 6430 | 0–4 | 20.0 | 27.112 |
| Original 445 | 79.009–92.805 (13.796 s) | 272 | 49.919 → 49.469 | 0.450 | 0.000 | 1687 / 5231 / 6429 | 0–4 | 20.0 | 27.112 |
| Port 447 | 11.733–25.533 (13.800 s) | 277 | 49.986 → 49.580 | 0.406 | 0.000 | 1868 / 5242 / 6430 | 0–5 | 22.4 | 22.782 |
| Port 448 | 11.717–25.467 (13.750 s) | 276 | 49.986 → 49.514 | 0.472 | 0.000 | 1804 / 5605 / 6430 | 0–5 | 22.4 | 22.782 |
| Port 449 | 11.750–25.450 (13.700 s) | 275 | 49.985 → 49.519 | 0.466 | 0.000 | 1806 / 5546 / 6428 | 0–5 | 22.4 | 22.782 |

*Gear 0 appears in the recorded launch/engagement part of the accepted interval;
the port schedule reaches fifth gear and the original reaches fourth or fifth as
shown. The table reports observed gear values rather than silently discarding that
transient.

| Engine | Mean loss (L) | Range (L) | Sample SD (L) |
|---|---:|---:|---:|
| Original, n=3 | 0.4573 | 0.450–0.471 | 0.01185 |
| Port, n=3 | 0.4480 | 0.406–0.472 | 0.03650 |

## Interpretation and limits

Both sides show fuel falling monotonically at the displayed 0.001 L resolution in
these windows. The mean losses are close in this small pilot, but that observation
is not a parity result: ambient temperature was 20.0 °C original versus 22.4 °C
port, and mean track temperature was about 27.11 °C versus 22.78 °C. Port sample
447 is also visibly lower than its other two replicates, and the reason is unknown.
Three runs per side do not identify whether temperature, transient launch/shift
exposure, telemetry cadence, profile state or another input explains the spread.
The session fuel multiplier was read as 1.0 in the current writable profile but
was not independently printed by the run result. No `FuelConsumption` tuning or
damage/failure behavior was changed. No claim is made about damage, mechanical
failures, fuel-mass feedback, lap consumption, or full-game behavior.

## Excluded attempts

The durable raw set retains the invalid setup attempts so they are not repeated:

- Port 443 and partial 444: no explicit shift setup; stayed in gear 0 and reached
  only about 8.6–8.7 km/h.
- Port 445: the first single-shift setup remained in first gear (about 94.8 km/h).
- Port 446: after correcting command-line newlines, the multi-shift run reached
  third gear but began throttle in phase 4 and shifted earlier than the original;
  it is not part of the phase-5 series.
- The earlier original 443 run is the accepted run 443; it is not the similarly
  numbered invalid port attempt.

## Reproduction and retained evidence

Representative commands (the second command was run with `--n 2 --start 444` for
original runs 444–445; likewise the port command with `--n 2 --start 448` produced
448–449):

```sh
scripts/am_diff.sh --engine original --n 1 --start 443 --veh SafetyCar.car \
  --veh-name '2003 SafetyCar' --press-offset 1.5 --hz 20
scripts/am_diff.sh --engine port --n 1 --start 447 --veh SafetyCar.car \
  --press 11 --release 25 --hz 20 --telemetry \
  --shift-at '10.0 14.5 15.75 17.25 24.5'
```

Raw per-run output (CSV, result/log/stdout and original-run video captures) is
outside the repository at `../open-gtr2-evidence/am3_fuel_burn_20261228/`, organized
under `original/` and `port/`. `SHA256SUMS` in that directory covers 45 files
(83,019,877 bytes); manifest SHA-256:
`11f56a60e3f90026aca6683ed5a6ccd63455e3abb3f4d3d572fea1e42dee6880`.
The report's calculations can be reproduced from the retained `telem.csv` files
with the interval rule above. Raw files are local evidence, not project content.
