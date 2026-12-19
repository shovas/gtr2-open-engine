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

## Next step to satisfy #34

A new paired manual-tap-free standing-start capture at **same telemetry rate (20 Hz) on
both sides**, same car/profile/track, no scripted shifts, repeated (>=3/side), with:
- port: `am_diff.sh --engine port` (or brake harness equivalent) but ensure telemread hz=20
  and record config/profile shift/assist settings in evidence.
- original: equivalent capture with telemread hz=20 (am_diff original path uses 5 Hz for
  accel; needs an explicit hz override or a dedicated capture).
- compare: effective shift/assist mode (config), start gear, throttle/RPM/clutch trace,
  gear transition timing (resolved at 20 Hz), and 0-100.
This requires RUNTIME LOCK + original+port runtime. Not run in this turn.
