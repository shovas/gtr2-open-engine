# AM2 endpoint/tail audit — existing T24 neutral-coast traces

**Status: complete, offline-only.** This audit reproduces the registered sample-based
165→145 km/h windows in T24's six accepted traces, inspects their terminal rows and
reports endpoint interpolation only as sensitivity. It does not change T24's metric,
analyzer, physics, or the historical interpretation. In particular, it does not upgrade
T24's drivetrain attribution: the T24 port captures predate a material shared-map
acceleration change, so the historical `ay` quality gate is not semantically validated
for those port captures by later evidence.

## Scope, budget and evidence

Inputs were the six existing T24 files: port runs 4/5/8 and original runs 29/30/32.
The accepted raw captures were made for T24 on 2026-12-18. No game, build, conversion,
or test was run. The existing analyzer was rerun once over the six files:

```sh
scripts/am_diff.sh --analyze-coast \
  ../open-gtr2-evidence/am2_endpoint_tail_audit_20261229/raw/port/run4_telem.csv \
  ../open-gtr2-evidence/am2_endpoint_tail_audit_20261229/raw/port/run5_telem.csv \
  ../open-gtr2-evidence/am2_endpoint_tail_audit_20261229/raw/port/run8_telem.csv \
  ../open-gtr2-evidence/am2_endpoint_tail_audit_20261229/raw/original/run29_telem.csv \
  ../open-gtr2-evidence/am2_endpoint_tail_audit_20261229/raw/original/run30_telem.csv \
  ../open-gtr2-evidence/am2_endpoint_tail_audit_20261229/raw/original/run32_telem.csv
```

The copied raw inputs and three existing axis-support traces are retained outside the
repository at `../open-gtr2-evidence/am2_endpoint_tail_audit_20261229/`. Its
`SHA256SUMS` manifest verifies all nine CSVs. The six T24 hashes are:

| trace | SHA-256 |
|---|---|
| port 4 | `ef8664b5c3c053b37b62fdac210416088e55adb42788490e3ef830d1b8ef54a7` |
| port 5 | `d2447a051ef6093cf0f0e6430d572095e6476b4d36bb849718da06855d968471` |
| port 8 | `2fe890454e454f1a517a10fc1891cf50aa2f64b467565ff5e9a4382c719e3d3b` |
| original 29 | `b8e5fa2e3afaf84e9488ddafac3f6d0dee41cbfc300ee57df4e2157cbec5755d` |
| original 30 | `9f059d4fc49a36bf1edd520ad3729f848a8120fa836706ef2e1c53da5ec85199` |
| original 32 | `00cce20db9549c0ca70a613d787f40b800c9e6e52f6792efd800dd0542afb105` |

The sample-window selection and gate rules below are from the checked-in
`scripts/am_diff.sh` analyzer, not the separate `tools/am_brake_parse.py` utility.
Speed is CSV m/s × 3.6. The analyzer starts at the first qualifying gear-0/throttle-off
sample crossing down through 165 km/h (with a documented first-in-band fallback), ends
at the first sample at or below 145, drops consecutive duplicate-ET rows inside the
window, and fits speed against ET. It rejects time reversals and applies gear, throttle,
monotonicity, R² ≥ .99, span ≥ 15 km/h, start/end sanity, `ay` ≤ .6 g, and maximum
interval deceleration ≤ 15 km/h/s. For the last gate it excludes both the final
lo-crossing interval and intervals shorter than 40 ms. Duplicate ETs are counted, not a
rejection by themselves.

## Reproduced analyzer windows

The row numbers are one-based data rows after the header. “Samples” is the retained
window after duplicate-ET removal. The reproduced output said `valid=1 reason=ok` on all
six files.

