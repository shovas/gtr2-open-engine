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
session restart. It did not map that selector to `FRACE Weather=0` or identify
the run-specific file read. The one-session runtime attempt reached the verified
main menu, but its single existing Race Weekend activation sequence did not
advance; the trace has no candidate weather path event before a session. There
is no live telemetry or result metadata from this attempt. The exact blocker is
a materially different, independently evidenced route into Race Weekend while
the path trace is attached. CCGEP's `-cclsr` shortcut was considered, but its
manual lists an always-enabled changeable-weather patch; it cannot be used as
stock weather evidence without an independently established equivalence. It
was not installed or run, and does not change the blocker. Do not repeat the
route or run another fuel/seed comparison. Static method:
[`evidence/am3/fuel_weather_source_reproducibility_20261229.md`](../evidence/am3/fuel_weather_source_reproducibility_20261229.md);
runtime result and checksums: [`evidence/am3/fuel_weather_runtime_read_trace_20261229.md`](../evidence/am3/fuel_weather_runtime_read_trace_20261229.md)
and `../open-gtr2-evidence/am3_fuel_weather_read_trace_20261229/`.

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
trace did not retain exact input timing or display. One **AM3-WEATHER-PROVEN-NAV**
attempt is now queued with that proven protocol and a no-edit weather trace.
Three AM3-WEATHER-PROVEN-NAV launches reached the verified menu but all stopped before input on controller guards (literal OCR, same-position synchronized move, then OCR segmentation). The card is closed without a weather or navigation verdict. **AM3-WEATHER-GUARD-REPAIR** first checks its revised guards offline against all retained screenshots, then permits one bounded no-edit session trace if host resources allow.
The earlier AM3-FUEL-WEATHER-READ-TRACE remains a menu-only negative result;
the new attempt will determine whether the proven navigator reaches a session.
Driving School/AO5 original comparisons share that activation prerequisite, and
championship progression lacks a GTR2-compatible `.rfm`. The CCGEP route review is recorded at
[`evidence/am3/ccgep_saved_race_route_reassessment_20261229.md`](../evidence/am3/ccgep_saved_race_route_reassessment_20261229.md).
The remaining mission tasks retain their existing evidence prerequisites in
[`MISSION.md`](MISSION.md). No controlled fuel pair is allowed before a valid
session trace result.

No push or tag was performed.
