# T25 notes — manual-tap-free launch/profile isolation (Guidance #34)

**Status:** telemetry analysis only (no new runs). Source runs are the T23-matched
set on scratch (`/tmp/open-gtr2/evidence/am_brake/port/run{1,2,3}/telem.csv`,
`/tmp/open-gtr2/evidence/am_diff/original/run{13,16,17,18}/telem.csv`). Not a new
paired capture.

## What existing telemetry can show

Telem columns available (telemread): gear, rpm, thr, brk, steer, clutch, speed, ax/ay/az,
wheel temps/wear/susp/grip. **Not available in telem:** shift-mode enum, gear-request
flag, clutch-actuator state (only unfiltered clutch input channel), assist settings.
Shift mode / assists must come from profile/config/logs; shift timing only from gear
transitions.

## Port (am_brake run1-3, T23 matched, 20 Hz telem)

- 0-100: 3.534 / 3.517 / 3.567 s (mean 3.539 s).
- Pre-launch: gear 1 engaged ~2.3 s before t0 (0->1 at rpm 1776-2229, thr 0.88-0.99,
  speed 0). At t0 (thr>=0.95, speed>=0.3 m/s): gear=1, rpm ~6400, thr=1.00,
  clutch(input)=0.000, speed ~1.2 km/h. No scripted shifts (autotest only Accelerate).
- Launch (t0+0.5s): gear 1, rpm ~6345, speed ~11 km/h. t0+1.0s: rpm ~2735, speed ~27 km/h
  (clutch/TC settling visible as rpm drop while in gear 1).
- Upshifts (auto): 1->N->2 at 83 km/h, gap 67-117 ms (20 Hz samples), rpm 5732-6218 -> 4961-4971.
  2->N->3 at 113 km/h, gap 67-117 ms. 3->N->4 at 143 km/h, gap 33-83 ms.

## Original (am_diff run13,16,17,18, T23 matched, 5 Hz telem per am_diff TELMHZ=5)

- 0-100 (best real-launch window per file): 3.616 / 3.634 / 3.889 / 3.654 s (mean 3.698 s).
  Note: each file contains pre-run staging episodes (including a gear=-1 state ~15s before
  the real launch) that can mislead a naive "first t0" selector; t0 here is the candidate
  whose 0-100 is shortest/plausible.
- Pre-launch: gear=-1 at t0-1s transitions to gear 1 ~0.34-0.58 s before t0 (-1->1 or
  -1->0->1). At t0: gear=1, rpm ~6390-6410, thr=1.00, clutch(input)=0.000, speed 1.1-3.5 km/h.
- Launch (t0+0.5s): gear 1, rpm 1891-6344 (spread), speed 9-13 km/h. t0+1.0s: rpm 1879-2076,
  speed 26-29 km/h.
- Upshifts (auto): 1->(N)->2 at 84-86 km/h, gap 212-241 ms where neutral logged (run16 shows
  direct 1->2). 2->3 ~114-116 km/h. 3->(N)->4 ~144-147 km/h, gap 203-257 ms where logged.

## Hazards / what this does NOT establish

- **Sampling confound (blocks shift-timing comparison):** original accel telem is 5 Hz
  (200 ms/sample) vs port 20 Hz (50 ms). A 200-250 ms "gap" at 5 Hz is at the sampling
  floor; real original shift gap could be 0-400 ms. Port 67-117 ms is well-resolved.
  `am_diff.sh` confirms accel uses `TELMHZ=5` (brake uses 20 Hz). No fair shift-timing
  comparison is possible from these files.
- **Clutch channel:** `clutch` is 0.000 on both sides at all sampled points including
  launch; this is the unfiltered input channel, not actuator state. Cannot confirm clutch
  assist behavior from telem.
- **Shift mode / assists:** not in telem. Both sides auto-upshifted with no scripted taps,
  consistent with automatic/semi-auto; effective mode must be confirmed from
  original PLR/profile and port config/log.