| side / run | rows in window | samples / duplicates | sample ET endpoints | sample duration (s) | v0 → v1 (km/h) | decel fit (km/h/s) | R² | historical `ay` max (g) | gated max interval (km/h/s) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| port 4 | 427–493 | 67 / 0 | 22.483–25.783 | 3.300 | 164.77 → 144.22 | 5.757 | .9984 | .551 | 9.13 |
| port 5 | 423–490 | 68 / 0 | 22.450–25.783 | 3.333 | 164.95 → 144.22 | 5.762 | .9984 | .581 | 8.60 |
| port 8 | 427–493 | 67 / 0 | 22.483–25.783 | 3.300 | 164.74 → 144.22 | 5.759 | .9984 | .576 | 8.64 |
| original 29 | 468–534 | 43 / 24 | 96.953–100.310 | 3.357 | 164.84 → 144.90 | 6.102 | .9993 | .272 | 9.43 |
| original 30 | 471–537 | 65 / 2 | 97.448–100.743 | 3.295 | 164.99 → 144.65 | 6.166 | .9995 | .271 | 10.54 |
| original 32 | 468–533 | 65 / 1 | 97.301–100.558 | 3.257 | 164.84 → 144.90 | 6.117 | .9993 | .260 | 7.67 |

All six selected window rows kept gear 0 and throttle ≤ .02; brake was also 0 in the
terminal rows. All six speed fits are monotone and meet their reproduced gates. Runs 8,
29, 30 and 32 have duplicate timestamps in the selected window; the analyzer drops the
later consecutive row(s) and still keeps at least 43 samples. This matches the saved
T24 metric (port mean 3.311 s, original mean 3.303 s, point delta +0.24%).

## Endpoint and last-second inspection

The following lists the adjacent samples bracketing 165 and 145 km/h. Linear crossing
times are diagnostics calculated between each pair; they are not substituted for the
pre-registered first-sample duration.

| side / run | 165 bracket: ET (s), km/h | 145 bracket: ET (s), km/h | final interval dt (s), km/h transition | final-interval rate (km/h/s) | 1 s tail rows | terminal gear/thr/brk |
|---|---|---|---:|---:|---:|---|
| port 4 | 22.417–22.483, 165.13–164.77 | 25.750–25.783, 146.23–144.22 | .033 | 146.23→144.22 | 21 | 0 / 0 / 0 |
| port 5 | 22.367–22.450, 165.60–164.95 | 25.750–25.783, 146.27–144.22 | .033 | 146.27→144.22 | 21 | 0 / 0 / 0 |
| port 8 | 22.400–22.483, 165.20–164.74 | 25.717–25.783, 146.38–144.22 | .066 | 146.38→144.22 | 20 | 0 / 0 / 0 |
| original 29 | 96.893–96.953, 165.31–164.84 | 100.195–100.310, 145.30–144.90 | .115 | 145.30→144.90 | 14 | 0 / 0 / 0 |
| original 30 | 97.410–97.448, 165.20–164.99 | 100.681–100.743, 145.01–144.65 | .062 | 145.01→144.65 | 19 | 0 / 0 / 0 |
| original 32 | 97.270–97.301, 165.06–164.84 | 100.534–100.558, 145.08–144.90 | .024 | 145.08→144.90 | 21 | 0 / 0 / 0 |

Position and acceleration values over the final one-second tail are summarized as
min..max in the channels' recorded units (position as the CSV's world coordinates,
acceleration in m/s²):

| side / run | x | y | z | ax | ay | az |
|---|---:|---:|---:|---:|---:|---:|
| port 4 | -219.19..-177.89 | -23.97..-23.70 | -320.08..-319.91 | -.90..4.39 | -5.40..3.07 | -3.03..-1.38 |
| port 5 | -219.18..-177.86 | -23.97..-23.70 | -320.09..-319.92 | -.94..4.41 | -5.70..3.03 | -3.04..-1.41 |
| port 8 | -219.07..-178.47 | -23.97..-23.70 | -320.07..-319.91 | -.85..4.31 | -5.65..2.07 | -3.00..-1.38 |
| original 29 | 2.71..39.19 | -24.94..-24.75 | -329.91..-325.33 | -.09...04 | -.22...21 | 1.58..1.69 |
| original 30 | .74..40.38 | -24.95..-24.73 | -330.21..-325.26 | -.09...04 | -.21...22 | 1.57..1.66 |
| original 32 | 7.03..46.93 | -24.98..-24.77 | -330.91..-325.91 | -.09...04 | -.36...21 | 1.58..1.72 |

