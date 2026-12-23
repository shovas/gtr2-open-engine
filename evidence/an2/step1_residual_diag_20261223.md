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
