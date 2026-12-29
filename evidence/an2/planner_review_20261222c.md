# Planner review 2026-12-22c: T25 settled; cornering slip still open (low-speed/steady test needed); wet arm can be unblocked (percent-scale weather.txt); HUD first slice has a PC-default bug and a fixture-path explanation

Reviewed worker commits `5e98060..0f89195` and independently recomputed: T25 lines from
the 20 Hz CSVs, the geometric body slip from positions + map orientation on the
force-vs-slip runs (original 230-232, port cornermatch32-34), the wet-weather runs
216-218 (`UserData/Log/weather.txt` behaviour), and the HUD test runs/inis
(`dist/rfpc/run/hud*`).

## 1. T25 (launch) — verified, settled

`python3 tools/launch_compare.py` on the original 20 Hz captures gives
run220/221/222 = 3.689/3.647/3.622 s (mean **3.653**, spread 0.067); the port's
20 Hz am_brake runs 1-3 = 3.529/3.512/3.511 (mean **3.517**, spread 0.018).
Delta original − port = **+0.136 s** (port 3.7 % faster). The shared-method figure
reproduces; the +0.300 s T23 metric is retired. Close T25.

## 2. Cornering / slip attribution — the measured offset is real, the attribution is not closed

- **Geometry check passes on both engines.** Body heading from the map orientation
  (`-yaw_deg`) minus the position-derived travel heading, compared with the
  exported `slip_deg`: original 230-232 mean diff +0.10/+0.11/+0.13 deg (sd 0.08-0.18);
  port 32-34 +0.34/+0.33/+0.32 deg (sd 0.08-0.11, smoothing/time-alignment bias).
  So `slip_deg` is a genuine body slip relative to the velocity of the reported
  position, not a formula artefact on either side; the port really carries
  ~1.5-1.8 deg more body slip at matched steer/path-g, at partial and full lock,
  on throttle and coast, setup-matched and aids-off.
- **What the new attribution settles:** aids-off leaves slip unchanged (6.2 vs 6.3);
  the original's saved `.svm` setup applied to the port (`setupsvm=`) leaves slip
  essentially unchanged (6.17 vs 6.30, map ax closes to 1.223 vs 1.242); the
  force-vs-slip table at matched loads agrees within ~5 % **as binned by body slip**;
  front force share agrees within 0.03 across steer bins. The 3 m-off-path stop
  truncates the port's right-turn full-lock window to 0.25-0.43 s while its slip is
  still rising (5.9 -> 7.7), whereas the original's window is 0.70-0.82 s.
- **Why it is not attributed yet — a kinematic contradiction the report glosses over.**
  With the same car/setup, same aids, same path curvature and same axle forces
  (path g and front share match), the steady-state bicycle relations
  `alpha_f = delta - beta - a*r/v`, `alpha_r = -beta + b*r/v` say that a 1.5-2 deg
  higher body slip at the same steer and curvature requires either a different
  actual front-wheel angle `delta` or different wheel slip angles (hence different
  force-vs-wheel-slip curves). The force-vs-body-slip table agreeing does not settle
  that: body slip is not wheel slip, and the binning spans the plateau. The port's
  wheel angle 0.23-0.25 rad at full lock is consistent with `SteerLockRange`
  (5, 0.5, 37), `SteerLockSetting=20`, S=0.95x0.10; **the original's road-wheel angle
  is not exported**, so "rack mapping not supported" (by identical settings/content)
  is not a measurement. Also, the understeer gradient K port 134e-4 vs original
  103e-4 is mathematically the same slip offset expressed via `delta = |steer|*0.215`
  (assuming the port's rack for the original too) and its intercepts are negative
  (-0.54 / -2.14 m); it is not independent evidence.
- **Decisive cheap tests (before more fitting):**
  1. **Low-speed geometry pair** (~20-30 km/h, steer 0.4-0.6, lateral g < 0.2):
     tyre slip angles near zero, so path curvature per steer measures the actual
     steering geometry/lock law and body slip is geometric. If the port still has
     more slip or a different radius, it is a steering/lock or reference-point
     difference (GTR2's speed-sensitive steering law/constants need not equal the
     rFactor 1.255 `spec_reglages` formula the port implements); if they match at low
     speed, the offset is tyre/balance.
  2. **Settled full-lock window:** make cornerdrive's 3 m-off-path stop a parameter
     (right turn has ~6 m margin) or use a steer that keeps the car on the dry road,
     and compare at matched time-since-full-lock (original 0.7-0.8 s window). The
     current port windows are early transients; yaw inertia/damping would show up
     here. Check whether port slip settles to the original's value or plateaus higher.
  3. If 1-2 do not explain it, compare a second car/track and inspect GTR2's steering
     law (binary RE / a direct measurement of original front-wheel angle if a route
     exists, e.g. replay/derived geometry), not more understeer regression.

## 3. Wet arm: reopen — run 217 input attribution is unresolved; the described values were in the wrong unit

The worker closed the original wet arm after five attempts, saying the game regenerates
`weather.txt` at load and ignores the seeded file. Two pieces of evidence contradict the
"no effect" reading and point to a unit bug:

- **Mode 0 run 217 is not a baseline dry run:** its telemetry ambient/tracktemp are
  **21.2 / 30.3 deg C**, versus every dry run's **20.0 / 26.8-27.1** (runs 130-133,
  211-215, 216, 218; workspace `/tmp/open-gtr2/evidence/am_diff/original/run217/telem.csv`).
  This is a real telemetry difference. The retained run217 folder has no seed file,
  pre/post hash, or read trace, so it does **not** establish that the seed caused the
  change. Mode 4 run 216 stayed at 20.0/27.0; that single output does not identify
  mode 4's file behavior.
