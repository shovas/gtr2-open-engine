# Arm 1A residual diagnosis after SLIP_MIN_SPEED=8.0 (2026-12-23)

Follow-up to `evidence/an2/gtr2_mode_slip_min_speed_20261223.md`. After the unified
`g_gtr2_mode` patch (`120546f`), the 30-40 km/h slip gap shrank from -5.15 deg to -3.92..-3.95
deg but did not close (original -2.20..-2.40 deg; R still 9.19-9.27 m vs 8.64-8.86 m).

## 1. Low-speed speed-matched pair (new port after fix vs original)

New port `lowg_v27b` (same maneuver as `lowg_noaid1_v27`: `cornerdrive=4,20,0.0,1.0,1.5,2,1,0.15,6.5`,
aids off, dry full lock right, Imola point 4). Telem:
`/tmp/open-gtr2/evidence/an2/lowg_v27b/telem.csv`. Original `orig241` reference:
`/tmp/open-gtr2/evidence/am_diff/original/run241/telem.csv`.

| run | window | n | v mean | slip | R (Kasa) | path_g/ax | latF/loadF | latR/loadR |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| orig241 | 24-28 km/h | 11 | 25.84 | -4.044° | 9.097 m | 0.578g / -0.564g | -0.601 | -0.543 |
| new lowg_v27b | 24-28 km/h | 11 | 26.06 | -5.121° | 8.920 m | 0.599g / -0.583g | -0.583 | -0.541 |
| orig241 | 26-30 km/h | 10 | 27.90 | -3.743° | 8.919 m | 0.687g / -0.666g | -0.685 | -0.651 |
| new lowg_v27b | 26-30 km/h | 5 | 27.17 | -4.900° | 9.074 m | 0.640g / -0.640g | -0.650 | -0.574 |

Read: after the MinSpeed fix, at 24-28 km/h the **radius and axle lateral-force ratios now match**
(port R 8.92 vs orig 9.10 m, -2%; latR/loadR -0.541 vs -0.543), yet reported body slip still
differs by 1.08 deg (port more negative). At 26-30 the difference is 1.14 deg. The same
remaining ~1.0-1.1 deg slip offset appears at 30-40 km/h (new cm46b/c -3.92..-3.95 vs orig243
-2.40), alongside a smaller residual radius/force gap (cm46b/c R 9.19-9.27 vs orig 8.64-8.86,
latR/loadR -0.87 vs -1.02).

### Reference-point math (candidate explanation, NOT confirmed)

