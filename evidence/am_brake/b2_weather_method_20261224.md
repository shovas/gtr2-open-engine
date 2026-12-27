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


### 2026-12-27 state readback correction and weather-mode comparison

The earlier detector was inverted. In the controlled run 408 before/after pair,
clicking the Practice1 row changed its unhovered center from bright lime
`srgb(222,254,15)` to dark green `srgb(0,77,0)`: bright lime is checked, dark
green is unchecked. The old harness predicate selected dark green and toggled
unchecked rows back on. `scripts/am_diff.sh` now selects bright lime centers
(red ≥100, green ≥200, blue ≤80) and fails closed if any checked row remains
after three clearing rounds.

The writable profile preseed was also tested. Run 417 set all five PLR
`Run Practice*`, `Run Qualify*`, and `Run Warmup` values to zero before launch;
the summary showed only the Qualify2 row enabled and Continue reached
Qualifying 2. Run 418 clicked that single checked row at y=663; the post-click
center was dark green and the next monitor was positively marked RACE. This is
the controlled state-to-monitor proof. Runs 419–422 then exercised the corrected
automatic detector during brake runs; each cleared the enabled row set and
passed both session-name and enlarged-heading Race checks before telemetry.

| Run | Weather inputs | Ambient / track at 100 km/h | Peak km/h | 100→0 s |
|---:|---|---:|---:|---:|
| 265 | Weather=2, rain=0.7 | 20.0 / 20.6 °C | 104.7 | 3.208 |
| 419 | Weather=2, rain=0.7 | 20.0 / 20.6 °C | 103.5 | 3.197 |
| 421 | Weather=2, rain=0.7 | 20.0 / 20.6 °C | 104.0 | 3.217 |
| 420 | Weather=0, rain=0 | 20.4 / 27.3 °C | 104.9 | 2.686 |
| 422 | Weather=0, rain=0 | 10.9 / 20.0 °C | 103.7 | 2.721 |

Wet n=3 mean **3.207 s**, spread **0.020 s**. Fresh dry n=2 mean **2.704 s**,
spread **0.035 s**. The wet-minus-dry mean is **+0.504 s (+18.6%)**. This is a
same-side weather effect under the recorded inputs. The dry runs did not have
matched ambient and track temperatures, so the difference is not a
temperature-controlled estimate.

All four `surf_*` values remained zero at the 100 km/h crossing and through
the stop windows in the new runs. Original tread-zone readings at the crossing
were 294.0 for both wet repeats and 292.6–295.9 in the dry runs; their scale and
semantics are still uncalibrated against the port's temperatures. Thus this
closes the original-side wet and dry replication, but **does not establish a
cross-engine wetness match** and supports no original-versus-port physics
conclusion. The remaining B2 work is a validated wetness observable or an
equivalent independently established condition on both sides.

Run 419–422 monitor captures, telemetry CSVs, parser results and reader logs
are preserved under `../open-gtr2-evidence/b2_session_checkbox_20261227/run{419,420,421,422}/`.
Run 417–418 state-transition frames are in the corresponding run directories.

#### Reassessment: effective wetness controls and remaining B2 gap

The apparent 2×2 Weather=4 file-seed experiment is not a controlled wet/dry
pair. Runs 424 and 431 supplied Conditions 85 / OnPathWetness 50 /
OffPathWetness 50; runs 429 and 432 supplied Conditions 65 / wetness 0. Yet
both the run 433 wet-seed monitor and the run 429 dry-seed monitor visibly said
`Wet`. Weather mode 4 is random-through-file in the original GTR2; the seeded
values are not an effective deterministic override here. Do not use the
3.200/3.194 versus 3.187/3.197 s values to estimate a wet/dry effect.

The local GTR2 helper's documented mode-0 rainy-file route also failed in this
Wine setup. Run 434 requested 85/50/50 and 22.4/21.0 °C but its Race monitor
said Dry/Sunny and telemetry read 31.2/40.3 °C at 100 km/h. Run 435 used the
helper's exact rainy forecast file (SHA-256
`429f0a4bdc389e0642bb709fc2b5feb3dd852b89849c40c9b7d26646e72a1e68`); the
game rewrote it during load to a Race block with `Conditions=0` (after-load
hash `8120dc2a2711c8ec8c58755d546a2af4f5588e8be2eccf44d1d658fdb183ecbd`),
and the monitor again said Dry/Sunny. Runs 424, 429, 431, 432, 434 and 435 are
not accepted as controlled original wetness or temperature evidence. Preserve
their input, after-load and monitor artifacts in the sibling evidence folder.