- **Original gear=-1 pre-staging:** present before real launch in all 4 original runs;
  meaning not established here (could be reverse-gear encoding or staging artifact). Does
  not affect the real launch window but is a trap for naive t0 selection.

## Port 20 Hz capture (this turn, executed)

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 70 --mode coast --coast-gear ingear --veh SafetyCar.car --hold 10` (20 Hz telemread). Track reported by harness: 4Monza. Profile: `UserData/Shovas/Shovas.PLR` (captured in `t25_profile_settings.txt`: Shift Mode=3 auto, Auto Clutch=1, ABS=2, Stability Control=1, Traction Control=1.75000, Spin Recovery=0, Invulnerability=1).
- Runs (valid 0-100): run70 3.633s (peak 155.0 km/h), run71 3.617s, run72 3.716s (mean 3.655s). `am_brake.sh` parser reported `BAND_MISSING` for the 165->145 coast band (peak 155 < 165) — coast-metric failure only; 0-100/launch telem is valid (1197 samples each).
- Launch signature (all 3): gear 0->1 at t0-0.35..0.37s, gear 1 at t0, rpm ~6400-6410, thr 1.00, clutch input 0.000, speed ~1.1-1.5 km/h at t0. t0+0.5s ~11-13 km/h rpm ~6340. t0+1.0s ~27-29 km/h rpm ~2400-2930. No scripted shifts.
- Upshifts (auto, 20 Hz): 1->N->2 at ~57-59 km/h (t0+2.00..2.17s, gap 33-150ms, rpm ~4000-4350 -> 3313-3567). 2->N->3 at ~121 km/h (t0+4.55..4.73s, gap 50-150ms). Reached 155 km/h (no 4th recorded before release/peak in this window).
- Compared to T23 port runs (am_brake run1-3, 4Imol, 0-100 mean 3.539s): 0-100 is +0.116s slower on mean here; shift points are earlier/lower-rpm (58 km/h / ~4000 rpm vs 83 km/h / ~6000 rpm). Same car/profile/auto-shift mode. Track differs (4Monza here vs 4Imol earlier) and hold differed; cause of shift-point difference not isolated (not claimed as regression).

## Original 20 Hz capture (this turn, blocked)

- Attempted: `scripts/am_diff.sh --engine original --n 1 --start 70/71/72 --mode accel --hz 20 --press-offset 0.3 --veh SafetyCar.car --veh-name "2003 SafetyCar"`.
- Result: harness stall all 3 attempts (run70,71,72). Symptom: `engine STALLED by the brake — starter S (ignition still on)` then `FAIL: engine still dead after starter S`. GTR2 killed after each failure. No 20 Hz original telemetry produced.
- Diagnosis (run71): telemread captured 2794 rows over ~22s but speed constant 0.036 km/h, gear 0, thr max 0.0; `run71_pre/probe/indrive/monitor` screenshots pixel-identical (compare AE 0). Monitor OCR shows "RETTIFILO / MONZA GP (2004)" (session was live on monitor page). Inputs did not take effect. A refocus-before-probe fix was added to `scripts/am_diff.sh` (harmless robustness) but run72 failed with the same symptom.
- Blocker: original GTR2 accel harness could not produce a driving run in this environment/profile (engine/start/input state). Needs manual/debugged capture path or harness fix beyond refocus. Not resolved here.

## Port 5 Hz control (Guidance #35, executed)

- Harness: `scripts/am_brake.sh --engine port --n 3 --start 83 --mode coast --coast-gear ingear --hz 5 --hold 10 --veh SafetyCar.car` (4Monza, 5 Hz). Same profile/settings as above.
- Runs (valid 0-100): run83 3.600s (n=300), run84 3.600s, run85 3.567s (mean 3.589s), peak 155.0 km/h. Coast-band BAND_MISSING only (165->145).
- Same-rate control vs port 20 Hz (run70-72, same track/mode/car/profile): 5 Hz mean 3.589s vs 20 Hz mean 3.655s (delta -0.066s, within run-to-run spread; not a claim of systematic bias, just a same-setup control). Shift timing at 5 Hz is under-resolved (200ms sample period) — confirms #35: 5 Hz cannot establish 200-250ms neutral gaps precisely.

## Port 4Imol 5 Hz brake attempt (failed)

- `scripts/am_brake.sh --engine port --n 3 --start 80 --mode brake --hz 5 --hold 9 --brake-at 17.5 --brake-hold 5 --veh SafetyCar.car` (4Imol). All 3 runs: thr_max=1.00 but speed constant 0.0 (peak 0.0 km/h, n=300). Car stationary at grid (-268.1,-27.55,401.2). Not a telemetry-rate issue; track/start-position/setup issue on 4Imol for this harness path (4Monza coast path works).

## Guidance #36 offline resampled comparison (T23 pair, no new runs)

**Data (existing, scratch):** port `evidence/am_brake/port/run{1,2,3}/telem.csv` (4Imol, SafetyCar, 20Hz, am_brake) and original `evidence/am_diff/original/run{13,16,17,18}/telem.csv` (4Imol, SafetyCar, 5Hz, am_diff). Same car/track. Same profile settings as captured (`t25_profile_settings.txt`).

**Method:** linear interpolation of speed/thr/rpm/gear onto a uniform 0.2s (5Hz) grid from the port's own et range (`dt=0.2s` fixed; native port dt ~0.033-0.05s). Onset = interpolated crossing of 0.3 m/s (1.08 km/h) upward within the selected launch episode (thr>=0.95 & speed>=0.3 m/s candidate, chosen as the candidate whose 0-100 is shortest/plausible to skip original pre-run staging/reverse episodes). 100 km/h = interpolated upward crossing of 100 km/h. Same logic applied to port-native, port-resampled-5Hz, and original-native-5Hz. Sample-quantized value also reported (first sample >=100 minus t0 sample crossing).

**Results (interpolated 0-100):**
- PORT native 20Hz (n=3): 3.547 / 3.549 / 3.544 s — mean 3.547s, sd 0.002, range 0.005s.
- PORT resampled to 5Hz (n=3): 3.555 / 3.567 / 3.567 s — mean 3.563s, sd 0.006, range 0.012s.
- ORIG native 5Hz (n=4): 3.697 / 3.706 / 3.703 / 3.695 s — mean 3.700s, sd 0.004, range 0.011s.
- Delta (ORIG 5Hz - PORT resampled 5Hz, same rate/method): **+0.137s** (orig slower), range overlap gap 0.128s (max port 3.567 < min orig 3.695).

**Sample-quantized (shows 5Hz quantization):** PORT 20Hz 3.539s mean; PORT resampled 5Hz 3.600s (all quantized to 0.2s grid); ORIG 5Hz 3.698s mean (spread 0.273s from quantization/noise).

**Comparison to T23 preregistered metric:** T23 reported original 3.840 ± 0.039s, port 3.540 ± 0.026s, Δ +0.300s. This reanalysis gives a smaller delta (+0.137s). The difference is event-selection/method sensitivity (T23's exact onset selection/windowing differs; original files contain pre-run staging episodes that must be excluded). Both analyses agree port is faster and the gap excludes 0 by a margin larger than sampling/quantization uncertainty; the magnitude is method-sensitive (0.14s this shared method vs 0.30s T23 method). Per #36, the T23 preregistered metric and this shared reanalysis are both reported.

**Limits (per #36):** this is 0-100 performance only. Downsampling cannot recover 20Hz gear transitions or clutch-actuator state. 4Imol paired result does not validate 4Monza; 4Monza port 5/20Hz control is same-track but has no original pair.

## Status vs #35/#36

- Done: same-track same-car same-rate 0-100 comparison produced offline from existing T23 pair (4Imol SafetyCar, 5Hz method). Port 5Hz controls (4Monza) and profile settings captured.
- Not done: original 20Hz/5Hz new capture (harness blocked). Shift-timing/clutch-actuator comparison remains unresolved (sampling + missing channels). 4Imol port fresh run still blocked by grid/stationary issue.