At steady state with matched R/v and matched rear lateral force/load, the CG body slip must match
(β = b/R - α_r, same rear curve). The remaining 1.08 deg at 24-28 is quantitatively what a
fore-aft velocity reference-point offset gives: `atan(omega * d / v)` with `omega = v/R = 0.81
rad/s`, `v = 7.24 m/s`, `d ~ 0.17 m` -> 1.08 deg. At 26-30: `omega=0.83`, `v=7.55`, `d~0.17` ->
1.06 deg (observed 1.14). This suggests original GTR2's shared `localVel` (and `slip_deg` derived
from it) is exported at a point ~0.17 m ahead of the CG (roughly the chassis/model origin), while
the port exports CG velocity (`phys_body`'s `v`) and (since `120546f`) CG position.

Attempted experimental change: export `localVel` at the chassis origin with
`v_origin = v + omega x (p - cg)` (using `phys_probe` `local_rot` reconstructed world). On
`lowg_v27c` this moved slip in the **wrong direction**: 24-28 km/h slip -6.628 (vs -5.121 at CG;
observed `+cross` delta -1.51 deg), i.e. the port's current `p - cg` vector puts the origin on the
opposite side from the offset needed to match original, or a sign/convention detail in the
omega reconstruction is wrong. That edit was discarded (not committed). Need to identify the actual
GTR2 exported point (or verify the body axis/angular velocity convention) before changing
`rfmap.c` again.

## 2. Higher-speed matched coast pair (>13 m/s) — NOT USABLE

Port `cm50h` (50 km/h entry, throttle 0, full lock right, ramp 0.15, Imola point 4, aids off):
`/tmp/open-gtr2/evidence/an2/cm50h/telem.csv`. Full-lock dry window 47-52 km/h (14.2-13.1 m/s,
above the old 13 m/s floor): n=6, v=49.27 km/h, slip +0.047 deg, R=14.81 m, path_g=1.289g, ax
-1.338g, latR/loadR -1.267; 44-47 km/h: slip -0.08 deg, latR/loadR -1.305; 42-45 km/h: slip
-0.65 deg. Port stays dry, forces high, no chatter.

Original `orig248` (same maneuver via am_diff: `ORIG_AIDS_OFF=1 ORIG_KEYBOARD_STEER=0.15
ORIG_CORNER_KMH=50 ORIG_CORNER_HOLD=2 ORIG_CORNER_COAST=1 ORIG_CORNER_KEY=right ... --start 248`,
exit 0, steered at 52.8 km/h): telem
`/tmp/open-gtr2/evidence/am_diff/original/run248/telem.csv`. The original left the dry surface
immediately (first full-lock rows already `surf 2020/2220`, then 2222), with no dry full-lock
window. `am_diff` corner parse reported `valid=NO`, `r=13.34`, `vbar=37.9`. So this does NOT
separate high-speed behaviour; full-lock coast at 50 km/h is too aggressive for the original's
grid line on Imola. Also note the original's telem timestamps are irregular (0.01-0.13 s) and
position/time derivatives must use unique rows and path geometry, not raw et differences.

## 3. Body-travel consistency check (CG pos export from 120546f)

Using unique rows and mid-interval yaw (`bearing = atan2(-dx, dz)` after the map's x/z mapping):
- orig243: travel-yaw vs slip mean |diff| = 0.26 deg (n=17); orig241 0.62 deg (n=20).
- old cm46 (pos origin, localVel CG): 3.63 deg (n=14) — inconsistent.
- new lowg_v27b (pos CG, localVel CG): 0.75 deg (n=22) — consistent like original.
This confirms `120546f` fixed the inconsistency for the port's own CG convention; whether original
uses origin or CG remains the open question from §1.

## Conclusion / next

- `SLIP_MIN_SPEED=8.0` + `g_gtr2_mode` is correct and stays; it closes the low-speed radius and
  force gap (24-28 km/h now matches orig241) and removes rear anchor chatter.
- The residual ~1.1 deg slip offset at 24-30 km/h is strongly consistent with a fore-aft
  telemetry reference-point difference (~0.17 m) rather than tyre slip physics; the naive origin
  export test failed in sign/magnitude so do NOT land a guess. Next: determine the GTR2 shared
  map `localVel` point (e.g. compare original `localVel` against path-derived velocity from its
  `pos` at high/low speed, or check the physics body origin/CG relation in GTR2 docs/RE) and
  confirm whether original `pos` is origin or CG.
- Radius/force gap at 30-44 km/h remains smaller after the fix (port R +3.8-6.4% vs +5.8-7.8%
  before; latR/loadR -0.87 vs -1.02). A separate engine difference (steering angle/rack or tyre)
  may account for this; high-speed matched comparison still needed on a wider/straighter section.

## Resolution (2026-12-23): reference-point fit + vel-point pos export fix

Method: for steady full-lock dry samples, mismatch = (pos-displacement heading - mid yaw) - slip_mid
(degrees), fit mismatch(rad) = C * yawrate_telem(rad/s)/v(m/s) through the origin. C is the effective
longitudinal offset (m) between the exported `pos` point and the exported `localVel` point
(positive C = mismatch sign of the old port origin export). Unique rows, dt<=0.25 s, |slip|<20°.

| run | n | v (m/s) | yawrate | mismatch mean | fit C (m) |
|---|---:|---:|---:|---:|---:|
| orig241 lowg | 19 | 7.55 | -0.819 | -0.158° | +0.015 |
| orig242 Arm1A | 13 | 9.52 | -1.261 | -0.190° | +0.017 |
| orig243 Arm1A | 12 | 9.68 | -1.323 | -0.172° | +0.022 |
| orig255 flick slow | 13 | 15.55 | +0.907 | -0.011° | -0.008 |
| orig256 flick slow | 14 | 15.50 | +0.914 | +0.087° | +0.029 |
| port lowgpair1 OLD (pos=origin) | 23 | 5.42 | -0.561 | -1.093° | +0.184 |
| port lowg_v27 OLD | 15 | 7.21 | -0.764 | -1.065° | +0.176 |
| port cm46 OLD | 13 | 9.46 | -0.998 | -1.195° | +0.197 |
| port lowg_v27b POST (pos=bm) | 21 | 6.71 | -0.705 | +0.512° | -0.086 |
| port cm46b POST | 16 | 9.05 | -0.948 | +0.275° | -0.047 |
| port cm46c POST | 17 | 9.07 | -0.947 | +0.417° | -0.070 |
| port lowg_v27d FIX (pos=vel pt) | 19 | 9.05* | - | -0.025° | +0.004 |
| port cm46d FIX | 17 | 9.05* | - | +0.006° | -0.002 |

(*v column from the fit window; slip/R unchanged vs POST: lowg slip -5.26 in this window, R 9.30;
cm46d slip -4.08, R 9.18.)

Read:
- **Original exports pos and localVel at the same point** (C = 0.00-0.03 m across five runs).
- Port OLD (origin pos, CG vel) C = +0.18..0.20 m — the known split. Port POST (bm pos) still had
  C = -0.05..-0.09 m because `phys_cg_world` substitutes the multibody body CG (bm) for the
  velocity point (pl_cg). Fix: `phys_vel_point_world()` (physics_ai_caps.c/h, physrp regenerated)
  returns the vel point itself; rfmap now exports pos there. FIX runs give C = +0.004/-0.002 m,
  mean mismatch ~0.00°, slip/R unchanged — port is now self-consistent like the original.
- **Low-speed slip gap is telemetry convention, not physics:** at matched 24-28 km/h (yr/v=-0.112),
  orig243-style point offset needed for the +1.08° orig-minus-port slip diff is C=-0.168 m — opposite
  in sign and equal in magnitude to the port-old origin offset (+0.18 m): the original's exported
  point sits ~0.17 m from the port's velocity point on the opposite side from the model origin.
  Forces/radius already matched there, confirming no tyre-physics difference at low speed.
- **Arm1A residual remains physics:** the point offset predicts +1.0..+1.3° of the observed +1.55°
  slip diff (orig243 -2.40 vs port -3.95 at yr/v~-0.14..-0.10); the remaining ~0.3-0.5° slip and the
  +4-6% radius / latR-loadR gap (9.18-9.23 m vs 8.64-8.86 m; -0.87 vs -1.02) are genuine dynamics
  differences (steering/rack or tyre), still open. Optionally, localVel could be exported at the
  fitted original point offset (-0.17 m longitudinal from pl_cg) to match slip convention exactly;
  not done (physical identity of that point unknown — would be a fitted fudge).

## Arm1A physics attribution (2026-12-23): steering-angle delivery, not tyres

Per-wheel slip angles inverted from telem forces with the Medium compound (index 1) model from
`Dunlop_NGT.tyr` (load_cubic, LatPeak peak_at, lateral curve linear-inverse, phi from tread temp;
camber thrust and longitudinal blend neglected — both engines processed identically, errors mostly
cancel in alphaF-alphaR). Bicycle identity calibrated on the port (`delta = atan(L/R) - (aF-aR)`
fits L=2.346/2.354 m on cm46e/lowg_v27e vs logged wheel angles 14.04°).

| run | R (m) | alphaF | alphaR | aF-aR | implied delta (L=2.35) |
|---|---:|---:|---:|---:|---:|
| orig243 Arm1A | 8.894 | 2.69° (fh .68) | 2.47° (fh .67) | +0.22° | **14.59°** |
| orig242 Arm1A (fast entry) | 8.648 | 2.69° | 2.73° | -0.04° | 15.26° (outlier) |
| port cm46e Arm1A | 9.201 | 2.36° (fh .62) | 2.10° (fh .60) | +0.26° | 14.08° (log 14.04°) |
| orig241 lowg 24-28 | 9.097 | 1.18° (fh .35) | 1.16° (fh .34) | +0.02° | **14.47°** |
| port lowg_v27e | 9.367 | 1.24° (fh .33) | 1.18° (fh .35) | +0.07° | 14.01° (log 14.04°) |

Read:
- **Tyre force->slip relation matches.** At matched fh (lowg, fh~0.34) alphas agree within ~0.1°;
  at Arm1A the original simply runs at higher fh (.68 vs .62) on the same curve.
- **Steering angle differs:** implied original full-lock delta ~14.5-14.6° vs port logged 14.04°.
  Intended angle with this profile (SteerLock=15°, Steer Ratio Speed=0 => lock=15° at all speeds;
  Speed Sensitive Steering=0.10 => phi~0.995 at 9.5 m/s) is 14.92°. Port rack/linkage delivers
  94% of intended; original implied ~97-98%. The radius gap ratio (9.20/8.89=1.035) equals the
  delta-denominator ratio (14.59/14.08=1.036) — fully accounted by steering.
- Candidate fix (not applied): `mb_rack_gains` calibration in `game/physics_mb_setup.c` (spec 9.1
  G = |sin L_max| (u x r)_x) and/or the exact tie-rod geometry in `mb_rack` under-delivers by ~4%
  at full lock on this car. Needs planner care: same code serves RF1, and implied-delta uncertainty
  is ~±0.3° (orig242 outlier 15.26° shows transient/inversion sensitivity). A +4% gain change would
  move port delta 14.04 -> ~14.6° and R 9.20 -> ~8.9 m at Arm1A.
- Instrumentation note: `PhysProbe.wheel_slip` (slip_sin) is zero below MinSpeed by construction
  (|pv| is slip-point speed, ~0 rolling) — not usable for alpha instrumentation here; a temporary
  cornerdrive `wslip` log field was tried on cm46e/lowg_v27e and reverted.
  Telem: `/tmp/open-gtr2/evidence/an2/cm46e/`, `lowg_v27e/`.

## Rack-gain trial (2026-12-23): GTR2-only x1.03 kept

Geometry diag (temporary load_note, reverted): G=0.06681 both sides, A=0.17098, B=+-0.02642
(B/A=+-0.155), lmax=0.4014 rad (23°). Exact-geometry solve vs logged wheel angles is consistent
with a ~4% delivery shortfall at full lock; logged angles print at 0.01 rad resolution.

Trial (GTR2 mode only in `mb_rack_gains`): x1.04 first — Arm1A R 8.822 (orig243 8.894) but lowg
overshot (R 8.811 vs orig241 9.097; delta implied 14.78 vs 14.46). Recalibrated to x1.03:
- Arm1A (`cm46g`, 30-40 km/h): R=8.898 m vs orig243 8.894 m; delta implied 14.56° vs 14.58°;
  log wheel 0.24/0.26 rad. Pre-fix: R 9.201 m, delta 14.06°.
- Lowg (`lowg_v27g`, 24-28 km/h): R=8.738 m vs orig241 9.097 m (transient window variance is
  ±0.4 m between repeats); latF/loadF -0.583 vs orig -0.601, latR/loadR -0.556 vs -0.543 (both
  within ~3% of original, vs pre-fix latF/loadF -0.546).
- Remaining Arm1A force gap (latTot/loadTot -0.947 vs orig -1.045) tracks the window speed
  difference (port v=9.27 vs orig 9.68 m/s; v²/R ratio 0.916 ≈ force ratio 0.906) — entry-history
  speed, not a further gain error.

Decision: keep x1.03 in GTR2 mode (`game/physics_mb_setup.c`). RF1 paths unchanged by construction
(`g_gtr2_mode=0` on the RF1 root); RF1 quick smoke PASS (`toban_form06`, crash_per_km=0.00).
Telem: `/tmp/open-gtr2/evidence/an2/cm46f|cm46g|lowg_v27f|lowg_v27g/`, diag `rackdiag/`.
