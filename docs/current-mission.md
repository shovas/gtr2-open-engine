# Current mission status — 2026-12-29

The authoritative objective, six unchanged acceptance gates, gameplay milestones,
capability inventory and ordered work queue are in [`MISSION.md`](MISSION.md).

## Latest verified work

One current-executable RF1 Variable-on override check reached the first session-1
effective weather mode 6 with seed 7 and no generated weather file. It stopped at
the early selector marker; Race completion and rain-physics parity were not tested.
The pinned inputs and verified raw manifests are in
[`evidence/ao4/rf1_c_current_selector_20261229.md`](../evidence/ao4/rf1_c_current_selector_20261229.md).

The AM2 SafetyCar shift check closed two retained subsets. The first five-run set
used different original/port weather and hours. The corrected six-run set matched
recorded car, track and 110 profile keys, but neutral-duration and 80–100 km/h
sample bounds overlap; original and port realized temperatures differ, and effective
setup/fuel/tyres/upgrades were not retained. The observed higher port shift-onset
RPM/speed has no isolated cause. No drivetrain code change is supported. See
[`evidence/am_diff/am2_shift_matched_20261229.md`](../evidence/am_diff/am2_shift_matched_20261229.md)
and its verified external raw manifest.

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
is transferred to the active selector remains unproved. Before the AO4 code change, the port
read QUICK Weather for a non-championship weekend and labelled index 0 Sunny.
**AM3-WEATHER-MODE-CONTRAST** is complete. With only saved FRACE Weather 0→1,
the original retained the edit through summary, copied mode 1 into CURNT by
Qualifying 2, showed Dry 20/20 °C with 42 live rows, and made no observed
weather-file access; the prior mode-0 session generated/read a file and showed
30.0/38.3 °C. Exact writable inputs were restored. The instruction copying
FRACE to the live selector was not found, and broader weather/fuel parity is
unproved. **AO4-GTR2-WEATHER-MODE-BINDING** now has a scoped code change and
a passing 175/175 incremental Windows-target build. Two plain GTR2 port runs
reached Race but their weather-mode log could not distinguish parsed-block
load from fallback. A distinct paired `journey carlog` check reached Practice 1:
FRACE0/QUICK1 generated a weather file whose 19.79/18.42 °C Practice1 block
agreed with live monitor 20/18 °C; FRACE1/QUICK0 generated no file and logged
fixed dry mode 0 at 25/24 °C. These are port session observations, not a
completed Race journey or a matched original temperature comparison. The stock Grand Prix Rainfall control is `APP_SLIDER_WETNESS`, not the weather
spinner; the port currently saves its generic slider value to an unrelated
port-only key. Original FRACE0/1 screenshots show CHANGEABLE/NONE at opposite
slider endpoints. A controlled original drag visibly changed NONE to CHANGEABLE,
but the PLR stayed byte-identical immediately and after an OCR-confirmed BACK
page exit. Full-screen OCR missed both visible labels, so the first pre-input
stop and the retry script’s negative label result are guard errors. The next
bounded task is a read-only, at-most-three-pivot owned-PE setter/commit trace
toward the slider’s persistence boundary. After that, design only an evidenced
stock slider binding; focused RF1/test-override regressions remain. Bounds and
stop conditions are in [`MISSION.md`](MISSION.md); evidence is
[`evidence/ao4/gtr2_weather_mode_binding_20261229.md`](../evidence/ao4/gtr2_weather_mode_binding_20261229.md)
and [`evidence/ao4/original_rainfall_slider_20261229.md`](../evidence/ao4/original_rainfall_slider_20261229.md).
The bounded owned-PE trace then proved the active weather mode populates the
original slider: mode 1 writes thumb value 0 (NONE), mode 0 writes 11
(CHANGEABLE). It did not identify a drag-to-setting write. The final
post-cleanup Windows-target build passed and linked executable SHA-256
`6b0d060cab9d654548e8dd34066702681eba289e1eb241be0b18a145b5d5d9ab`;
the paired port runs used the earlier executable. A second bounded PE trace
showed the wetness slider drag handler writes only its widget value; its
mouse-event caller and a later Continue commit remain unresolved. A candidate
caller was rejected on calling-convention mismatch. Next is one scoped
WineDbg/GDB breakpoint and active-field write-watch run through one proven
drag and Continue, with exact writable-copy restoration. See
[`evidence/ao4/original_wetness_setter_trace_20261229.md`](../evidence/ao4/original_wetness_setter_trace_20261229.md)
and [`evidence/ao4/original_wetness_input_commit_20261229.md`](../evidence/ao4/original_wetness_input_commit_20261229.md).

