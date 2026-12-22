# G002: the same window rule on both arms (mean lateral g, 1 s at onset + 0.75 s)

Metric: mean lateral g over [corner onset + 0.75 s, + 1.75 s]; surf 0/0/0/0 required.

| arm | runs | speed in window | held steer | mean lat g | spread |
|---|---|---:|---|---:|---:|
| port (cornerdrive 0.35) | port_ax_n1-3 | ~65-72 km/h | 0.35 steady | **0.661 g** | 0.015 |
| original (accelerometer |ax|) | 163-165 | 125-132 km/h | binary, max 0.19-0.42 oscillating | **0.976 g** | 0.448 |

- Port values from the cornerdrive log (lat g = v*dpsi/dt), surf clean, n=3.
- Original values from the shared map's |ax|, one run surf-contaminated (164, excluded -> n=2 mean 0.964, same spread).
- **Not a grip verdict**: speed, held steer and its stability all differ; the original's spread (0.448) dwarfs the port's (0.015), and the port's steady 0.35 lock at ~70 km/h cannot be compared with the original's oscillating lock at ~128 km/h. What the table now shows is that the metric and window rule are the same on both sides.

## Planner correction (2026-12-22, `planner_g002_pulse_loop_and_localaccel_20261222.md`)

**The original's "oscillating lock" is the harness, not the game:** `scripts/am_diff.sh:1265-1270`
still pulses the steer key 0.1 s on / 0.1 s off (introduced in `6c76d23`, never restored), so runs
140-142, 160-165 and 180-182 all measured the pulse envelope (`Keyboard Steering=0.15` → +0.15 per
0.1 s on-phase, decaying on the off-phase; run162's raw steer bounces 0.0↔0.19 every 0.1 s from the
first samples). Restore the continuous hold (`orig_down comma; sleep $ORIG_CORNER_HOLD; orig_up
comma`) and the steer ramps monotonically at `10·K`/s (`spec_reglages` §4.1) — the oscillation,
the `Steering Help=0` test and the n=6 spread (0.448 g) are pulse artefacts. A held key cannot
*hold* a partial lock (it climbs to ±1), so the matched comparison is a **steer ramp on the port
`cornerdrive` at the same `10·K`/s** from the same point/speed, same 20 Hz CSV on both sides.

**Why the port's map `|ax|` is 0.267 g vs its log 0.661 g:** `rfmap_accel_step` differentiates
the local-frame velocity `lv = Rᵀ v`, which cancels the centripetal term in a steady turn
(`d(lv)/dt = Rᵀ dv/dt − ω×v`). It is the wrong derivative, not noise. Fix: store world `v`,
compute `R_nowᵀ (v_now − v_old)/dt` — then the port's `ax` is the same body-frame acceleration the
original's `mLocalAccel` is (verified quantities and code path in the Planner note).

## Recorded anomaly: the port's map localAccel was ~0 in these runs

The port's shared-map `localAccel` (the rfmap velocity-difference estimate, `game/rfmap.c`) read 0 in 698 of 699 rows of `port_ax_n1.csv`, while speed/steer/position updated normally - unlike the am_brake runs, whose `ax` is well populated (e.g. the neutral-coast anomaly note). The port's lat g above is therefore from the log (heading rate), not the map. The cause is not investigated here; recorded for the planner.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/g002/port_ax_n{1,2,3}.{csv,stdout}`.

## localAccel investigation (bounded, no code change)

Facts gathered from the raw CSVs and the code:
- `rfmap_accel_step` (game/rfmap.c) keeps a 64-sample ring and needs one sample aged 0.15-0.4 s; it RESETS the ring on `dt <= 0` or `dt >= 1.0`, where dt = the map frame's clock minus the previous call's.
- Map write cadence (from repeated et values between 20 Hz reader rows): am_brake run800 ~11 Hz (650 unique et in 1198 rows); cornerdrive port_ax_n1 >=20 Hz (every row a new et).
- At ~11 Hz the ring holds samples in the 0.15-0.4 s window and acc populates (run800 max |ax| 53 m/s2 in the surf2 excursion, 887/1198 nonzero rows). At the cornerdrive cadence the estimate stays 0 (698/699 rows), which needs a sample older than 0.15 s but younger than 0.4 s to exist.
- Hypothesis: at the higher cadence something resets the ring between writes - `game/main_drive.c` calls `race_test_rfmap_frame()` twice (lines 612 and 676); two calls in one frame give the second `dt = 0` and reset the ring to 0 each frame, so it never grows past a few samples. A lower cadence (am_brake's) would leave dt > 0.
- Confirming it needs an instrumented run (a temporary log of dt and the ring length); not done here - recorded for the planner instead of adding and reverting code in the tree.
- The port corner arm already reports the log's heading-rate lateral g (same physical quantity), so the row is not blocked by this.

## After the rfmap dt==0 fix: the map |ax| populates, but it is a different quantity

With the fix (`rfmap_localaccel_dt0_fix_20261221.md`), port cornerdrive runs with rfmap give a populated `ax`:
n=3, window = corner onset + 0.75..+1.75 s, surf 0/0/0/0 => **mean |ax| 0.267 g, spread 0.013** (0.276/0.262/0.264).

But in the SAME window the port's log-derived lateral g is ~0.66 g: the shared map's localAccel is the port's
ESTIMATE (a local-velocity difference over 0.15-0.4 s, rfmap.c), while the original's plugin writes the
game's own localAccel. So even with the same column name the two sides are not the same quantity:
port 0.267 g (estimate) vs original 0.976 g (game value), at different speeds anyway.

The row's honest statement: the port corner arm has two internal readings (log heading-rate 0.661 g,
map estimate 0.267 g) and the original has one (game localAccel 0.976 g); no cross-engine grip verdict
is possible from these. Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/g002/port_mapax_n{1,2,3}.{csv,stdout}`.

## Entry-speed extension (run port_e70_1)

`cornerdrive=100,70,0.6,0.35,2`: entry 70.8 km/h at t 13.38, corner held to 15.20 (the 3 m guard). Window [14.13, 15.13]:

| entry | log lat g (n) | map abs(ax) (n) | surf |
|---:|---:|---:|---|
| 50 km/h | 0.661 g (n=3 mean) | 0.267 g (n=3 mean) | clean |
| 70 km/h | 0.964 g (5) | 0.742 g (20) | clean |

The map estimate (a local-velocity difference) is much closer to the heading-rate lateral g at higher speed - its bias is speed-dependent, which is another reason not to compare the map column across engines without care.