A more defensible condition match is original Weather=2 (Raining) against port
Weather=2 with `wcond=0.82`. The original monitor in run 419 visibly says Wet;
the owned reverse-engineered spec states Weather=2 has Conditions 0.82, rain
and starting on/off wetness 0.40. The original telemetry map still has no
validated wetness field (`surf_*` remained zero), so that 0.40 is a
spec-backed mode value plus a visible wet-state marker, not direct original
map readback. On the port, run 437's `--drylog` directly read
`w_on=w_off=0.400`; the monitor log said Raining / Hard Wet. At 100 km/h it
read 19.5/20.4 °C ambient/track and stopped in 2.936 s. Original mode-2 wet
runs 265/419/421 were 20.0/20.6 °C and averaged 3.207 s (n=3). Port runs437
and438 averaged 2.938 s (spread 0.003 s) at 19.5/20.4 °C. This is a
near-temperature-matched wet comparison; the 0.269 s (9.2%) delta is
provisional because the original wetness is spec-backed plus categorical UI
readback, not directly exposed in the map. The port same-mode dry run439 used
`wcond=0.65`, directly read 0.000 on/off wetness and stopped in 2.713 s at
19.5/21.4 °C. Its difference from the port wet mean is 0.225 s, with a 1.0 °C
track-temperature difference. This is a useful port-side control, not a
temperature-controlled wetness estimate.

Port runs427 and430 remain direct .500/0.000 wetness observations at track
temperatures 21.6/22.7 °C. Run436 used `wcond=0.82` in port Weather=1 and read
0.400; it stopped in 2.887 s at 22.4/21.8 °C. Run428 is an overshoot/collision
and is rejected. The new `--weather` and `--drylog` brake-harness options
preserve the exact mode and runtime wetness used for each port observation.
Host timeout after capture in runs436–439 did not invalidate their complete
speed-crossing data.

#### Additional preserved capture audit (2026-12-27)

The existing `run423/monitor_race.png` visibly reads track **Wet** at 20 °C and
ambient **20 °C**. Its `telem.csv` reads 20.0 / 20.6 °C near 100 km/h and
`result.txt` reports 3.197 s. This is a useful temperature-matched wet
observation. The run folder does not preserve its weather input/configuration,
so keep it out of the controlled Weather=2 n=3 average until that provenance is
recovered. `run422` monitor was separately checked and reads Dry, with 10.9 /
20.0 °C; it remains a valid dry observation but is not temperature matched.

The run423 screenshot SHA-256 is
`ebc72d7a03280a34bbd6630cc66d51fe7572c9fe82b047f1b57a7a5f9b7c5bc7`; the
telemetry SHA-256 is
`c3dc53498bb9fd991a9e4e7f15fbf00e779fd33cd9ce64075d5f4d13e00ada2d`.

#### Candidate dry method from the weather law

`spec_annexes_physique.md` §§6.2–6.3 says Weather=1 (Overcast) starts at
Conditions 0.65 and the rain law returns zero at `c <= 0.65`; its initial
on/off wetness should therefore be zero. This is a source-backed candidate,
and now has a port observation. Run 440 used Weather=1 with `wcond=0.65`;
`dryline` read `w_on=w_off=0.000`, telemetry at 100 km/h was 22.4/23.0 °C
ambient/track, and the stop was 2.735 s. Its race output reached the complete
brake crossing, but rfpc was later killed by the harness's 150 s timeout
(rc=124); the measurement remains complete. It is a verified port dry state,
not temperature matched to original run422's 10.9/20.0 °C. The actual port
renderer was NVIDIA GeForce GTX 1060, Vulkan 1.4.312, driver 580.196.11.

Original run440 tested Weather=1 with Rain Amount=0. The Race monitor visibly
said Dry (sunny conditions icon); telemetry near 100 km/h read 20.0/27.0 °C
ambient/track, and the stop was 2.678 s. The monitor screenshot was taken near
session start and its displayed 20 °C is not the later telemetry temperature.
This verifies an original dry state,
but its track temperature is about 4 °C above port run440 (22.4/23.0 °C), so
the braking values are not a matched-temperature cross-engine comparison.
The capture reached the requested brake measurement and exited through the
normal harness path. DXVK's startup log selected NVIDIA GeForce GTX 1060 with
driver 580.196.11 and skipped llvmpipe. Local results are under
`${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/`.

