# cornering cornering row, original arm: first valid results (2026-12-21)

am_diff `--mode corner`, GT3-RS, 4Imol, full steering lock (the original's key is binary),
pulsed throttle (0.1 s on / 0.2 s off), steer from +5 s of A hold, 4 s hold.
Parser gate: CORNER_VBAR_TARGET=105, TOL=25, spiral rejection (vspan <= 0.15).

| run | n | window t | r (m) | resid | vbar | a_lat | vspan | valid |
|---|---:|---|---:|---:|---:|---:|---:|---|
| 116 | 21 | 80.16-81.15 | 61.70 | 0.019 | 101.6 km/h | 1.315 g | 0.034 | yes |
| 117 | 21 | 80.26-81.25 | 67.77 | 0.053 | 101.8 km/h | 1.203 g | 0.031 | yes |
| 118 | 21 | 80.12-81.07 | 73.51 | 0.099 | 100.0 km/h | 1.071 g | 0.037 | yes |
| 119 | 22 | 82.17-83.16 | 94.67 | 0.189 | 101.2 km/h | 0.850 g | 0.034 | yes |

**n=4 mean 1.110 g, spread 0.465 g** (n=3 for 117-119: mean 1.041 g, spread 0.353 g). Mean speed is consistent (~101 km/h) but the fitted radius varies 62-95 m (34 %): the maneuver is not repeatable enough yet for a tight number.

## Port vs original (row reading)

| arm | maneuver | value | spread |
|---|---|---|---:|
| port (`cornerdrive`) | 0.35 steer, 50->75 km/h hold 2 s, last-1-s mean | 0.729 g | 0.011 g |
| original (`am_diff`) | full lock, ~101 km/h, pulsed throttle, circle fit | 1.041 g (n=3) | 0.353 g |

**Not a grip verdict.** The two arms differ in speed (75 vs 101 km/h mean), held steer (0.35 vs 1.00 - the original key is binary), metric (last-1-s mean of logged lat g vs Kasa circle fit), and the original's spread (0.353 g) dwarfs any between-arm difference the port's precision could resolve. Per cornering's own reading rule, a difference in held steer is a steering-model answer, not a grip answer. The port's corner number is the only tight one; the original's is the first valid original-side evidence but too scattered.

## Harness fixes that made this possible (committed)

- `37feb49`: click DRIVE again while the monitor's RACE button (red pixel) is still up - runs 110/115 had scanned a menu as the cockpit.
- `bd717ba`: observe-and-retry the summary session unticks (run114's click missed; monitor opened on qualifying 2).
- `7522773`: pulsed throttle during the hold + parser gate (speed target, spiral rejection).
- `e601c59`: A held through the steer, timings by env.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/g002_orig_corner_{smoke7,n3}.stdout`.

## Speed-anchored rerun (runs 123-125, `ee42e9c`/`ee432fb`)

The steer now fires at a live 100 km/h crossing of the running CSV (CSV-aware read: the quoted track name had shifted awk's columns and invalidated the first attempt, runs 120-122, all vspan>1 valid=NO).

| run | steer at | r (m) | resid | vbar | a_lat | vspan | valid |
|---|---:|---:|---:|---:|---:|---:|---|
| 123 | 100.2 km/h | 69.28 | 0.077 | 89.0 km/h | 0.899 g | 0.036 | yes |
| 124 | 100.3 km/h | 77.56 | 0.091 | 92.3 km/h | 0.864 g | 0.034 | yes |
| 125 | 102.8 km/h | 62.77 | 0.043 | 93.9 km/h | 1.106 g | 0.034 | yes |

**n=3 mean 0.956 g, spread 0.242 g** (was 0.353 g with the fixed sleep; the radius still varies 63-78 m, from the car's line/heading at onset, not the onset speed any more).

## All valid original windows so far

0.850, 0.864, 0.899, 1.071, 1.106, 1.203, 1.315 g (7 windows, mean 1.044 g, spread 0.465).
Port arm (0.35 steer, 50->75 km/h): 0.729 g, spread 0.011 g.
The arms remain not comparable (speed, binary full-lock steer, metric); no grip verdict.

## More anchored repeats (runs 134-136) and a low-speed probe (137-139)

Speed-anchored at 100 km/h, runs 134-136: 0.775 / 0.629 / 0.887 g (all valid; r 76.1-93.0 m).

All six anchored windows (123-125, 134-136): 0.899, 0.864, 1.106, 0.775, 0.629, 0.887 g
-> **mean 0.860 g, median 0.881 g, spread 0.477 g**. The scatter is repeat noise, not one
outlier; full lock at ~100 km/h is at or over the limit, where the fitted radius (63-93 m)
is chaotic.

Low-speed probe (ORIG_CORNER_KMH=60, runs 137-139): all three windows INVALID - 9 s long,
mean speed 12-14 km/h, vspan > 1.3: the car does not hold a circle at full lock from
60 km/h either (the window is a stopped/off-track tail, not a corner). Not usable.

## Corner arm: honest state

| arm | operating point | value | spread |
|---|---|---|---:|
| port | 0.35 steer, 50->75 km/h | 0.729 g | 0.011 |
| original | binary full lock, ~100 km/h onset | 0.860 g (mean) / 0.881 (median) | 0.477 |

The original's full-lock maneuver is too scattered for a tight number; the arms remain
different operating points. A tighter original number would need a partial-steer
technique (the key is binary) - a future unit, not a tuning decision.

## Partial steer by pulsing the key: does not work (runs 140-142)

`6c76d23` pulsed the steer key 0.1 s on / 0.1 s off (A held). Result: mean held |steer| 0.163-0.250
(max 0.42-0.45) but every window invalid - r 12.5-16.9 m, residual 3.8-6.0 m, a_lat 8-10 g,
vspan ok. The sawtooth steer input makes the car yaw back and forth, so the path is not a
circular arc and the Kasa fit collapses. The key steering is a rate command with a return
to centre on release: there is no way to HOLD a partial angle with a binary key.

The original corner arm therefore stays at full lock: mean 0.860 g, median 0.881 g, spread
0.477 g (n=6). A tighter original number needs an analog steering source (a virtual gamepad
axis at the Wine level or a steering-lock setup change), a future unit. Port: 0.729 g,
spread 0.011, at its own (0.35 steer) operating point.

## Review correction (2026-12-21 16:45, cornering §8 + `cornering_original_arm_review_20261221.md`)

**Every original corner value above is invalid — the windows are off-road (GRASS), not repeat
noise.** Recomputed from the raw CSVs (`${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/`):
the `surf_*` columns go to `2` (GRASS) within ~0.8-1.5 s of steer onset in every run.

| runs | onset speed | first non-DRY sample after steer onset | non-DRY in the accepted window |
|---|---:|---:|---|
| 116-119 | ~113-115 km/h | +1.1 to +1.5 s | 4/21, 6/21, 6/21, 9/22 |
| 123-125 | ~102-105 km/h | +1.0 s | 12/17, 15/21, 13/21 |
| 134-136 | ~103 km/h | +1.2 s (run136) | same pattern |
| 137-139 (60 km/h) | 66-69 km/h | +0.76 to +0.82 s | off-road before the window closes |
| 140-142 (pulsed steer) | 105-115 km/h | +1.5 to +2.2 s | also off-road in part |

So the 0.629-1.315 g values and the 0.48 g spread are the tarmac->grass transition and grass
sliding (100 -> 60 km/h in ~0.5 s), not lateral grip. The scatter is the road edge. Withdraw
the values; the "full lock is at or over the limit so the radius is chaotic" reading is not
supported by these runs.

**The parser has no surface gate** (`scripts/am_diff.sh` ~470-599: the window grows from ONSET
until the lateral offset from the initial tangent exceeds `HALF_W=6.0 m`; the Kasa fit gates on
resid/vbar/r/vspan only). Add: read the four `surf_*` columns per row, end the window at the
first sample where any wheel is not 0, put `nonDRY=` in `result.txt`, and mark a window with a
class change inside it invalid.

**The steer sign is opposite between the arms:** original Left key -> CSV `steer = -1.000`
(negative = left); the port's steering input is right - left (`game/stepin.c`,
`{SI_STEER_RIGHT, SI_STEER_LEFT}`; forced `in->steer` passes straight to `unfilteredSteering`,
`main_drive.c:334`, `stepin.c:437`), so `cornerdrive` STEER = +0.35 drove **right**. The
"(signed, + left)" comment is wrong. Match the direction (port `STEER = -1.0` for the
original's Left key, or press Right on the original; verify on the track).

**Blocked-by-nothing alternatives to an analog device for a lower-lock steady arc:** the game's
own `Speed Sensitive Steering` PLR/controller key works on keys as on wheels (`spec_reglages`
B.5.3: S = 0.95 x key, phi(v) = 1 - S*(1 - cos(pi v / 64))/2; current PLR value 0.1 gives
phi ~ 0.96 at 100 km/h, key 1.0 gives phi ~ 0.62), and the port reads the same setting
(`game/physics.c:1307-1322`) — set the **same** value on both engines to scale full lock down
symmetrically. Otherwise the matched step-steer transient (below) needs no partial steer at
all. And record the 20 Hz shared-map CSV on the port corner runs too (`measure_n*/` has none;
use `rfmap` + `telemread`) so both sides are analysed by one script.

## Partial lock via the profile's Keyboard Steering: not usable yet (runs 160-161)

`Keyboard Steering` is the keyboard's steer ramp rate (`ORIG_KEYBOARD_STEER`, `68e5648`):

| setting | max held abs(steer) | window | valid |
|---:|---:|---|---|
| 0.02 | 0.04 | 19 s, r=181.7 m, resid 29.0 | NO |
| 0.10 | 0.21 | 1.9 s, r=41.2 m, resid 4.1 m (10 %), a_lat 3.55 g | NO |
| 0.20 (default) | 1.00 (saturated) | ~1 s, r 62-95 m | yes (scattered) |

The setting does scale the lock (0.04 / 0.21 / 1.0), but the held steer oscillates while the key is down (observed 0.022 -> 0.035 -> 0.022 at the 0.02 setting - a centering/aid effect) and at 0.1 the path is not a clean arc (resid 10 % of r). No usable partial-lock original measurement yet; an intermediate setting (~0.15) might reach ~0.35 lock but the oscillation must be understood first.

## Steering Help off + Keyboard Steering 0.15 (run 162, `a8a7aef`)

- `Steering Help=0` applied. The held steer STILL oscillates (samples 0.10 0.19 0.15 0.05 0.01 0.10 ...): the aid is NOT the cause of the oscillation; it is the keyboard steering model itself. Max |steer| 0.349 (the ramp setting works).
- The geometric circle fit is degenerate on the short window: n=21, r=21.27 m, resid 1.649 m (passes the 10 % gate), a_lat 6.02 g - the gate said valid but 6 g is not credible; a short arc at a small radius does not constrain r.
- The direct accelerometer reading over the same window (the original's map localAccel x = lateral per cornering): mean |ax| = 11.43 m/s² = **1.165 g**, speed 120.7 -> 133.6 km/h. This is the better quantity for the original arm.

State: partial lock achievable (~0.35 max, oscillating), accelerometer lat g ~1.17 g at ~127 km/h. A tight original number would use the accelerometer mean (not the geometric fit) over a pre-registered window, with the oscillation recorded as a property of the keyboard steering.

## Pre-registration: original corner arm, accelerometer metric (2026-12-21, before runs 163-165)

- Recipe: `ORIG_STEERING_HELP=0 ORIG_KEYBOARD_STEER=0.15 ORIG_CORNER_KMH=100 CORNER_VBAR_TARGET=105 CORNER_VBAR_TOL=30`, am_diff `--mode corner`, GT3-RS, 4Imol, n=3.
- Steer onset: live 100 km/h crossing (existing `orig_wait_speed`).
- Window: the parser's own window (`window_t` in the log, onset + 0.75 s lead, ends at the 6 m lateral break).
- Metric: **mean |ax|** (the original map's lateral acceleration, cornering axis) over that window, plus the window length, mean speed and max held |steer|.
- The held-steer oscillation is recorded as a property of the keyboard steering model (Steering Help off did not remove it), not as a failure.
- Expected from run 162 (single probe): ~1.1-1.2 g at ~120-135 km/h; the spread is what this arm measures.

## Accelerometer arm result (runs 163-165)

| run | window | mean abs(ax) | mean speed | max abs(steer) | surf bad |
|---|---:|---:|---:|---:|---:|
| 163 | 1.32 s | 0.740 g | 131.9 km/h | 0.19 | 0 |
| 164 | 1.06 s | 0.999 g | 125.4 km/h | 0.28 | 9 (exclude) |
| 165 | 1.05 s | 1.188 g | 128.0 km/h | 0.42 | 0 |

**n=3 mean 0.976 g, spread 0.448 g** (excluding the surf-contaminated 164: n=2, 0.740/1.188, mean 0.964, spread 0.448).

The scatter tracks the held-steer oscillation's amplitude (max |steer| 0.19-0.42 across runs): the keyboard steering model produces a different effective lock each run, and that is the dominant uncertainty of the original corner arm under every technique tried (fixed sleep, live speed anchor, pulsed keys, lowered Keyboard Steering, Steering Help off, geometric and accelerometer metrics). The port's tight number (0.729 g, spread 0.011, cornerdrive) stands alone; a tight original comparison needs a deterministic steering source (not available here).

## Accelerometer arm extended (runs 180-182, same pre-registered recipe)

| run | mean abs(ax) | speed | max abs(steer) | surf bad |
|---|---:|---:|---:|---:|
| 180 | 0.951 g | 129.4 km/h | 0.27 | 0 |
| 181 | 1.244 g | 124.8 km/h | 0.38 | 3 (exclude) |
| 182 | 0.987 g | 129.0 km/h | 0.23 | 0 |

All surf-clean windows together (163, 165, 180, 182): 0.740, 1.188, 0.951, 0.987 g ->
**mean 0.967 g, spread 0.448 g** (n=4 clean; 164 and 181 excluded for surf contamination).
The scatter again tracks the held-steer amplitude (max lock 0.19 -> 0.42 gives 0.74 -> 1.19 g):
the keyboard steering oscillation, not the measurement, sets the spread. More repeats do not
tighten it - the same conclusion as before, now on 6 runs.

## Review correction (2026-12-22): the oscillation is the harness pulse loop, not the keyboard model

`scripts/am_diff.sh:1265-1270` still runs the 0.1 s on / 0.1 s off steer-key pulse introduced in
`6c76d23` (never restored), so runs 140-142, 160-165 (Keyboard Steering 0.02/0.10/0.15,
Steering Help=0) and 180-182 were all **pulsed**, not held: run162's raw `steer` bounces
0.0 ↔ 0.19 every 0.1 s from the first samples, which is the linear ramp chopped by the duty
cycle (`spec_reglages` §4.1: `10·K`/s). Restore the continuous hold; the ramp is then monotone
(0→1 in 0.67 s at K=0.15) and the acceleration arm becomes deterministic. Details, the
matched steer-ramp design for `cornerdrive`, and the `localAccel` rotation-term fix:
`evidence/am_brake/cornering_pulse_loop_and_localaccel_review_20261222.md`.
