# cornering original arm: first attempts (2026-12-21)

The original-side corner maneuver (am_diff `--mode corner`, GT3-RS, 4Imol). The key-hold sequence
was reworked this session (`e601c59`): A held THROUGH the steer, timings by env
(ORIG_CORNER_GAP, ORIG_CORNER_ACC, ORIG_CORNER_HOLD).

| run | result | evidence |
|---|---|---|
| 110 | FAILED engine ensure: never in the cockpit | all screenshots byte-identical (view1..10, pre, probe: md5 e5ee...); the image shows the RACE MONITOR page, GRID tab, race clock running 0:18, RACE button; the DRIVE click started the race but the cockpit never appeared in 60 s (delay1/2 identical) |
| 111 | maneuver executed | dash found in view 2; A 12 s, Left from +10 s for 4 s, brake 1.5 s; circle fit r=26.84 m resid=2.194 vbar=45.4 km/h a_lat=5.934 m/s2 (0.605 g) valid=NO (speed gate) |
| 112 | maneuver executed | A 16 s, Left from +14 s for 4 s; circle fit over a 10.6 s window r=1616 m a_lat=0.012 g vbar=50.1 km/h valid=NO (the auto-onset picked a mostly straight window) |

## Findings

- The engine ensure is not the blocker any more (F0 found the dash in view 2 on 111 and 112).
  Run 110's failure was navigation: the monitor page stayed after the DRIVE click (the same
  static-window family as F0's flake, with the race clock running).
- The key-hold corner itself works; the validity gate fails on speed (~45-50 km/h mean) and on
  the onset detection (112's window is 10.6 s long, i.e. the auto-onset did not lock to the steer).
- The port arm is the valid side so far: `t_cornering_port_result.md` (0.729 g mean over the last 1 s,
  n=3, surf-clean).

## Next

Calibrate the original arm's onset (anchor to the recorded steer key event, not a gap heuristic)
and entry speed before calling any original corner number. Do not compare 0.605 g with the port's
0.729 g: the original windows are invalid by their own gate.

Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/g002_orig_corner_smoke{,2,3}.stdout`.

## Update: run113 (calibration, ORIG_CORNER_GAP=5 ORIG_CORNER_ACC=9)

| run | result | telemetry |
|---|---|---|
| 113 | maneuver executed, valid=NO | steer begins at 114.0 km/h (et 81.52), surf 0/0/0/0; steer ramps to -1.000 (full lock, the key is binary); speed rises to ~128 km/h during the hold (A still held); circle fit n=21 r=64.33 m resid=0.297 vbar=128.8 km/h a_lat=2.03 g |

Why it still cannot be called a grip number:
- The original's steer key is **full lock** (steer -1.000), not a 0.35 angle: the held-steer quantity differs by construction (cornering anticipated this as the steering-model answer, not a grip answer).
- A held gives a **rising-speed spiral** (114 -> 128 km/h), so v²/r overstates lateral g; the previous runs (111/112) were worse (steer at ~175 km/h, already off-track).
- Matching the port's condition needs a constant-speed technique on the original (pulsed throttle, since a key is binary) and a parser gate for the cornering maneuver (the current gate expects ~60 km/h from the old release-then-steer design).

The port arm remains the only valid corner datum: 0.729 g (n=3, last-1-s mean, surf-clean).
