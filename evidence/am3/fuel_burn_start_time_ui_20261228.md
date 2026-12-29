# AM3 stock start-time and effective-temperature trial (2026-12-28)

## Result and limits

The stock Race Weekend UI value is controllable and persists: the summary moved
from 13:00 to 03:00 for run 452, then to 15:00 for runs 453 and 454. Run 452
`result.txt` reads `Race Start Hour="3"`; run 454 `result.txt` reads
`Race Start Hour="15"`. All three runs identify the same Imola/SafetyCar Race,
start at 50.000 L and show Dry/sun on the monitor.

The selected time is **not yet a repeatable temperature control** in this
experiment. Run 452 at 03:00 read 16.0 °C ambient and 25.0–25.1 °C track. At the
same selected 15:00, runs 453 and 454 read 10.4/17.1 °C and 19.4/28.4 °C
ambient/track: a 9.0 °C ambient difference between nominally identical UI time
selections. The valid run 452/run 454 fuel intervals are separated by only
3.4 °C ambient, below the pre-registered 5 °C gate. Run 453 had no
phase-5/full-throttle rows. **No accepted temperature-controlled fuel pair,
means, sensitivity estimate, or parity claim follows.**

## Run observations

| Run | UI / session readback | Ambient / track | Fuel / valid interval | Decision |
|---|---|---:|---|---|
| 452 | 03:00 screenshot; result `Race Start Hour="3"` | 16.0 / 25.0–25.1 °C | 50.000 L start; 78.700–92.446 s (13.746 s, 275 rows), 49.921→49.472 L (0.449 L loss), max sampled rise 0.000 L | Valid low-time member, but no matching high-time temperature |
| 453 | 15:00 screenshot; saved writable-copy profile says 15 | 10.4 / 17.1 °C | 50.000 L start; no phase-5/full-throttle rows; telemetry ends 74.550 s | Incomplete run; no `result.txt` |
| 454 | persisted 15:00; result `Race Start Hour="15"` | 19.4 / 28.4 °C | 50.000 L start; 78.913–92.743 s (13.830 s, 272 rows), 49.920→49.466 L (0.454 L loss), max sampled rise 0.000 L | Valid interval, but only 3.4 °C ambient from run 452 |

Run 453's retained capture ends after `run453_view1.png`; its command/exit status
was not preserved. A source follow-up now logs original key-down/key-up return
codes and aborts a speed-view scan explicitly on input failure. This change has
syntax/docs checks only; it has not been validated against GTR2. Run 454
completed after that change. It does not show that the earlier exit was caused
by key injection, nor does it prove the instrumentation's failure branch.

Observed changes 13:00→03:00 over ten left clicks and 03:00→15:00 over twelve
right clicks imply one hour per click. The prior “half-hour clicks” error text
was corrected. That UI serialization fact is independent of the inconsistent
ambient outputs.

## Reassessment and next plan

Do not spend another burn run merely repeating 15:00 or extend to three-per-time
replicates yet. The new high-value question is the original session-weather
input path: determine whether the observed same-time ambient variance comes
from a generated weather file, mode-specific defaults, track/date climate data,
or another session-start source. The implementation agent should first do a
bounded read-only original-binary/data audit: reconcile `FRACE Weather=0`,
`Race Start Hour`, the writable test copy's weather file and Imola date/climate
inputs with existing original weather traces; follow only the weather/ambient
load path needed to identify source and repeatability. Record exact PE identity,
addresses/call/data boundaries, and distinguish direct evidence from inference.
Do not edit a PLR/weather file, launch the game, or copy decompiled code. Budget:
60 minutes, one focused source path, at most two call-chain pivots. If the input
source is still unresolved, state the smallest non-invasive runtime observation
that would discriminate the candidates before proposing another burn comparison.

External community references provide hypotheses, not authority. The
[Simwiki GTR2 Weather page](https://www.simwiki.net/wiki/GTR2_Weather) says the
game automatically generates `UserData\Log\weather.txt` each race session and
that only in-game Changeable weather uses that file. This must be reconciled
with the project-local forcing observations: run 217's temperature shift is
observed, but its seed/read attribution was not preserved; run 435 rewrote its
file and showed a dry result, without distinguishing no read from read then
replace/override. The
[Simwiki GTR2 page](https://www.simwiki.net/wiki/GTR2) includes further
user-reported rainfall/temperature behavior; treat those reports as low-confidence
leads only. No external source resolves the original executable's actual mode-0
input path.

## Raw evidence and integrity

Run 452/453/454 telemetry, result text, monitor and UI screenshots, and associated
capture files are preserved at
`../open-gtr2-evidence/am3_fuel_start_time_20261228/`. Every listed file passed
`sha256sum -c SHA256SUMS`; manifest SHA-256:

`cf9aa69c68ce7d741476a03e148c070dea7ced25314882abb953beaa83fba1b7`

All runs used the original game's writable test copy. These results do not
establish original/port parity or a fuel-temperature effect.