Weather=1 is therefore verified dry on both sides, but temperature alignment
remains open. The source-backed control knob is session start time: the original
uses per-mode PLR `RaceStartingTime` (minutes after midnight; player default
840/14:00; −1 keeps the track's time), and the weather update uses start time
plus elapsed session time (`spec_seances.md` §7.3; `spec_annexes_physique.md`
§6.3). The scratch profile has no explicit `RaceStartingTime` key, so the
current run is on the default path. The GDB's `RaceStart=11:30` only applies
when the PLR keeps the track time. Next, make one explicit time change at a
time, measure both temperatures at the 100 km/h crossing, and verify the Race
monitor remains Dry; don't infer a match from the time setting alone. Port
time-setting parity still needs to be established before comparing times.

#### Session-time override attempts (2026-12-27)

Run441 inserted `FRACE RaceStartingTime="600"`; run442 inserted unprefixed
`RaceStartingTime="600"` in `[ Race Conditions ]`. Both were removed when the
game saved the PLR, and both retained 20.0/27.0 °C near 100 km/h. Existing
`spec_reglages.md` describes per-mode values saved under `QUICK`/`MULTI` and
copied into `GPRIX`/`CURNT`, so run443 tested the spec-derived form:
`QUICK RaceStartingTime="600"` in `[ Race Conditions ]`. The pre-run PLR copy
confirms that exact input; after the game saved the profile, no
`RaceStartingTime` line remained. Run443 also retained 20.0/27.0 °C at the
100 km/h sample and stopped in 2.683 s. Its Race monitor and full crossing are
valid, but this is not evidence that the setting was applied. Run441 and 442
stopped in 2.672 s and 2.679 s respectively.

The spec's `GPRIX` prefix conflicts with the installed profile's race-mode
prefix `FRACE` for settings such as `Weather`; the game discards the `QUICK`
time line as well. A bounded search of the owned executable found no literal
`RaceStartingTime` string or direct reader reference (details and limits in
[`gtr2-binary-reverse.md`](../../knowledge/topics/gtr2-binary-reverse.md)).
These three attempts therefore leave the effective time unverified. Stop
direct PLR insertion until the serialized reader/key contract is established
or a runtime time-of-day readback can confirm application. Raw run443 input,
telemetry and monitor captures are under
`${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run443/`.

Next: establish a verified original dry control at measured temperatures,
then align the port dry control before reporting a cross-engine wet/dry delta.
Do not change physics. Full raw captures, monitor images and weather files:
`../open-gtr2-evidence/b2_session_checkbox_20261227/`.

#### Read-only owned-PE key inventory (2026-12-27)

To test whether the missing key literal lived in another installed module,
searched every `.exe` and `.dll` below `../isimotor/GTR2Steam` with `rg -a -l`
for the ASCII strings `RaceStartingTime`, `Practice1StartingTime`,
`QualifyingStartingTime`, and `WarmupStartingTime`. No match was returned. The
inventory includes the game, dedicated server, config utility, reporter,
time-trial installer, and installed DLLs. This only rules out those literal
ASCII strings in those PE files; it does not rule out UTF-16, packed data,
generic registration, or computed names. No game files were modified. Static
search procedure and limits are in
[`knowledge/topics/gtr2-binary-reverse.md`](../../knowledge/topics/gtr2-binary-reverse.md).

A follow-up read-only context check around the two `RaceStart` byte hits found
`DedicatedServer.ini`, `SeasonRaces`, and `SessionRaceLaps=%d` near the
`RaceStart=%d` format at file offset `0x27160C`; the second name list near
`0x271A40` groups `RaceStart` with `DifficultyMode`, `SkipFormation`, live
updates, lobby and reporting keys. This is consistent with a server/session
configuration family, not proof of a PLR reader. It weakens `RaceStart` as a
lead for the missing `RaceStartingTime` setting and does not justify another
PLR insertion. Full limits are in
[`knowledge/topics/gtr2-binary-reverse.md`](../../knowledge/topics/gtr2-binary-reverse.md).

Follow-up UTF-16LE and UTF-16BE scans of the same 17 installed PE files found
no exact session start-time key strings. This closes only straightforward
ASCII/UTF-16 literal searches in those PE files; packed archives, generic key
registration, computed names and runtime transforms remain outside scope.

The existing shared-memory telemetry schema was also checked as a no-UI
readback alternative: `game/rf_shared.h` exposes elapsed/session time (`currentET`,
`endET`, `lapStartET`) and ambient/track temperatures, but no track time-of-day
field. The plugin reader therefore cannot directly prove whether a PLR start
clock was applied. This is a schema fact, not a runtime capture result.

A final read-only text/config inventory searched 703 installed `.plr`, `.ini`,
`.txt`, and `.cfg` files for the four exact session start-time names. No match
was returned. Together with the PE ASCII/UTF-16 scans, this rules out those
literal names in the straightforward installed executable, DLL, profile and
text-config locations. It does not rule out encoded packed data or a generic
reader whose key is synthesized; no additional direct profile insertion is
justified.