The first WineDbg watch launch accepted the relocated breakpoint and visibly
reached the original summary, but full-screen OCR missed `DISTANCE` three
times. It stopped before drag, watchpoints or Continue; no save-path verdict
follows. Exact writable inputs were restored and the raw manifest verified.
A 225×45 cropped OCR guard now reads `DISTANCE` on the retained summary and
reads nothing on the retained menu, independently verified offline. One
separately bounded debugger retry is eligible after the RF1 runtime lock
clears; this does not yet show a drag or save. See
[`evidence/ao4/original_wetness_watch_20261229.md`](../evidence/ao4/original_wetness_watch_20261229.md)
and [`evidence/ao4/original_wetness_watch_guard_20261229.md`](../evidence/ao4/original_wetness_watch_guard_20261229.md).

The cropped-guard debugger retry reached the wetness handler during the
first held drag and identified its caller through PE `0x004d4975` and the
virtual `+0xa0` dispatch. Both active-field hardware watches installed, but
a case-sensitive runner check rejected GDB’s lowercase `watchpoint` wording
and stopped before resuming, Continue or PLR save. The retained transcript passed an independently checked case-insensitive
watchpoint confirmation. The post-install GDB command lists still need
offline runner review and live prompt verification before one final bounded
retry; there is still no watched-write verdict. See
[`evidence/ao4/original_wetness_watch_retry_20261229.md`](../evidence/ao4/original_wetness_watch_retry_20261229.md).

The final original watch run resolved the stock Rainfall slider mapping:
0 selects FRACE1/NONE, 1..10 selects FRACE2 and Rain Amount=value/10, and
11 selects FRACE0/CHANGEABLE while retaining Rain Amount. The active fields
changed during one drag, but the PLR saved only after Continue. Exact input
bytes were restored and the raw manifest verified. A scoped Grand Prix-only
port slider adapter is now the next implementation slice; saved thumb, player
move, save and session effect must be checked separately. See
[`evidence/ao4/original_wetness_watch_final_20261229.md`](../evidence/ao4/original_wetness_watch_final_20261229.md).

The parallel RF1 selector matrix stopped after two isolated 60-second cases.
A selected QUICK2 (mode 2) on the post-cleanup executable. B with
`weather=4` logged mode 5 and generated a Race block, but a one-line parser
missed the file’s two-line `Race`/`{` format; independent file inspection
confirmed the block. No live monitor value was captured at roughly 0.2 fps,
so B readback and the unrun C/D overrides remain open. Correct the parser
offline and inspect a live readback route before budgeting only missing cases.
A later C run logged Variable=1 and mode 6 in sessions 1/5 without a generated
file, but timed out during grid loading before Race; D was not launched.
No four-case pass is claimed. Identify a faster/earlier selector marker before
new C/D runtime work. See [`evidence/ao4/rf1_weather_regression_20261229.md`](../evidence/ao4/rf1_weather_regression_20261229.md).

Driving School/AO5 original comparisons share that activation prerequisite, and
championship progression lacks a GTR2-compatible `.rfm`. The CCGEP route review is recorded at
[`evidence/am3/ccgep_saved_race_route_reassessment_20261229.md`](../evidence/am3/ccgep_saved_race_route_reassessment_20261229.md).
The remaining mission tasks retain their existing evidence prerequisites in
[`MISSION.md`](MISSION.md). A controlled fuel pair needs a separate plan for
repeatable effective weather and a verified drivable scene.

No push or tag was performed.

The scoped Grand Prix Rainfall adapter now passes held-menu 50% and CHANGEABLE
preview/save checks: exact FRACE/Rain Amount writes occur on manual Continue,
and Race sessions reach modes 2 and 5. The first timed-nav target-0 run was
ambiguous, and a first endpoint probe stopped on a controller pointer trap;
the corrected endpoint run passed. Generic-tab/Back cancellation and RF1
Variable/test-override cases remain unmet. See
[`evidence/ao4/gtr2_stock_rainfall_binding_20261229.md`](../evidence/ao4/gtr2_stock_rainfall_binding_20261229.md).

