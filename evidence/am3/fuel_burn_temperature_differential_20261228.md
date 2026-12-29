# AM3 original fuel temperature differential gate (2026-12-28)

## Result

The pre-registered first-pair gate **failed**. Runs 450 and 451 used requested
weather-file ambient/track seed targets of 20 °C and 30 °C, but live shared-map
ambient readback was 22.4 °C and 24.4 °C: only 2.0 °C apart, below the required
5 °C. Track temperature moved in the opposite direction: 31.4–31.5 °C versus
29.4 °C. The captured Race monitors show `Dry` and a sun icon in both runs; their
forecast icons differ, which is not the current condition. Therefore this is a
weather-control failure, **not an accepted fuel-temperature comparison**. No
group mean, range, SD, temperature sensitivity, or parity conclusion is drawn.

Both sessions otherwise retain the planned identity and interval shape: the
Race monitor and result/telemetry identify Imola and the 2003 SafetyCar; live
fuel starts at 50.000 L; and each has a valid `phase == 5`, `thr >= 0.999`
interval. Run 450 spans 78.593–92.412 s (13.819 s, 272 rows, 49.921→49.467 L,
0.454 L loss); run 451 spans 79.199–93.070 s (13.871 s, 269 rows,
49.920→49.465 L, 0.455 L loss). These numbers are descriptive only because
the temperature control gate failed.

## Method and stop decision

The two original-only sessions used the existing `scripts/am_diff.sh` weather
file input on the writable Wine test copy, with dry `Conditions`,
`OnPathWetness`, and `OffPathWetness` set to zero. Imola, SafetyCar, Race session,
50.000 L start readback, and the phase-5 full-throttle window criteria were held
as planned. The only intended pair difference was the seed target (20.00 °C for
run 450, 30.00 °C for run 451). The gate required at least 5 °C effective
ambient separation and matching dry state before any additional repeats.

That gate did not pass, so the experiment stopped after the pair. No additional
weather-file seed, mode-4, or direct-PLR start-time variation was run. The
failure narrows the next discriminator: use the stock race start-time UI and
verify both the saved/started time and effective telemetry, rather than another
seed-file attempt. This is not yet evidence that the UI time control changes
temperature by a useful amount.

## Raw evidence and integrity

The raw capture set is outside the repository at
`../open-gtr2-evidence/am3_fuel_temperature_20261228/`. It contains run 450/451
telemetry, result text, monitor screenshots, related captures, and launcher
logs. From that directory, `sha256sum -c SHA256SUMS` passed for all 40 listed
files. Manifest SHA-256:

`3fb40b3598097cfdb2492a38f1ce36de2c41ae3f46a97761e92c80ff6b52f644`

Selected monitor captures visibly show a dry track and sun for both runs; run
451's forecast icon is cloudy/rainy while its current condition remains Dry.
Run 451's launcher summary said `VERDICT=OTHER` because its main-menu marker
was not recognized, but the retained race monitor and telemetry demonstrate
that the session advanced far enough for the measured interval. This remains a
launcher diagnostic discrepancy, not a clean `VERDICT=MENU` result.

## Bounded stock-UI finding for the next discriminator

Read-only inspection of the writable-copy `UIData/gtr2ui.mnu` found an
`APP_SPINBOXSTARTHOUR` in `SINGLERACE LAYER` / `SUMMARY_GRANDPRIX` (and in the
test-day and ghost layers). The current `APP_SPINBOX_RACECOND_WEATHER` hit in
that file is in `SUMMARY_MPCLIENT`; it is not evidence of a solo-race
temperature control. The selected file has no explicit ambient-temperature
input identified by the searched `APP_*TEMP*`, `AMBIENT`, and `TRACKTEMP`
tokens; the temperature readouts are on monitor pages. This is a bounded token
survey, not a complete UI binary/dataflow trace and not proof that no other
control exists.

The local specification says weather time of day is derived from session start
time and advances with the weather clock (`docs/specs/spec_meteo.md` §§2.1–2.3),
and the Imola GDB records `RaceStart = 11:30`. These facts justify a small
stock-UI start-time discriminator, but do not prove the original GTR2 UI
spinner's serialization or its effective-temperature response. Avoid direct
PLR edits unless new runtime readback resolves the existing serialization
mismatch.
