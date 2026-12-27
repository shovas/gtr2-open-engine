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

## 2026-12-27 telemetry-match investigation

- Audited the raw positive-control run 265 (`/tmp/open-gtr2/evidence/am_diff/original/run265/telem.csv`).
  At the interpolated 100 km/h crossing (`t100=81.933 s`), all four `surf_*` values are `0.0`; across
  the full 100→0 window, all **64** sampled rows likewise report all four wheel surface types as dry.
  The setup still had `FRACE Weather=2`, rain amount `0.7`, ambient 20.0°C, track 20.6°C, and a
  3.208 s stop. Therefore these surface-type fields do not expose the applied wetness in this
  positive control; zero is not evidence that rain failed to apply.
- The raw tread-zone temperature values at the 100 km/h sample are 294.2 on the original and 21.3
  on the port dry control (`run760`). Their unit/offset relationship is not established, so they
  cannot yet be used to match wetness across engines. The original and port track/ambient values
  also came from different weather/time snapshots. Do not infer equivalent wetness from the input
  rain sliders or from these current telemetry fields.
- First attempt to repeat original wet runs (`am_diff.sh --engine original --mode brake --n 3
  --start 900 --wet`, rain 0.7) reached the summary, but the old session-radio detector recognized
  neither the observed checked center colors (`srgb(0,77,0)` / `srgb(0,105,0)`) nor the enabled
  rows; no braking telemetry was produced. A detector adjustment was verified on run 910 to reach
  the session setup, but it sampled mouse-hover colors and repeatedly toggled the final row. Run
  920 moved farther through the setup, then remained for about five minutes in the 30-click
  opponents loop. The active child was repeatedly running `xdotool mousemove --sync 810 700` at
  the same point; this is consistent with `--sync` waiting for a movement notification that
  cannot occur at an unchanged coordinate. The exact game/harness pair was stopped before any
  measurement capture; no result is claimed.
- The harness now moves the pointer away before reading session radio pixels and moves to the
  opponents slider once before repeated clicks. `bash -n scripts/am_diff.sh` and a color-pattern
  check passed. A complete original replicate has not yet validated these adjustments. Resume
  with a single bounded wet run first; only collect a three-run batch after the visible session
  marker, car identity, and telemetry capture all pass.
- Follow-up run 930 passed those first harness steps and reached the monitor, but the summary
  screenshot still showed all five session indicators green and the monitor visibly said
  `PRACTICE 1` (right-side button: `CONTINUE TO PRACTICE 2`). The small session-name crop OCR was
  unreadable (`seen -i`), so the older script warned and continued. No drive or telemetry capture
  was allowed to count. Added a full-monitor OCR guard for `continue to practice`; this guard is
  verified offline against run 930's screenshot, but it has not yet been exercised in a new run.
  The remaining actionable issue is to determine why the summary clicks do not turn off those
  session indicators and how to select a valid race grid. Raw screenshots:
  `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run930_summary.png` and
  `run930_monitor.png`.

**Current decision:** the existing positive control proves a port-side/ original-side wet slowdown,
but no reliable cross-engine wetness match is available from the shared-map fields audited so far.
Treat the mapping as unresolved. First repair and validate the original harness path, then seek a
wheel/track observable that actually changes with applied wetness before interpreting a cross-engine
wet-brake delta.


### 2026-12-27 checkbox mapping follow-up (run 403)

Read-only inspection of `../isimotor/GTR2Steam/UIData/gtr2ui.mnu`, page
`SUMMARY_GRANDPRIX` (around lines 14565–14700), found one
`APP_CHECKBOX_RUNPRACTICE1`, two qualifying checkbox gizmos, and one warmup
checkbox. The second Practice date is an `APP_TEXT PRACTICE2` row, not a second
checkbox. The harness was changed to click four logical checkbox rows rather
than five visible date rows.

One bounded wet run (403, Imola / Porsche, rain amount 0.7) still reached a
monitor visibly marked `PRACTICE 1` with `CONTINUE TO PRACTICE 2`. The small
session-name OCR was unreadable and the full-monitor OCR guard also missed the
label. The output recognized only the `y=663` radio center with its old dark-
green pixel predicate; the final summary's five sampled centers were lime/yellow
rather than the previously measured `(0,77,0)` / `(0,105,0)` values. This shows
the current pixel state classifier is not robust to the observed UI colors, and
the checkbox-list correction alone did not select a race. The process was
stopped before any brake result was accepted; run 403 is not a B2 measurement.
Summary and monitor captures are preserved at
`../open-gtr2-evidence/b2_session_checkbox_20261227/run403/`.