- **The described worker seed used fractions, not percentages.** The evidence
  text says `Conditions 0.97 monsoon, wetness 1.00, Ambient/Track 18 deg C`. GTR2's
  weather file (and the repo's own generator `game/weather.c` `weather_random_text`,
  and GTR2's own written `UserData/Log_Dedicated/weather.txt`) store **percentages**
  (e.g. `Conditions=10.53`, `Conditions=79.59` in the agentshare rainy file; wetness
  `0.00..100.00`). If the described `Conditions=0.97` bytes were used, the law
  `h = min(1, (c-0.70)/0.30)` gives `c=0.0097` -> h=0, dry. This unit
  interpretation does not attribute run217's 30.3 C reading to that seed because
  the exact bytes are not retained.
- **Tooling gap:** `scripts/am_diff.sh` only edits the five PLR `Weather` keys
  (`ORIG_WEATHER_FILE`); there is no committed generator/installer/backup/restore for
  `weather.txt`. That attempt lived outside the script (unreproducible); put it in a
  tracked helper/block.
- **Superseded 2026-12-29:** do not retry a percent-scale weather seed yet. The
  owned GTR2 PE has an internal selector-0 path that can generate/write a forecast
  during game initialization and a separate selector-0 path that loads a forecast
  during session restart. Selector mapping to result metadata `FRACE Weather=0`
  and the actual run-specific file read are unresolved. See
  `../am3/fuel_weather_source_reproducibility_20261229.md` before proposing another
  weather or fuel run. The old proposed retry was:
  write a weekend forecast using `Weather=0` (mode 0) and
  **percent** values for all eight session blocks, e.g. `Conditions=98.00`,
  `OnPathWetness=100.00`, `OffPathWetness=100.00`, `AmbientTemp=20.00`,
  `TrackTemp=20.00`, with per-minute sub-blocks at the same conditions; install it
  as the scratch install's `UserData/Log/weather.txt`, back up/remove any existing
  file, restore both file and PLR afterwards. Record the installed file's hash/content
  and the telemetry ambient/tracktemp as the positive control; full wet should then
  lengthen the cold-disc 100->0 stop by ~12 % (port measured 3.093 vs 2.752 = 1.124
  on GT3), and a weather monitor screenshot (rain icon) is secondary. If Conditions=100
  yields dry despite the temperature shift, only then pursue the in-game conditions
  UI / dedicated-server routes. This unblocks queue 3 and AO4.

## 4. GTR2 HUD first slice — visible, but not on by default; the page-trace puzzle is a test-fixture path bug

- **What works:** `PORT_GTR2_HUD` fallback draws the first overlay slice on RF1-HUD-absent
  content (verified frames in the worker's runs: `LAP 01/255`, BEST/CURRENT/SPLIT,
  `FUEL 50%`, gear/speed, RPM, POS cluster). The commit `0138bc3` adds `hud_commands`
  in the fallback and a page-name line.
- **Bug 2 — hygiene:** a temporary `pagetrace` `fprintf` was used in the working tree for
  the `hudcmd4` run and reverted afterwards (`game/hud.c` clean now); do not commit it.
- **Bug 1 — PC default is 0.** `game/port.c` defines `PortDef { key, vita, vita_emulator, pc }`
  and the row is `[PORT_GTR2_HUD] = {"~GTR2 HUD", 1.0f, NAN, 0.0f}`. On PC the
  fallback is therefore off unless a profile's `rfvita_options.ini` sets the hidden
  `~GTR2 HUD=1` (the run's `port choices (PC)` log confirms `GTR2 HUD=0`). The RF1
  loaded-HUD path is unaffected (it requires `g_loaded`), so set the PC row value to
  1.0f (opt-out via the ini remains possible) and re-verify a normal run with no
  custom ini. The worker's note already flags this decision; it should be done, not
  left as a hidden toggle.
- **Why the toggle read 0 in the page tests — fixture paths, not a settings-load bug,
  not the Car Tool.** `settings_load` (`game/settings.c:723-737`) reads
  `<own_root>/UserData/<player>/<player>.PLR`, then `rfvita_options.ini` in that same
  `<own_root>/UserData/<player>/` dir. `hudlog2` (the working visible-HUD run) has
  the complete profile at `dist/rfpc/run/hudlog2/UserData/Shovas/` (`Shovas.PLR`,
  `Controller.ini`, `rfvita_options.ini` with `~GTR2 HUD=1`) and its startup `port
  choices (PC)` log line shows `GTR2 HUD=1`. In `hudpage*` and the later `hudcmd*` runs
  the ini ended at root `run/<name>/Shovas/` (or `UserData/Shovas` without the PLR in
  hudpage6) - every one logs `GTR2 HUD=0`. The worker's recent `hudcmd4` command
  `cp -r dist/rfpc/run/hudlog2/UserData "$RUN/"` with `$RUN` not existing copies the
  *contents* of `UserData` (i.e. `Shovas/` with the PLR and ini) to the run root instead
  of `$RUN/UserData` - verified: `run/hudcmd4/Shovas/rfvita_options.ini` exists, no
  `run/hudcmd4/UserData/Shovas/rfvita_options.ini`, and its stdout logs `GTR2 HUD=0`.
  Create `$RUN` first and copy to `$RUN/UserData/Shovas/`, then the profile ini is read.
- **The "Car Tool guard" conclusion from `9770e65` is wrong.** `game/cartool_public.c`
  (`cartool_on`) returns 0 unconditionally in rfpc.exe, so the `if (!cartool_on())`
  guards around `hud_frame` are always true; 0 there is not the reason `hud_commands`
  went uncalled. The fallback skipped because `port_on(PORT_GTR2_HUD)` was 0 (profile
  ini misplaced), exactly the same root cause as the startup log line. `hudtest_step`
  logging `hud_page()+1` **before** applying its step is also worth remembering (expect
  page 1 then page 2 once the fallback runs).
- **New worker commit `0d92554`:** `main_drive.c` now derives `display_mode` from the
  rising edge of `cs->value[CTL_DISPLAY_MODE]` instead of `cs->pressed`, so a held
  `cmd=Display_Mode` reaches `hud_commands`; real keys are intended unchanged. This is a
  fine input fix, but it only matters for *RF1-style* pages, which GTR2 may not have
  (see next bullet). `pagetrace` was added temporarily in the 21:37 `hudcmd4` run and
  reverted afterwards - ensure no trace is committed in the next commit.
- **Scope/fidelity caution:** GTR2's captured original overlay is a single composite
  HUD (POS/lap/session-time/fuel/aids/MoTeC dial); four key-sequence captures
  (Display Mode, arrows with HUD on/off, pit keys) produced **no page changes**, and
  the PLR control list has no MFD-page binding. Do not implement the RF1 seven-page
  model on GTR2 content unless a GTR2 page is actually observed; the page-advance
  debugging may be building for behavior the original lacks. The slice's visible
  text also differs from the capture: top-right is `LAP 01/ 0:09:47` (lap number /
  session time), not `LAP 01/255`; bottom-left is `FUEL 49.9/22`-style, not `FUEL 50%`;
  the MoTeC arc, aid icons/PIT button and real gap values are not drawn yet. Next
  HUD unit should (a) fix the PC default, remove the trace, verify with the working
  profile layout; (b) capture more original HUD states (aids on/off, fuel/tyre
  states, pit window, different laps/speeds, minimal-HUD option) and align the default
  overlay fields/layout to them; (c) only then extend pages if observed; (d) add an
  autotest assertion/visual regression rather than relying on a manually inspected
  frame.

## 5. Queue after this review

1. Cornering: run the low-speed geometry pair + a settled full-lock window; record
   the slip difference as open (or close as a measured handling difference) after
   those tests. Do not treat K or force-vs-body-slip as attributing the cause.
2. T25: **closed** (+0.136 s, shared 20 Hz method; T23 +0.300 s retired). Optional
   Row-2 n>=6 brake repeats remain, not blocking.
3. Wet brake/AO4: **paused** until an original file-access observation establishes
   what the mode-0 session actually reads. Do not repeat the superseded forecast
   seed. Reconsider a controlled wet comparison only with per-run path/content and
   live-condition evidence.
4. HUD: PC default + trace cleanup + working-layout verification; align default
   overlay with the captured original; capture more states; do not invent RF1 pages.
5. Then the reassessment (AO5 vs AN Driving School/Time Trial).

Strategic note: the T25/cornering/wet-era tooling now yields the first same-method
numbers for launch and full-lock cornering; the largest remaining user-facing gap is
the HUD/MFD (now a visible first slice but off by default and incomplete), followed
by Driving School/Time Trial/Championship and rendering appearance. Keep each slice
measurable against the original captures rather than adding model-driven features
(such as unobserved MFD pages).
