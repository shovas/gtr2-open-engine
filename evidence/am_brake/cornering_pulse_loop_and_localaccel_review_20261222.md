# Review 2026-12-22: cornering — the "oscillating keyboard steering" is the harness pulse loop; and the port's `localAccel` is missing the rotation term

Author: reviewer, read-only analysis of the implementation's evidence and raw CSVs at `b68c69e`
(implementation commits `68e5648`..`b0dcdba` for cornering). Sources: `scripts/am_diff.sh:1255-1275` (at `b68c69e`),
`git show 6c76d23 -- scripts/am_diff.sh`, `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/original/run162/telem.csv`
(and 160, 163), `docs/specs/spec_reglages.md` §4.1-4.2, `game/rfmap.c:126-160`,
`evidence/am_brake/t_cornering_accel_metric_both_arms.md`, `t_cornering_original_result.md`,
`evidence/ao2/rfmap_localaccel_dt0_fix_20261221.md`.

## 1. The oscillator is the harness, not the game's keyboard steering

`scripts/am_diff.sh:1265-1270` **still pulses the steer key** every 0.1 s on / 0.1 s off. It was
introduced by `6c76d23` (2026-12-21 15:57, the pulsed-steer experiment) and never restored. Every
original corner run since then — **140-142** (pulsed steer), **160-165** (`Keyboard Steering` 0.02 /
0.10 / 0.15 and `Steering Help=0`), **180-182** (the accelerometer arm) and the low-speed probes —
was driven by that pulse loop, not by a held key:

```
      for _k in $(seq 1 "$(awk -v h="$ORIG_CORNER_HOLD" 'BEGIN{printf "%d", h/0.2}')"); do
        orig_down comma; sleep 0.1
        orig_up comma; sleep 0.1
      done
```

Raw confirmation: run162 (`Keyboard Steering=0.15`) has `steer` bouncing every ~0.1 s from the very
first samples — −0.097, −0.146, −0.007, −0.191, −0.052, −0.191, −0.142, −0.146, −0.191, … (80.95-82.5 s);
run160 (`0.02`) bounces 0 ↔ −0.035; run163 likewise. That is exactly the linear-ramp law
(`docs/specs/spec_reglages.md` §4.1: while a key is held `u += 10·K·dt`; K=0.15 → +0.15 per 0.1 s
on-phase) chopped by the 0.1/0.1 s duty cycle: the observed "max held" values 0.04 / 0.21 / 0.35 are
the **pulse envelope** (average of the on/off ramp), not the game's held lock; the "oscillation"
is the duty cycle, not a "keyboard steering model" property; and the `Steering Help=0` edit was
unnecessary. The six accelerometer values (0.740 / 1.188 / 0.951 / 0.987 g; spread 0.448 g)
sample that varying envelope — the spread tracks the pulse's random phase relative to the
key events, not an intrinsic instability. **The conclusion "a tight original number needs a
deterministic steering source" is not established.**

X11 auto-repeat is not the cause: on Xvfb the server does emit auto-repeat Press/Release pairs
for `xdotool keydown` (verified: 40 events in a 1.4 s hold, delay 660 ms, 25 Hz; `xset r off` does
not disable it on Xvfb), but the pre-`6c76d23` continuous-hold runs 116-119 kept `steer = -1.000`
steady for 4 s, so the repeated releases do not reach the game's input.

**Fix (harness only):** restore the continuous hold — `orig_down comma; sleep "$ORIG_CORNER_HOLD";
orig_up comma` — and keep the pulse only under an explicit env flag (e.g. `ORIG_CORNER_PULSE=1`).
Verify on one run with `ORIG_KEYBOARD_STEER=0.15 ORIG_STEERING_HELP=default`: `steer` should rise
monotonically to −1.000 in ≈0.67 s and stay there.

**Direct confirmation of the continuous-hold ramp (run116, before `6c76d23`, default `Keyboard
Steering` 0.2):** the raw CSV `steer` is a clean linear ramp at 2.0/s = `10·0.2` — dt 0.000:
−0.060, +0.055: −0.185, +0.115: −0.305, +0.175: −0.425, +0.293: −0.610, +0.385: −0.790, +0.444:
−0.915, +0.499: −1.000 — then it holds exactly −1.000 for the rest of the 4 s hold. So the CSV
`steer` column is the post-ramp command `u` obeying `spec_reglages` §4.1, the linear ramp is
monotone and stable when the key is held, and the oscillation in runs 160-165/180-182 is the
0.1/0.1 s pulse loop alone.

