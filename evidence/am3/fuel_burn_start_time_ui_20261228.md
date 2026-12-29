# AM3 stock start-time UI temperature-control trial (2026-12-28)

## Disposition

The stock Race Weekend start-time control is an effective **temperature
discriminator** in this two-session trial: its value was visibly changed from
13:00 to 03:00 and then 15:00, with matching session/profile evidence, and the
resulting live ambient readings were 16.0 °C and 10.4 °C (5.6 °C apart). Both
Race monitors showed Dry and sun. This closes the UI-control discriminator only.
It does **not** complete a fuel-burn comparison: run 453 ended before any
phase-5/full-throttle rows, so no paired burn result or temperature-sensitivity
claim is accepted.

## Method and observations

Used the existing writable original-GTR2 Wine copy, `scripts/am_diff.sh`,
Imola/SafetyCar, Race, and a 50.000 L session-start fuel readback. No direct PLR
start-time write, weather-file temperature seed, mode-4 probe, fuel tuning, or
physics change was used. UI clicks were made on the Race Weekend
`SUMMARY_GRANDPRIX` start-time spinner. The screenshot sequence shows 13:00 →
03:00 for run 452 and 03:00 → 15:00 for run 453. Thus the observed spinner
increment is one hour per click; the current runner's “half-hour clicks” error
text/comment is stale and should be corrected before another UI-driven run.

| Run | UI selection | Readback | Ambient | Track temp | State | Fuel / interval |
|---|---:|---|---:|---:|---|---|
| 452 | 03:00 | `result.txt` has `Race Start Hour="3"`; screenshot says 3:00 | 16.0 °C | 25.0–25.1 °C | monitor Dry / sun | 50.000 L start; phase-5/full throttle 78.700–92.446 s (13.746 s, 275 rows), 49.921→49.472 L (0.449 L loss), max sampled rise 0.000 L |
| 453 | 15:00 | screenshot says 15:00; saved writable-copy profile reads `Race Start Hour="15"` | 10.4 °C | 17.1 °C | monitor Dry / sun | 50.000 L start; no phase-5/full-throttle rows; telemetry ends at 74.550 s |

The ambient separation is 5.6 °C; the track-temperature separation is 7.9–8.0
°C. Run 453 has 2,438 phase-5 samples, but none satisfy `thr >= 0.999`. Its
`result.txt` was not produced. The available capture sequence ends after the
first speed-view scan artifact (`run453_view1.png`); the game and telemetry
reader were no longer running when checked, and the retained CSV ends at
74.550 s. This establishes a harness/run termination boundary, not an engine
defect. The precise failing command/exit status was not retained. A follow-up source change now records `keydown` and `keyup` return codes for original key injection and aborts the speed-view scan with an explicit message on failure; this instrumentation has not yet been runtime-validated against GTR2.

## Next bounded step

First inspect and instrument the existing `scan_speedview()` / `orig_key()`
boundary offline, including explicit status/exit reporting and preservation of
the last reader/sample state. Correct the stale one-hour spinner wording at the
same point. Then, only after the failure path is observable and non-game checks
pass, make at most **one** original session at the already selected 15:00 value
to complete the high-time member against run 452. Acceptance requires session
readback of 15:00, same Imola/SafetyCar dry Race, 50.000 L start, at least 5 °C
ambient separation from run 452, and a 13.7–13.9 s phase-5/full-throttle
interval. If the runner still exits before that interval, preserve the status
and stop; do not begin three-per-time repeats. This is a direct unblock to the
AM3 engine-fidelity question, not a general test-infrastructure project.

## Raw evidence and integrity

Screenshots, telemetry, the completed run 452 result, and the partial run 453
capture are preserved at
`../open-gtr2-evidence/am3_fuel_start_time_20261228/`. All files listed in its
`SHA256SUMS` verified with `sha256sum -c SHA256SUMS`. Manifest SHA-256:

`072524482fe0a35709fa39aa534ee0c33f1ffeb8e1fcc6a0fa37568ec9716351`

This evidence was collected on the original game's writable test copy. It is
not a claim of original/port parity or of a fuel-temperature effect.