A guarded generic OPTIONS departure preserved the unsaved PLR through Main Menu,
but two runs stopped on OCR before Race Weekend reentry; live cancellation
remains unverified. RF1 standalone `weather=6` with Variable off reached the
effective session-1 mode-6 marker without a weather file on the current
executable; post-marker private cleanup failed and was repaired without a
relaunch. This is selector evidence, not full Race or wet-physics parity.
See the AO4 stock Rainfall and RF1 regression evidence reports.

The next read-only AO4 trace found an original selector-2 Rain Amount path
that computes an approximately `0.7 + 0.3*amount` condition input and feeds
a node/converter. The node's Race Weekend use and physical wetness output are
not yet identified; no port physics was changed. A bounded consumer trace is
the next queue item. A new heavy original run is deferred pending review of
the 32.7 GiB scratch state and 7.9 GiB shared-mount free space. See
[`evidence/ao4/rain_amount_runtime_trace_20261229.md`](../evidence/ao4/rain_amount_runtime_trace_20261229.md).

The bounded consumer continuation found an amount-dependent, time-stepped
condition object and curve. It did not reach a physical rain, surface or tyre
consumer. The next discriminator is a controlled original FRACE2 pair with
0.2/0.8 Rain Amount and a verified downstream readback, after reviewing the
existing route and scratch capacity. See
[`evidence/ao4/rain_amount_consumer_trace_20261229.md`](../evidence/ao4/rain_amount_consumer_trace_20261229.md).

The offline numeric-readback audit found no validated original rain/wetness
scalar in the shipped shared map or retained Wet/Dry runs; all `surf_*` fields
were zero throughout those CSVs. The curve breakpoint can test internal
propagation only. A downstream producer or controlled physical response is
the reconsideration condition before a physics-parity claim. See
[`evidence/ao4/rain_numeric_readback_audit_20261229.md`](../evidence/ao4/rain_numeric_readback_audit_20261229.md).

AO5 pit HUD coverage advanced without a production code change. Exact T19
input could not be recovered; a fresh `shotat` route was stopped before launch
because non-Race clocks can reach 60 s. A log-triggered journey then timed out
in Qualifying at 240 s. A direct test-only Race reached player service and
leaving; its state-matched screenshots show the PITMENU sheet in both states.
The stationary test did not reach the lane exit or a none state by the cap.
Source review points to the test-held brake and XPITOUT-cleared pit state, but
does not prove the runtime cause. The next bounded HUD task is a source-backed
post-service exit route, with no further variant under this turn's run budget.
See [`evidence/ao5/pit_hud_direct_race_20261229.md`](../evidence/ao5/pit_hud_direct_race_20261229.md).

The bounded source review found that the normal leaving→none transition occurs
at XPITOUT, while the direct test holds the brake during leaving. This does
not prove the brake was the only cause of the missed exit. A new opt-in
test-only post-service motion route is queued for the next focused build/run
budget; it must reach XPITOUT and show the overlay gone without forcing the
pit state. See [`evidence/ao5/pit_hud_exit_route.md`](../evidence/ao5/pit_hud_exit_route.md).

The opt-in `pitexit` AI handover was built and exercised once on the direct
Imola/Porsche Race. It retained fuel/tyre service and logged actual XPITOUT
with prior `in_pits=1` and LEAVING, then `none`; the waypoint branch-loss
fallback was not logged. The service/leaving images still show PITMENU. The
none `import` capture timed out after 3 s and left a truncated PNG without an
event record, so visual dismissal remains unverified. The next bounded phase
keeps the same executable/input/profile, checks a faster FFmpeg one-frame
capture offline, then permits one distinct guarded run solely to obtain the
state-matched none image. See [`evidence/ao5/pit_hud_exit_control.md`](../evidence/ao5/pit_hud_exit_control.md).

The FFmpeg capture phase is complete. The single follow-up run again logged
actual XPITOUT before `none`; its watcher recorded intact service, leaving and
none images tied to their source lines. Independent image review shows the full
PITMENU sheet in leaving and absent at none, while the ordinary HUD remains.
This closes the port-only exit coverage; original GTR2 visual parity and a
player-driven exit are still unknown. The first truncated image remains in
the prior raw bundle as the negative capture result.