## 2. After the fix: the linear ramp cannot *hold* a partial lock — match the ramp on the port

`spec_reglages` §4.1: a held steer key ramps `u` linearly at `10·K`/s to ±1 (0→1 in 1/(10·K) s:
K=0.15 → 0.67 s; 0.10 → 1.0 s; 0.05 → 2.0 s; default 0.20 → 0.5 s); on release `u` returns toward 0
at `10·K` (4× faster across the zero side). So the original passes **through** every intermediate
lock but never rests at one.

Matched design (recommended):
1. Give `cornerdrive` a **steer-ramp** option (or a new argument): in the corner phase command
   `in->steer = sign * min(1, 10·K·t)` from 0 with the same `K` as the original's `Keyboard Steering`
   setting (the port's input is the command `u` before the car's lock/sensitivity, as in the game).
2. Run the original with `ORIG_KEYBOARD_STEER=K` and the **continuous** hold; same track point,
   same entry speed, same `K`, same hold. Pre-register `K`, the entry speed and the DRY window
   (e.g. entry 60-70 km/h, K=0.05-0.10 → 0.35 steer at 0.35-0.7 s, full lock at 1-2 s; the port's
   50 km/h/0.35 point is a 0.729 g arc, the 70 km/h/0.35 point 0.964 g).
3. Compare the two 20 Hz shared-map CSVs sample-by-sample over the DRY window (all four wheels
   `surf == 0`): steer, speed, lateral g from the **same column** (`ax`, see §3) and, cross-check,
   from heading rate `v·dψ/dt` computed identically from x,z on both sides. Record the port
   `telem.csv` on the corner runs (`rfmap` + `telemread`; `measure_n*/` had none).
4. Alternative still open: the game's `Speed Sensitive Steering` knob, same value in both profiles
   (`φ(100 km/h) 0.96` at the current 0.1 → `0.62` at 1.0), which scales full lock down
   symmetrically if a steady moderate lock is preferred.

## 3. The port's `localAccel` differs from the original's because it cancels the rotation term

`game/rfmap.c:126-160` `rfmap_accel_step()` stores the **local** velocity `lv = Rᵀ v` every frame and
returns `acc = (lv_now − lv_old)/dt` over the 0.15-0.4 s ring. In a steady turn the body-frame
velocity components are constant (speed and slip angle constant), so this difference is

    d(lv)/dt = Rᵀ dv/dt − ω × lv

the body acceleration **minus the centripetal term** — i.e. it reads only the build-up of speed/slip.
That is why (after the dt==0 ring fix) the port's map `|ax|` read **0.267 g** where the port's own
heading-rate lateral g is **0.661 g** at 50 km/h (the arc building up), 0.742 vs 0.964 at 70 km/h
(less steady), and 1.507 vs 1.172 at 70 km/h + 0.5 steer (sliding transient). It is not
measurement noise — it is the wrong derivative. The original's plugin writes the game's own
`mLocalAccel`, the true body-frame acceleration (it reads the corner's lateral g: 0.74-1.24 g).

**Fix:** differentiate world velocity and project on the current car axes — keep world `v` in the
ring (the `phys_body(p, r, v)` vector `rfmap.c` already has) and compute
`acc_local[k] = dot(R_now[:,k], (v_now − v_old)/wdt)` (equivalently
`(lv_now − R_nowᵀ R_old lv_old)/wdt`). In the horizontal plane this equals `v·ψ̇ + dv/dt`; then
the port's `ax` is the same physical quantity the original's `ax` is, the accelerometer becomes a
valid common metric for cornering, and the port's shared-map reader (the plugin's `mLocalAccel` field)
matches the original for any consumer.
Verification: after the fix the port's steady 50 km/h corner should read `|ax| ≈ 0.66 g` (not
0.267), close to the `cornerdrive` log's `v·dψ/dt`.