Follow-up controlled toggles and monitor transitions are recorded below. The
remaining need is a deterministic state-to-row mapping and a verified Race
monitor; do not infer a generic on/off meaning from the current indicator colors.


### 2026-12-27 monitor guard refinement

Offline OCR comparison against two preserved monitor frames established a
positive session-heading discriminator. Cropping and enlarging the upper-right
session name yielded `RACE` on valid positive-control run 265 and `mate` on
Practice run 403. Enlarging the full right monitor panel detected
`CONTINUE TO PRACTICE 2` on run 403. `scripts/am_diff.sh` now uses both checks:
Practice text rejects physics collection, while brake mode requires a positive
Race heading before it starts the telemetry reader. The opt-in visual-only mode
remains exempt because it collects no physics data. Offline assertions passed
for both frames; this is not yet a new live brake run.


Run 404 then exercised the revised gate live under Wine. The cropped heading
OCR returned `mate` (not a positive `RACE` marker), and the enlarged right-panel
OCR detected the Practice continuation text. The harness exited before launching
`telemread`; no `run404/telem.csv` exists and no brake data was collected. The
monitor and heading crops are preserved at
`../open-gtr2-evidence/b2_session_checkbox_20261227/run404/`. This validates the
fail-closed gate live; it does not solve session selection or produce a B2 result.


### 2026-12-27 controlled UI toggle probes (runs 405–413)

The summary window geometry readback is a viewable `1280×1024` GTR2 window at
`(0,0)`. This rejects the earlier idea that the click coordinates need a fixed
vertical offset. A controlled click at the visible Practice1 center (y=443)
changed that center pixel from `srgb(238,254,15)` to `srgb(0,77,0)` in run 408.
A guessed y=223 click in run 407 changed no sampled indicator. Pixel color is
still not assigned an on/off meaning from this alone.

With the probe continuing to the monitor but never starting telemetry:

- Run 410 clicked y=443 then Continue and reached `PRACTICE 2` /
  `CONTINUE TO QUALIFY 1`.
- Run 411 clicked y=492 then Continue and reached `QUALIFYING 1` /
  `CONTINUE TO QUALIFY 2`.
- Run 412 clicked y=612, 663, and 783 then Continue and reached
  `QUALIFYING 2` / `CONTINUE TO RACE`.
- Run 413 repeated those three row clicks and clicked the visible next-session
  control; its captured screen still showed `QUALIFYING 2`, with
  `CONTINUE TO WARMUP`. This schedule variation is not explained yet.

These observations establish that the second Practice text row is actionable
in the live UI despite having no separate checkbox gizmo in the inspected menu
definition. They also show the earlier “checkbox list” simplification was not a
sufficient model of the session schedule. The production auto-toggle loop keeps
the five visible row targets, but its color predicate remains under investigation.
All probes stopped before telemetry. Preserved before/after and monitor frames:
`../open-gtr2-evidence/b2_session_checkbox_20261227/probes/`.

Next: make a controlled per-row state transition deterministic, then verify a
Race monitor before enabling the brake reader. Do not treat these probe runs as
wet-brake measurements.


Run 414 toggled y=783 and continued to the monitor, which showed
`QUALIFYING 1` with `CONTINUE TO RACE`. This is a Race-next schedule marker,
not a Race monitor and not a brake result. Its state differs from runs 412/413
under similar row clicks, reinforcing that session state persists or is affected
by prior probe state in a way the current model does not capture. No telemetry
was started. Monitor capture:
`../open-gtr2-evidence/b2_session_checkbox_20261227/run414/monitor.png`.


Run 415 restarted the game and continued from the summary without toggling any
rows. It showed `QUALIFYING 1` with `CONTINUE TO QUALIFY 2`, rather than run
414's `QUALIFYING 1` / `CONTINUE TO RACE`. Thus the prior monitor's next-session
label cannot be reused as proof of persisted selection across a fresh launch.
The schedule must be read back within each run, and the row-state setup remains
unresolved. No telemetry was started. Capture:
`../open-gtr2-evidence/b2_session_checkbox_20261227/run415/monitor.png`.


Run 416 clicked all five visible rows once from a fresh summary and continued.
It still reached `PRACTICE 1` / `CONTINUE TO PRACTICE 2`; the all-rows-once
strategy is not a reliable setup. The fail-closed guard stopped before telemetry.
No brake result was collected. Capture:
`../open-gtr2-evidence/b2_session_checkbox_20261227/run416/monitor.png`.
