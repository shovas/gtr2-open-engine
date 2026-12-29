# Current mission status — 2026-12-29

The authoritative objective, six unchanged acceptance gates, gameplay milestones,
capability inventory and ordered work queue are in [`MISSION.md`](MISSION.md).

## Latest verified work

The offline AM2 endpoint/tail audit re-ran the analyzer over all six accepted T24
neutral-coast captures. The registered sample means reproduce (3.311 s port, 3.303 s
original; +0.24%). Interpolating only the 145 km/h endpoint gives a +0.79% sensitivity;
interpolating both thresholds gives +1.30%. These are not replacements for the
pre-registered sample metric. The old port acceleration fields were captured before the
Dec. 22 mapping/window changes, so later axis evidence does not validate T24's historical
`ay` gate. No stronger drivetrain attribution follows. Details and raw hashes:
[`evidence/am_brake/am2_endpoint_tail_audit_20261229.md`](../evidence/am_brake/am2_endpoint_tail_audit_20261229.md)
and `../open-gtr2-evidence/am2_endpoint_tail_audit_20261229/SHA256SUMS`.

The stock Race Weekend start-time UI persisted 03:00 and 15:00 selections on the
writable original-GTR2 copy. All three runs 452/453/454 used the same Imola /
SafetyCar Race and 50.000 L start fuel, with Dry/sun monitor state. At 03:00,
run 452 read 16.0 °C ambient and produced a valid 13.746 s full-throttle window.
At 15:00, run 453 read 10.4 °C but ended incomplete; run 454 read 19.4 °C and
produced a valid 13.830 s window. The 9.0 °C same-time difference undermines
repeatability; the valid intervals differ by only 3.4 °C, below the registered
5 °C gate. No temperature-sensitive fuel comparison or parity claim is accepted.

The bounded static provenance audit found an internal selector-0 generation /
write path at game initialization and a separate selector-0 file load during
session restart. The first runtime trace reached only the main menu. A later
offline guard repair accepted all three retained menu screenshots, and one
new no-edit original launch reached the Race Weekend summary and Qualifying 2
monitor. Its 25 live telemetry rows read 30.0/38.3 °C ambient/track. The game
wrote 3,419 bytes to the writable install's weather.txt and read 3,419 bytes
from the same path 5.56 s later. The post-run Qualify2 block has 30.00/38.32 °C;
the retained pre-run block was 18.32/26.70 °C. This is strong file/session
correlation and rules out simple reuse of the prior block, but does not prove
the read alone caused the temperatures or map saved `FRACE Weather=0` to the
internal selector. The PLR changed only `Run Qualify2=0` to `1`; Config.ini was
unchanged. The final screenshot still showed the monitor, so drivable play and
fuel behavior were not verified. CCGEP's patched shortcut remains unsuitable
for stock-baseline evidence. Static method:
[`evidence/am3/fuel_weather_source_reproducibility_20261229.md`](../evidence/am3/fuel_weather_source_reproducibility_20261229.md);
runtime result and checksums: [`evidence/am3/fuel_weather_runtime_read_trace_20261229.md`](../evidence/am3/fuel_weather_runtime_read_trace_20261229.md)
and `../open-gtr2-evidence/am3_fuel_weather_read_trace_20261229/`; successful
follow-up: [`evidence/am3/fuel_weather_guard_repair_20261229.md`](../evidence/am3/fuel_weather_guard_repair_20261229.md).

AM3 pilot/formula/runtime traces remain complete, with capability 6 `INH`;
original/port parity and original operand semantics remain unproven. The failed
weather-file pair 450/451 and incomplete run 453 remain negative results.

Queue reconciliation: AR4's portable `smoke_windows.ps1` validation was already
recorded in the archived N4 evidence (PowerShell 7.4.6 parsing and bounded fake-
executable tests); the script is unchanged since that run. AR4 is complete without
a new pwsh run. Its raw N4 log is absent from the current tree, so the retained
mission archive is the evidence record. This does not satisfy or reopen native
Windows U2. M6/AO3 is also met per its 2026-12-24 closeout; the stale sentence
about a persistent-job facility has been removed from current guidance.

## Next ordered work

The AM2 offline endpoint/tail audit is complete. **AN2-VCR-ORIGINAL** reached
a concrete format boundary: original Imola was listed but rejected before
playback, and two owned headers differ from the inherited RF1 layout. The
header map, RF1 frame scan and two-pivot original loader trace are complete,
but the first GTR2 frame boundary is still unresolved. The bounded post-block scan is also negative, so replay format changes are parked until an independent GTR2 playback loader or format contract is available. Exact limits and acceptance are in
[`MISSION.md`](MISSION.md). The offline
**AN2-ORIGINAL-NAV-DIFF** review is complete: the successful runner used a
focused 400 ms hover, 80 ms hold and bounded OCR retry, while the failed
trace did not retain exact input timing or display. Three
**AM3-WEATHER-PROVEN-NAV** launches reached the verified menu but stopped before
input on controller guards (literal OCR, same-position synchronized move, then
OCR segmentation). The repaired guard then reached a session and the weather
write/read boundary, satisfying the deferred AM3-FUEL-WEATHER-READ-TRACE
observation while preserving its earlier menu-only negative result. Next,
**AM3-WEATHER-SELECTOR-LINK** has closed its three targeted PE pivots: original
UI index 0 is Changeable, the UI selects `0x950b98+36*gameMode`, and the
registered descriptor for mode index 3 is `FRACE Weather`; how its saved value
is transferred to the active selector remains unproved. The port currently
reads QUICK Weather for a non-championship weekend and labels index 0 Sunny.
**AM3-WEATHER-MODE-CONTRAST** is complete. With only saved FRACE Weather 0→1,
the original retained the edit through summary, copied mode 1 into CURNT by
Qualifying 2, showed Dry 20/20 °C with 42 live rows, and made no observed
weather-file access; the prior mode-0 session generated/read a file and showed
30.0/38.3 °C. Exact writable inputs were restored. The instruction copying
FRACE to the live selector was not found, and broader weather/fuel parity is
unproved. The next task, **AO4-GTR2-WEATHER-MODE-BINDING**, corrects the port's
GTR2 Race Weekend FRACE source and mode-0/1 UI/runtime meaning with focused
RF1 and test-override regression checks and one bounded port smoke. Its scope,
acceptance and stop conditions are in [`MISSION.md`](MISSION.md).
Driving School/AO5 original comparisons share that activation prerequisite, and
championship progression lacks a GTR2-compatible `.rfm`. The CCGEP route review is recorded at
[`evidence/am3/ccgep_saved_race_route_reassessment_20261229.md`](../evidence/am3/ccgep_saved_race_route_reassessment_20261229.md).
The remaining mission tasks retain their existing evidence prerequisites in
[`MISSION.md`](MISSION.md). A controlled fuel pair needs a separate plan for
repeatable effective weather and a verified drivable scene.

No push or tag was performed.