The final interval's large port rates (61.09, 62.18 and 32.73 km/h/s) are excluded by
the analyzer because they are the terminal crossing interval; for runs 4/5 they are
also under 40 ms. Original run 29's all-interval maximum 24.75 km/h/s is on a short
interval and excluded by the 40 ms rule. The accepted nonterminal, ≥40 ms maxima are
9.13, 8.60, 8.64, 9.43, 10.54 and 7.67 km/h/s, all below 15. Run 32's final 24 ms
interval is both terminal and under 40 ms. Thus the anomaly does not enter the recorded
deceleration gate, and no additional impact/contact is evidenced by that gate or these
rows. The pre-registered endpoint remains sample-selected; this inspection does not
authorize changing its rule.

### Timing sensitivity only

For a sensitivity calculation, each threshold crossing was linearly interpolated between
its bracketing samples. Using both 165 and 145 crossings yields per-run durations:
port 3.328967/3.326540/3.322865 s (mean 3.326124), original
3.347960/3.236489/3.266056 s (mean 3.283501), point delta +1.30%. Replacing only each
145 endpoint while retaining the analyzer's sampled 165 start yields means 3.294534 s
port and 3.268668 s original, point delta +0.79%. These alternatives are method
sensitivity, not new preregistered results, confidence intervals, equivalence, or a
substitute for T24's +0.24% sample metric. They do not reverse the numerical direction
or establish a new physics conclusion. The original per-run spread remains material.

## Channel semantics and conclusion boundary

The shared-map header (`game/rf_shared.h`) names `localAccel` as a vector but does not
by itself establish the channel axes. `tools/telemread.c` writes those three fields as
CSV `ax,ay,az`; it is a reader, not an axis transform. The existing later axis evidence
is separate: the 2026-12-22 straight-pull evidence records longitudinal response in
`az` with near-zero `ax/ay`; the turn comparison and `memory/shared-map-accel.md`
record `x` as lateral and the original map's lateral turn response. Those checks do not
retroactively validate the port acceleration channels in the Dec. 18 T24 files.

At the T24 capture revision (`427ae76`, Dec. 18), `game/rfmap.c` computed port
`localVel` with the old rotation indexing (`r[0],r[3],r[6]` for the first component)
and differentiated that local velocity over an older 0.15–0.4 s ring sample. The
Dec. 22 `677c77d` changed local velocity to the current `R^T v` transform and changed
acceleration to world-velocity differentiation projected onto current axes; `bb9adfb`
then changed the estimate to a 0.10 s least-squares slope. The later axis/window evidence
describes the revised implementation, not these earlier T24 samples. Therefore T24's
historical port `ay≤0.6g` gate is reproduced as a historical analyzer calculation but
cannot be treated here as a confirmed same-axis lateral or cross-engine semantic gate.
The original-side channels and current port schema have supporting existing axis checks,
but a fresh matched capture would be required to compare the old T24 acceleration
values to current semantics. No fresh capture is authorized or needed for this audit.

**Result:** all six sample windows and the analyzer's duplicate/terminal-interval rules
reproduce; endpoint interpolation moves the descriptive point delta from +0.24% to
about +0.8% (end-only) or +1.3% (both crossings), without replacing the preregistered
metric. This is a sensitivity finding, not stronger evidence for T24's reported
drivetrain attribution. The acceleration-method/version caveat reduces confidence in
the old port `ay` gate; it does not demonstrate that the timing data are contaminated,
and it cannot be settled with the six straight coast traces alone. Keep T24's recorded
numbers and historical outcome unchanged, with the caveat visible; do not modify physics
or analyzer code. A future fresh parity claim would need same-revision/current-port
captures and an axis/window-calibrated gate, but this audit itself is complete.
