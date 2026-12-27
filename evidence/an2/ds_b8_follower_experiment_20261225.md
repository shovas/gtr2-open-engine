# Driving School B8 deterministic follower experiment (2026-12-25)

## Implementation (test-only)
Added autotest `dsfollow=1` / `dsfollow=slow` option. ATTEMPT follower uses .ds samples, ~0.6 s lookahead, target-forward heading + steering correction, recorded speed/pedals, and recorded gear at the nearest sample. Added per-2s `dsfollow:` diagnostic log. No UI mode automatically enables this.

## Findings
- Initial diagnostic exposed a heading-sign error: `phys_body` psi is forward-velocity heading, while the initial pursuit implementation used backward heading. Corrected to `atan2(target.x-pos.x, target.z-pos.z)`.
- Brno T41Sector fixed-seed/path test now tracks well on the straight: lateral error near 0 through t=20.4 s / sample 149 (e.g. t=18.38, idx=131, lat=-0.02 m). It then loses the high-speed turn: t=22.47, idx=168, lat=-11.17 m; t=24.48, idx=180, lat=-24.77 m; progress stalls at idx≈189 and no verdict before quitafter=40 s.
- Second attempt changing gear selection from 0.6s lookahead gear to nearest sample's recorded gear did not eliminate the turn failure. The run log is under `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_success2_20261225/log.txt` (initial gear-target attempt) and `ds_b8_follow_success3_20261225/log.txt` (nearest gear attempt).
- Conclusion: the B8 test follower is an experimental diagnostic, not yet a success/failure harness. Do not mark the lesson supported. Next discriminator: reduce target speed before curvature using the .ds path curvature, and use the controlled slow mode as a late/fail arm only after normal follower can complete.

## Checks
Build normal PASS; `ci_preflight --mode quick` PASS; RF1 quick smoke PASS (`toban_form06`, crash-track=0, nan-pose=0).

## Follow-up pure-pursuit/steering diagnostic (B8)
- Added speed-scaled geometric lookahead, wheelbase/SteerLock normalization, and a test-only curvature speed cap (~8 m/s^2); this was the next bounded approach from B8 plan.
- Pure pursuit with the initial sign stayed near line through sample ~149 but lost the high-speed turn and completed late: Brno T41Sector run `ds_b8_follow_curve_20261225` reached idx 273/275 at sim t=38.85 s vs instructor 26.22 s, 12.63 s late => evaluator `FAIL` (tolerance 1.00 s). Peak lateral error ~25 m around idx180-198; later recovered to -0.03 m near finish. This is a real controlled failure result, not a pass.
- A sign-inverted discriminator (`ds_b8_pure_pursuit_sign_20261225`) failed earlier: at sim t=8.25 s stayed idx12 and nearly stopped; therefore same-sign steering is correct for the current vehicle-frame convention. Reverted the inverted sign.
- Current follower remains test-only; no pass arm. Need refine speed/curvature tracking and verify a success arm; do not mark B8 supported. HUD feedback is visible but no 3D ghost path rendered.

## Geometry-based pure pursuit discriminator (B8 blueprint follow-up)
Implemented vehicle-frame pure-pursuit curvature (`2*lateral/Ld^2`) with speed-scaled
lookahead, wheelbase from `phys_wheels`, steering normalization by `CONTROLS.SteerLock`,
and a test-only curvature speed cap at 8.0 m/s^2. The standard Brno follow (`dsfollow=1`,
40 s) reached sample 273/275 and the evaluator emitted a controlled **FAIL** at
38.85 s vs 26.22 s instructor time (1.00 s tolerance). It held near the line on straight
sections (e.g. t=18.42, idx=131, lat=-0.03 m), lost the turn (t=24.52, idx=182,
lat=-9.05 m; t=26.55 idx=198 lat=-20.21 m), then recovered near the finish (t=38.75,
idx=273, lat=-0.03 m). It is therefore an evaluator failure test, not yet a success arm.

A steering-sign discriminator inverted the geometric command and failed earlier (stalled
near sample 12 by t=8.25); that inversion was reverted. Logs: `ds_b8_follow_curve_20261225`
and `ds_b8_pure_pursuit_sign_20261225` under scratch evidence.

## Initial heading-basis cross-check
Read-only parsing of Brno `T41Sector 1.ds` shows its raw `Ori[1]` is approximately π opposite
the heading of increasing `Pos` samples on the opening straight: at idx=0, `Ori=-2.3528` rad
and `atan2(Pos[1].x-Pos[0].x, Pos[1].z-Pos[0].z)=+0.7905` rad (wrapped difference -3.1398);
the same relation holds through idx=40. A prior unversioned follower log reported forward-body
heading `psi=0.789` at start, within 0.0015 rad of the path tangent. This supports the current
`phys_body` forward-heading convention for that run, but the new committed-source diagnostic
must confirm it in a fresh run before steering-sign conclusions. Summary:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_profile_speed_envelope_20261225/heading_basis.txt`.

## Committed-source reproduction (2026-12-25; supersedes the unpinned endpoint result)
The earlier `ds_b8_follow_curve_20261225` log has a diagnostic format that does not match the
committed source, and no source hash was saved with that run. Its idx=273 endpoint/FAIL result is
therefore retained as an **unversioned working-tree experiment**, not evidence of current HEAD.

Rebuilt source commit `477617a3816897b518881367c63f01fe7ef66fd7` with
`scripts/build_pc_linux.sh --mode normal` (PASS), then repeated Brno T41Sector with
`drivingschool=T41Sector`, `dsfollow=1`, and `quitafter=40`. The fresh trace uses the committed
`dsfollow:` formatter. It holds lateral error near zero on the straight (t=18.42, idx=129,
lat=-0.00 m), then loses the turn: t=20.47, idx=147, lat=-3.81 m; t=22.50, idx=164,
lat=-10.67 m; t=24.55, idx=178, lat=-19.61 m. Progress then stalls; at t=38.75 it is only
idx=201/275, speed=3.38 m/s, lat=-14.18 m, 386.9 m from the goal. The run ends via
`quitafter: clean exit requested` with **no `ds: verdict` line**. This confirms controller turn
loss for the committed source, but is not a controlled evaluator FAIL.

Durable run record: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_head_20261225/`
(`source_commit.txt`, `build.log`, `log.txt`, `limits.txt`). Next discriminator should instrument
the target/path tangent and requested versus actual front-wheel steer through the turn before
changing one controller variable.

## Steering diagnostic instrumentation (2026-12-25)
Commit `54fc481` adds test-only log fields for body/path heading, target bearing, desired wheel
angle, current normalized steering input, measured front-wheel angles, and the measured
front-angle/input ratio (`phys_wheels()` against `stepin_steer()`). The normal build passed.
This diagnostic has **not** yet been run. A launch attempt selected a scratch evidence directory
that already existed; its fresh-output guard stopped before building or launching, and the
command's final grep displayed that directory's older log. Do not attribute that log to
`54fc481`; use a new unique run directory for the pending measurement.

Prior art examined: `game/inputtest.c:664–804`, `padline_drive()`, uses pure pursuit against the
AI dry line, actual front-wheel angles relative to the prior normalized input for its lock,
`phys_water_wheels()` for wheelbase, Brake Help speed, and RPM-based shifts. The PC porting
record (`docs/PORTING_PC.md` §55.4) reports completed laps at 70–75% of line speed but track
departures/spins in some laps above 75%. This is a useful steering-method reference, not a
validated Driving School driver.

## Offline lesson-speed envelope probe (2026-12-25; heuristic only)
Read the 276-sample Brno `.ds` path and applied the same local curvature calculation as
`ds_path_speed_limit()` (8 m/s² cap). Then ran a backward kinematic envelope
`v[i] = min(v_curve[i], sqrt(v[i+1]^2 + 2*a*ds))` for assumed decelerations of 4, 6, and
8 m/s². At idx=126, the local cap is still 64.28 m/s, while the 6 m/s² envelope is 51.66 m/s;
at idx=145 the curvature cap is 41.91 m/s and all three envelopes are 41.89–41.91 m/s.
Recorded `.ds` braking begins at idx=120. In the committed-source runtime run, idx=126 was
55.35 m/s and idx=145 was 43.66 m/s (1.75 m/s above that local cap).

This makes anticipatory braking a plausible contributor, but does **not** establish that
steering authority is sufficient: the deceleration candidates are uncalibrated and the current
test follower is already late relative to the recorded path. Do not apply a speed-envelope
change until the pending wheel-angle/input diagnostic is captured. Raw summary:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_profile_speed_envelope_20261225/summary.txt`.

## Committed-source steering diagnostic (source `3a14bec`)
`scripts/build_pc_linux.sh --mode normal` passed, then Brno T41Sector ran with
`dsfollow=1`, diagnostic fields enabled, and `quitafter=40`. Renderer observed in the engine
log: NVIDIA GeForce GTX 1060, Vulkan 1.4.312, driver 580.196.11. The fresh output is
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_diag_3a14bec_20261225/`
(`source_commit.txt`, `build.log`, `meta.txt`, `log.txt`, `stdout.txt`).

**Heading basis is confirmed for this committed run:** the first diagnostic line reports
`psi=0.789`, `path=0.791`, `path_err=0.002`; on the straight at t=12.37, `psi=1.563`,
`path=1.569`, `path_err=0.006`.
Thus body forward heading and increasing-Pos tangent agree on the opening straight, while
the raw `.ds Ori[1]` is about π opposite as described above.

At the turn the controller nearly saturates: at t=22.45, idx=177, speed=40.56 m/s,
curve limit=40.21 m/s, lateral error=19.53 m, path-heading error=0.148 rad, and target
bearing=1.340 rad. Desired wheel angle is 0.256 rad, normalized command 0.979, previous
command 1.000, measured front angle 0.239 rad, static lock 0.262 rad, measured input-to-wheel
ratio 0.239 rad. Across the turn, measured ratio is about 0.239–0.256 rad versus the static
0.262. This is ~9% less at the saturated point, but it does not alone establish the root cause.
The car later recovers near the line (t=30.57, idx=199, lat=0.15 m) and reaches idx=237/275
by t=38.72, 202.1 m from goal. `quitafter=40` ends with **no evaluator verdict**.

## Fixed-frame-step repeat (source `4d63b37`)
The same committed source ran with autotest `steps=1` (`g_fixed_steps` in
`game/main_perf.c:260,374–381`) and `quitafter=55`. Renderer: NVIDIA GeForce GTX 1060,
Vulkan 1.4.312, driver 580.196.11. Output:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_fixedstep_4d63b37_20261225/`
(`source_commit.txt`, `renderer.txt`, `log.txt`, `stdout.txt`).

It still loses the turn: at t=24.18, idx=179, lat=-19.98 m; at t=30.23, idx=196,
lat=-10.10 m, speed=3.92 m/s, target speed 47.95; at t=54.43, idx=200, lat=-10.54 m,
speed=4.51 m/s, target speed 49.21. Maximum lateral error is -18.68 m. The run ends at
idx=200/275 with no evaluator verdict. `steps=1` does not improve the turn; it makes the
controller's inability to recover more visible.

On the straight, measured lock remains near the static 0.262 rad (t=12.37: 0.262). In the
turn at t=22.45, idx=177, target speed=40.21, lateral error=19.53, path error=0.148,
requested wheel angle=0.256, prior normalized input=1.000, measured front angle=0.239,
measured ratio=0.239 (static=0.262). The controller commands full normalized steering, but the
measured front angle is below the static lock setting and the cross-track error continues to
grow. This is consistent with either insufficient steering authority at that speed or a
target/path-selection error; it is not yet enough to choose between them.

This is still not a controlled evaluator FAIL. The follower has not reached the endpoint in
either frame-clock mode, so the earlier unpinned endpoint/FAIL trace remains unconfirmed.

## Second fixed-frame repeat (source `83764e8`)
Repeated the same fixed-step diagnostic at source
`83764e8c74ef762916acba4e7682200cc9e5cfbc`. Output:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_steering_authority_repeat2_83764e8_20261225/`
(`source_commit.txt`, `log.txt`, `stdout.txt`). It again ends at idx=200/275, lat=-10.54 m,
speed=4.51 m/s, target speed 49.21, 399.5 m from goal, with no evaluator verdict. Maximum
lateral error is -18.68 m. The turn at t=22.45, idx=177, is identical in requested and
measured quantities: desired angle 0.256 rad, prior normalized input 1.000, measured front
angle 0.239, measured ratio 0.239, static lock 0.262. At t=24.48, idx=187, after the
overshoot, path error is -2.454 rad and target bearing -1.085; the controller commands
-0.889 normalized, with measured front angle -0.218 and ratio 0.263.

The diagnostic is now reproducible across three runs. Measured front angle is consistently
below the static 0.262 rad setting during saturation, by about 9%. This remains consistent
with either insufficient steering authority or an oversized path target after the turn; it
does not establish steering authority as the sole cause. The repeated run also shows path
error exceeding 2 rad, indicating the follower is targeting the wrong side of the turn after
the overshoot. The next useful change is to reduce the turn-entry target distance (or target
index) while preserving the measured-lock diagnostic, so the target tangent remains close to
the path through the turn. Keep the follower test-only and do not change speed planning or
steering sign in the same run.

## Target-geometry diagnostic (source `585e13e`)
The plan's next discriminator called for target coordinates, target distance, index/sample-time
lag, and path-progress data around idx=160–205. The current diagnostic does **not** yet log
target distance, target/body-frame coordinates, or target sample-time lag; it logs nearest
index, target index, psi, path tangent, path error, target bearing, measured wheel ratio, and
desired wheel angle. This is a gap in the current code, not a new evidence result.

Repeated fixed-step runs at source `585e13e9a4a50229ed64538fdc7ea5705a1dd647` reproduce the
same failure: at t=24.18, idx=179, lat=-19.98 m; at t=28.22, idx=192, path error=-0.896,
target bearing=0.304; at t=30.23, idx=196, path error=-2.072, target bearing=-1.032;
at t=40.32, idx=200, path error=-2.444, target bearing=-1.450. Maximum lateral error is
-18.68 m. The run ends at idx=200/275 with no evaluator verdict. A second repeat at the
same source is bit-for-bit identical in those key turn samples. Output:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_target_geometry3_585e13e_20261225/`
(`source_commit.txt`, `log.txt`, `stdout.txt`).

This repeated baseline confirms the failure is deterministic. It does not yet distinguish
steering authority from target selection, because the diagnostic lacks target-distance and
body-frame target coordinates. Before changing steering or speed planning, instrument those
fields and rerun. If the target remains forward and path progress advances, test measured
steering authority. If the target lags or becomes lateral, fix target selection first. Keep
the follower test-only.

## Current-source target-geometry diagnostic (source `839872d`)
The instrumented current source (commit `839872d85024da9e4fde658a573d1207e81bf3aa`) completed
a fixed-step run (`steps=1`, `quitafter=55`) with renderer NVIDIA GeForce GTX 1060, Vulkan
1.4.312, driver 580.196.11. Output:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_target_geometry33_839872d_20261225/`
(`source_commit.txt`, `stdout.txt`).

**Heading basis is confirmed in the current source.** At start, `psi=0.789`, `path=0.791`,
`path_err=0.002`; on the straight at t=12.37, `psi=1.563`, `path=1.569`,
`path_err=0.006`. The raw `.ds Ori[1]` remains about π opposite; body forward heading and
the increasing-Pos tangent agree in the current diagnostic.

**Turn and overshoot geometry:**
- t=22.17, idx=164: target distance=18.44 m, target_long=14.05 m, target_lat=11.93 m;
  target_time=15.89 s, current_time=22.17 s, target_lag=0.33 s; lat=11.93 m,
  path_err=0.025, bearing=0.704; desired angle=0.187, prior input=0.684, measured front
  angle=0.163, measured ratio=0.238.
- t=24.18, idx=179: target distance=21.01 m, target_long=4.22 m, target_lat=20.59 m;
  target_time=17.34 s, current_time=24.17 s, target_lag=0.11 s; lat=20.59 m,
  path_err=0.139, bearing=1.369; desired angle=0.247, prior input=0.934, measured front
  angle=0.224, measured ratio=0.240.
- t=26.20, idx=187: target distance=20.14 m, target_long=9.40 m, target_lat=-17.81 m;
  target_time=18.24 s, current_time=26.18 s, target_lag=0.11 s; lat=-17.81 m,
  path_err=-2.454, bearing=-1.085; desired angle=-0.233, prior input=-0.830, measured
  front angle=-0.218, measured ratio=0.263.
- t=30.23, idx=196: target distance=11.93 m, target_long=6.12 m, target_lat=-10.24 m;
  target_time=19.23 s, current_time=30.22 s, target_lag=0.13 s; path_err=-2.072,
  bearing=-1.032; desired angle=-0.371, prior input=-1.000, measured front angle=-0.269,
  measured ratio=0.269.

**Target geometry conclusion:** The target remains forward (`target_long > 0`) at every
turn/overshoot sample, including when target bearing becomes negative. Thus the current
radial-lookahead target selection is not targeting a point behind the car. The target lag is
about 0.11–0.33 s, so the follower is also commanding a point slightly ahead in path time,
but not enough to explain the ~20 m cross-track error. The large `path_err` values are path
tangent minus body yaw; they describe how far the car's heading differs from the path
tangent, not whether the target is behind.

**Steering authority conclusion:** At t=22.17, desired angle is 0.187 rad, prior input is
0.684, measured front angle is 0.163 (ratio 0.238). At t=24.18, desired angle is 0.247 rad,
prior input is 0.934, measured front angle is 0.224 (ratio 0.240). The controller commands
full input, but the measured front angle remains below the static 0.262-rad setting. A later
sample measures 0.263 rad per unit input. This is consistent with a command-to-wheel lag or
dynamic response issue, not yet a demonstrated static steering shortfall.

**Result:** The run ends at idx=200/275, lat=-10.54 m, speed=4.51 m/s, target speed 49.21,
399.5 m from goal, with no evaluator verdict. `quitafter=55` ends the run before the
endpoint. The follower remains in the turn/overshoot region and does not recover.

**Next controlled discriminator:** Reduce the turn-entry target distance (or target index)
while holding speed envelope, steering sign, gear policy, and fixed-step mode constant.
Compare measured wheel angle and yaw response. If the target remains forward and the turn
still fails, test whether the measured front angle reaches the requested command at matched
speed/curvature. If it does, test the 6 m/s² speed envelope. Keep the follower test-only.
## Current-source target-geometry diagnostic (source `839872d`)
The instrumented current source (commit `839872d85024da9e4fde658a573d1207e81bf3aa`) completed
a fixed-step run (`steps=1`, `quitafter=55`) with renderer NVIDIA GeForce GTX 1060, Vulkan
1.4.312, driver 580.196.11. Output:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_target_geometry39_839872d_20261225/`
(`source_commit.txt`, `stdout.txt`).

**Heading basis is confirmed in the current source.** At start, `psi=0.789`, `path=0.791`,
`path_err=0.002`; on the straight at t=12.37, `psi=1.563`, `path=1.569`,
`path_err=0.006`. The raw `.ds Ori[1]` remains about π opposite; body forward heading and
the increasing-Pos tangent agree in the current diagnostic.

**Turn and overshoot geometry:**
- t=22.17, idx=164: target distance=18.44 m, target_long=14.05 m, target_lat=11.93 m;
  target_time=15.89 s, current_time=22.17 s, target_lag=0.33 s; lat=11.93 m,
  path_err=0.025, bearing=0.704; desired angle=0.187, prior input=0.684, measured front
  angle=0.163, measured ratio=0.238.
- t=24.18, idx=179: target distance=21.01 m, target_long=4.22 m, target_lat=20.59 m;
  target_time=17.34 s, current_time=24.17 s, target_lag=0.11 s; lat=20.59 m,
  path_err=0.139, bearing=1.369; desired angle=0.247, prior input=0.934, measured front
  angle=0.224, measured ratio=0.240.
- t=26.20, idx=187: target distance=20.14 m, target_long=9.40 m, target_lat=-17.81 m;
  target_time=18.24 s, current_time=26.18 s, target_lag=0.11 s; lat=-17.81 m,
  path_err=-2.454, bearing=-1.085; desired angle=-0.233, prior input=-0.830, measured
  front angle=-0.218, measured ratio=0.263.
- t=30.23, idx=196: target distance=11.93 m, target_long=6.12 m, target_lat=-10.24 m;
  target_time=19.23 s, current_time=30.22 s, target_lag=0.13 s; path_err=-2.072,
  bearing=-1.032; desired angle=-0.371, prior input=-1.000, measured front angle=-0.269,
  measured ratio=0.269.

**Target geometry conclusion:** The target remains forward (`target_long > 0`) at every
turn/overshoot sample, including when target bearing becomes negative. Thus the current
radial-lookahead target selection is not targeting a point behind the car. The target lag is
about 0.11–0.33 s, so the follower is also commanding a point slightly ahead in path time,
but not enough to explain the ~20 m cross-track error. The large `path_err` values are path
tangent minus body yaw; they describe how far the car's heading differs from the path
tangent, not whether the target is behind.

**Steering authority conclusion:** At t=22.17, desired angle is 0.187 rad, prior input is
0.684, measured front angle is 0.163 (ratio 0.238). At t=24.18, desired angle is 0.247 rad,
prior input is 0.934, measured front angle is 0.224 (ratio 0.240). The controller commands
full input, but the measured front angle remains below the static 0.262-rad setting. A later
sample measures 0.263 rad per unit input. This is consistent with a command-to-wheel lag or
dynamic response issue, not yet a demonstrated static steering shortfall.

**Result:** The run ends at idx=200/275, lat=-10.54 m, speed=4.51 m/s, target speed 49.21,
399.5 m from goal, with no evaluator verdict. `quitafter=55` ends the run before the
endpoint. The follower remains in the turn/overshoot region and does not recover.

**Next controlled discriminator:** Reduce the turn-entry target distance (or target index)
while holding speed envelope, steering sign, gear policy, and fixed-step mode constant.
Compare measured wheel angle and yaw response. If the target remains forward and the turn
still fails, test whether the measured front angle reaches the requested command at matched
speed/curvature. If it does, test the 6 m/s² speed envelope. Keep the follower test-only.
## Current-source target-geometry diagnostic (source `839872d`)
The instrumented current source (commit `839872d85024da9e4fde658a573d1207e81bf3aa`) completed
a fixed-step run (`steps=1`, `quitafter=55`) with renderer NVIDIA GeForce GTX 1060, Vulkan
1.4.312, driver 580.196.11. Output:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_target_geometry39_839872d_20261225/`
(`source_commit.txt`, `stdout.txt`).

**Heading basis is confirmed in the current source.** At start, `psi=0.789`, `path=0.791`,
`path_err=0.002`; on the straight at t=12.37, `psi=1.563`, `path=1.569`,
`path_err=0.006`. The raw `.ds Ori[1]` remains about π opposite; body forward heading and
the increasing-Pos tangent agree in the current diagnostic.

**Turn and overshoot geometry:**
- t=22.17, idx=164: target distance=18.44 m, target_long=14.05 m, target_lat=11.93 m;
  target_time=15.89 s, current_time=22.17 s, target_lag=0.33 s; lat=11.93 m,
  path_err=0.025, bearing=0.704; desired angle=0.187, prior input=0.684, measured front
  angle=0.163, measured ratio=0.238.
- t=24.18, idx=179: target distance=21.01 m, target_long=4.22 m, target_lat=20.59 m;
  target_time=17.34 s, current_time=24.17 s, target_lag=0.11 s; lat=20.59 m,
  path_err=0.139, bearing=1.369; desired angle=0.247, prior input=0.934, measured front
  angle=0.224, measured ratio=0.240.
- t=26.20, idx=187: target distance=20.14 m, target_long=9.40 m, target_lat=-17.81 m;
  target_time=18.24 s, current_time=26.18 s, target_lag=0.11 s; lat=-17.81 m,
  path_err=-2.454, bearing=-1.085; desired angle=-0.233, prior input=-0.830, measured
  front angle=-0.218, measured ratio=0.263.
- t=30.23, idx=196: target distance=11.93 m, target_long=6.12 m, target_lat=-10.24 m;
  target_time=19.23 s, current_time=30.22 s, target_lag=0.13 s; path_err=-2.072,
  bearing=-1.032; desired angle=-0.371, prior input=-1.000, measured front angle=-0.269,
  measured ratio=0.269.

**Target geometry conclusion:** The target remains forward (`target_long > 0`) at every
turn/overshoot sample, including when target bearing becomes negative. Thus the current
radial-lookahead target selection is not targeting a point behind the car. The target lag is
about 0.11–0.33 s, so the follower is also commanding a point slightly ahead in path time,
but not enough to explain the ~20 m cross-track error. The large `path_err` values are path
tangent minus body yaw; they describe how far the car's heading differs from the path
tangent, not whether the target is behind.

**Steering authority conclusion:** At t=22.17, desired angle is 0.187 rad, prior input is
0.684, measured front angle is 0.163 (ratio 0.238). At t=24.18, desired angle is 0.247 rad,
prior input is 0.934, measured front angle is 0.224 (ratio 0.240). The controller commands
full input, but the measured front angle remains below the static 0.262-rad setting. A later
sample measures 0.263 rad per unit input. This is consistent with a command-to-wheel lag or
dynamic response issue, not yet a demonstrated static steering shortfall.

**Result:** The run ends at idx=200/275, lat=-10.54 m, speed=4.51 m/s, target speed 49.21,
399.5 m from goal, with no evaluator verdict. `quitafter=55` ends the run before the
endpoint. The follower remains in the turn/overshoot region and does not recover.

**Next controlled discriminator:** Reduce the turn-entry target distance (or target index)
while holding speed envelope, steering sign, gear policy, and fixed-step mode constant.
Compare measured wheel angle and yaw response. If the target remains forward and the turn
still fails, test whether the measured front angle reaches the requested command at matched
speed/curvature. If it does, test the 6 m/s² speed envelope. Keep the follower test-only.
## Repeated baseline with fixed frame step (source `0e6d5a6`)
The diagnostic run was repeated at source `0e6d5a6b2af9cd2ec8cb41301a7436ce10b78c49` with
`steps=1`, `quitafter=55`, and the same diagnostic fields. It ends at idx=200/275, lat=-10.54 m,
speed=4.51 m/s, target speed 49.21, 399.5 m from goal, with no evaluator verdict. Maximum
lateral error is -18.68 m. Output:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_steering_authority_0e6d5a6_20261225/`
(`source_commit.txt`, `renderer.txt`, `log.txt`, `stdout.txt`).

The turn at t=22.45, idx=177, is the same as the prior run: target speed 40.21, lateral
error 19.53, path error 0.148, desired wheel angle 0.256, prior normalized input 1.000,
measured front angle 0.239, measured ratio 0.239 (static 0.262). The controller requests full
normalized steering, but the measured front angle is below the static lock setting while the
cross-track error grows. This is consistent with either insufficient steering authority at
that speed or a target/path-selection error; it is not yet enough to choose between them.

No steering or speed-policy change is justified before one controlled variable change. The next
change should test steering authority directly: hold the same path and speed envelope, but
measure whether the front angle reaches the requested command, then compare the result against
the existing `padline` method. If the front angle still does not reach the requested command,
the static lock setting or steering response is the first suspect. Otherwise, test the 6 m/s²
speed envelope. Keep the follower test-only.


## Controlled lookahead reduction (source `3f3edf5`, 2026-12-25)

Change: only the radial lookahead cap was reduced from 22.0 m to 14.0 m. Speed scaling,
steering sign, recorded-gear policy, fixed-step mode, and the 8 m/s² path-speed cap were
unchanged. Source commit `3f3edf54748a194daf1194475ad280d6c9d14957`; staged MSVC binary
`dist/rfpc/rfpc.exe`. Output:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_lookahead14_8c63d45_20261225/`
(`source_commit.txt`, `stdout.txt`, `log.txt`).

Result: The follower no longer stalls in the turn. It completes all 275 samples and reaches
the evaluator, but the evaluator returns FAIL (41.63 s vs 26.22 s, tolerance 1.00 s). Maximum
cross-track error is about -0.95 m, versus -18.68 m in the fixed-step baseline. The run stays
on the recorded path instead of entering the high-speed turn overshoot.

Turn-window samples remain forward of the car:
- t=22.17, idx=137: target distance 15.95 m, target_long 15.94 m, target_lat 0.77 m,
  target_lag 0.33 s, speed 36.55 m/s, target speed 44.69 m/s.
- t=24.18, idx=151: target distance 17.88 m, target_long 17.79 m, target_lat 1.72 m,
  target_lag 0.44 s, speed 33.67 m/s, target speed 40.26 m/s.
- t=26.20, idx=164: target distance 18.41 m, target_long 18.32 m, target_lat 1.79 m,
  target_lag 0.44 s, speed 33.62 m/s, target speed 39.81 m/s.

Steering commands remain small and bounded (about 0.02-0.04 rad desired angle at those
samples), while speed remains 33-41 m/s against recorded speeds of 44-70 m/s. Throttle is
1.00 at the turn samples and brake is 0.00, so the time failure is not caused by braking
input. The recorded-gear policy changes from 5th to 6th near idx=105 while actual speed is
about 41 m/s, and again to 3rd near idx=130; this lagging gear schedule may limit
acceleration and is a likely contributor to the 41.63 s lap.

Profile caveat: this run used `dist/rfpc_msvc/run/b5_gtr2/UserData` because the build
staging removed the earlier `cm46` run directory. The PLR/setup may differ from the prior
diagnostics, so the speed/acceleration conclusion is provisional. The target-geometry result
(completes, stays on path, target remains forward) is still valid. Re-run with the original
`cm46` profile before making a speed-policy change if that profile can be restored.

Implication: The 22 m lookahead was a major contributor to the turn loss; reducing it to
14 m keeps the car on the path and reaches the evaluator. It does not yet produce a pass.
The next discriminator should isolate speed and gear handling: compare requested throttle,
selected gear, and measured speed at matched path indices, then test either a lookahead value
between 14 and 22 m or the speed envelope. Keep the follower test-only. Mode 2 remains the
controlled late-fail branch and has not yet been run.

## Controlled steering-lock basis correction (source `898705e`, 2026-12-25)

Change: the follower's steering lock was forced to the HDV's 15 deg (0.262 rad) instead of
`phys_setting_find("CONTROLS.SteerLock")`, which could follow an AI definition and return a
5 deg factory setting. Lookahead remained 14.0 m. Source commit
`898705ee3ca5265e362c0c61791bee9b7668c8e6`; staged MSVC binary `dist/rfpc/rfpc.exe`.
Output: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_lookahead14_lockfix_898705e_20261225/`
(`source_commit.txt`, `stdout.txt`, `log.txt`).

Result: The run does not complete. It reaches idx=92 at t=22.15 with speed 4.64 m/s,
target speed 67.89 m/s, target distance 16.09 m, target_long 8.91 m, target_lat -13.40 m,
target_lag 0.06 s. From t=22.15 through t=44.35 it remains at idx=92/275, lat=12.50 m,
with steer=-1.000 and measured front angle -0.089 rad (ratio about 0.089). The 200 s Wine
timeout then kills the process; there is no evaluator verdict.

Implication: With the true 15 deg lock, the pure-pursuit command requests full steering
(steer=-1.000), but the measured front angle reaches only about 0.089 rad. The car stops
progressing and times out. This is a steering-authority/actuator-response symptom, not
merely a lookahead problem. The 5 deg-basis 14 m run completed only because it under-commanded
steering (about 0.32 normalized input) and stayed stable but slow. The next discriminator
should pair requested input, measured left/right front angles, and yaw response at matched
speed and curvature (around 40 m/s, before stall), and compare the existing `padline`
method. Keep the follower test-only. Mode 2 remains unrun.


## Setup-loading stage diagnostic (2026-12-26, source `ca74b8e` + temporary `setupdbg` instrumentation)

The active setup mismatch is **not** caused by the profile's `tempGarage.svm`: the autotest path
(`autotest_loaded` -> `race_start_drive`) never calls `garage_prepare_car`, so the player's active
settings in this run come from the initial `phys_load` alone. `PhysSetting.count` is written only by
`add_setting` (clamped to >=1) and by the factory copy.

Run `dist/rfpc/run/ds_b8_setupdbg_20261226` (Brno T41Sector, `dsfollow=1`, `steps=1`, same `b5_gtr2`
profile, `quitafter=15`, renderer NVIDIA GTX 1060 / Vulkan 1.4.312 / 580.196.11). Durable copy:
`${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_setupdbg_20261226/log.txt`.

Stage dump on the player load (`D == g_def0`):

- `parse_kv`: `hdv_count=371`; kv[137] `[CONTROLS] SteerLockRange = (5.0, 0.5, 37)` with
  `n=3 v=5.0000,0.5000,37.0000 op=0`; kv[138] `SteerLockSetting = 20`; kv[172..177]
  `Gear1..6Setting = 0,4,17,25,34,38` (all `n=1`, correct values).
- **Immediately after HDV `collect_settings`**: `settings=69`, and
  `duplicate[17] key=CONTROLS.SteerLock base=5.0000 step=0.5000 count=1 setting=0`.
  So the bad lock is created inside `collect_settings`, before any garage/svm step.
- Immediately after `gear_settings`: all six `DRIVELINE.GearN` settings have `count=41 setting=0`
  (ratio 2.7692), although the HDV lines read 0/4/17/25/34/38.
- After `garage_rules`: gear settings become `0,1,2,3,4,5` -> ratios
  `2.7692, 2.4286, 2.2000, 2.0000, 1.8333, 1.7895`. This is `gear_order()`'s
  `if (s->cur <= pv->cur) s->cur = pv->cur + 1` acting on all-zero steps, not an AI/HDV choice.

Quantitative cross-check against `Xtrac300_Ratios.grb` (41 ratios, final drive 3.1, rev limit 6400):

- Correct HDV settings 0/4/17/25/34/38 select ratios 2.7692/1.8333/1.4706/1.2381/1.0526/0.9231,
  whose limiter speeds (radius ~0.345 m) are about 27/41/51/60/71/81 m/s - consistent with the
  recorded `.ds` upshift speeds (~40.5/50/59.6/69 m/s at 0.97 x limit).
- The broken sequential settings 0..5 give ratios 2.7692/2.4286/2.2000/2.0000/1.8333/1.7895,
  capping gears 5 and 6 near 40 m/s. The engine diagnostic run indeed sat at ~40.2-40.9 m/s with
  rpm ~6410-6436 at the 6400 limit in gears 5 and 6, throttle 1.00, `pit_limiter=0`.
- `phys_apply_settings` computes `steer_max = steer_lock_pl(sl, sl->count - 1)`; with `count=1`
  that collapses to the 5.0 deg base (0.0873 rad). This explains the earlier 15 deg-basis stall:
  the follower requested 15 deg geometry while physics capped wheel angle at ~0.089 rad.

Open question being instrumented next: `collect_settings` computes the `add_setting` count argument
as `(int)rintf(k->v[2])` from the same kv entry the stage dump shows as 37, and `gear_settings`
reads the GearNSetting lines with `kv_find`/`hdv_f`. A second probe logs the arguments and stored
values inside `add_setting`, the SteerLockRange entry inside `collect_settings`, and
`m`/`lines[]`/`steps[]` plus `kv_find`/`hdv_f` results inside `gear_settings`.

## MSVC C99 math prototype fix verification (2026-12-26)

Root cause confirmed and fixed in `scripts/build_pc_msvc_full.sh`: the old SDK's `<math.h>` declares
none of the C99 functions implemented by `stdio_shim.c` (`rintf`, `rint`, `lrintf`, `roundf`, etc.).
Without prototypes MSVC assumed `extern int f()`, reading `EAX` instead of `XMM0`, so every
`(int)rintf(x)` evaluated to `0`. Added explicit declarations for all shim math functions in the
force-included MSVC compat header.

Clean rebuild with `TMPDIR=/tmp ./scripts/build_pc_msvc_full.sh --mode normal --jobs 4 --out dist/rfpc_msvc`:
`link_exit=0`, `0` `C4013` warnings, staged `dist/rfpc_msvc/rfpc.exe` (9,035,776 bytes).
Build log: `${TMPDIR:-/tmp}/open-gtr2/evidence/msvc_full_normal_20261226-110723.log`.

Brno `T41Sector` rerun (`ds_b8_follow_mathfix_mode1_20261226`, same `b5_gtr2` profile, `steps=1`,
`dsfollow=1`, `quitafter=55`, NVIDIA GTX 1060 / Vulkan 1.4.312 / 580.196.11):
- `setupdbg collect CONTROLS.SteerLockRange: n=3 v=5.0000,0.5000,37.0000 set_key=SteerLockSetting kv_value=20.0000 rint_count=37`
- `setupdbg add_setting CONTROLS.SteerLock: args base=5.0000 step=0.5000 count=37 setting=20 -> kept count=37 setting=20` (15.0 deg)
- `setupdbg gear_settings: n=6 m=6 gear_list=23 lines=0.0,3.0,9.0,13.0,17.0,20.0 steps=0,3,9,13,17,20`
- `DRIVELINE.Gear1..6` ratios restored to `2.9167, 1.8947, 1.4400, 1.2414, 1.0938, 0.9697`.
- The `idx=92` stall is completely gone; the follower reaches the evaluator (`FAIL 49.58s vs 26.22s`).
- Temporary `setupdbg` instrumentation was reverted from `game/physics_files.c` and
  `game/physics_load.c` after confirming the fix.

This same run uncovered a **second real defect** in Driving School ATTEMPT:
`session: Race begins (type 7, 0 AI); start standing ...` / `green: Race at 10.37 s`.
Because `game/race_control.c` set `x.start_hold = 1` (and `arcade_hold` when `g_arcade` is on)
during the standing-start lights + 0.33 s post-green, `Hold Clutch On Start` held the clutch
disengaged (`t->c = 1.0`) for the first **10.70 s** of the lesson. The car coasted from
`35.59 m/s` down to `26.18 m/s` bouncing off the `8410 rpm` rev limiter (`torque=-16..-27 N*m`)
until `t=10.70 s`, when the clutch engaged (`t=12.07: rpm=3799, shaft_rpm=3473, torque=354.5`).

## Driving School `start_hold` / `arcade_hold` fix verification (2026-12-26)

Fix in `game/race_control.c`: suppress `x.start_hold` and `x.arcade_hold` when `ds_status()->active`
is set, since Driving School lessons initialize rolling at the recorded pose inside a race session.

Rebuilt `dist/rfpc_msvc/rfpc.exe` and reran Brno `T41Sector`
(`ds_b8_follow_startholdfix_mode1_20261226`, same `b5_gtr2` profile, `steps=1`, `dsfollow=1`,
`quitafter=55`):
- Clutch engages immediately: `t=2.02s idx=13 speed=37.45 gear=2 rpm=8267 torque=546.6`;
  `t=12.07s idx=116 speed=64.09 gear=6 rpm=7194 torque=388.8 lat=0.05m`.
- Steering authority is healthy: `lock_meas=0.223..0.252` against `lock=0.262 rad` (`15.0 deg`).
- Evaluator time dropped **11.11 s**, from `49.58 s` to **`FAIL (38.47s vs 26.22s, tol 1.00s)`**.
- Remaining turn overshoot at `idx=138..169` (`lat=10.82 m` at `idx=155`, `26.25 m` at `idx=169`,
  speed dropping to `7.32 m/s` at `idx=180` before recovering cleanly to `lat=-0.07 m` at finish):
  `ds_test_follow_input()` forces `throttle` up and clears `brake = 0.0f` whenever
  `target_speed - speed > 1.5f`, overriding the recorded braking zone (`idx=120..135`) and
  carrying `47.96 m/s` into T1 with no anticipatory braking envelope.
  Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_startholdfix_mode1_20261226/`.

## Anticipatory braking envelope and symmetric-chord curvature fix (2026-12-26)

Two test-only follower bugs in `ds_path_speed_limit()` (`game/drivingschool.c`) were fixed:

1. **Anticipatory braking envelope** (`ds_b8_follow_brkenv_mode1_20261226`): added a 45-sample
   forward scan at `7.0 m/s^2` decel (`env = sqrt(v_k^2 + 2*7*s)`). This made the follower brake
   on time (`idx=116: speed=61.56, brk=0.82`; `idx=136: speed=45.10, target_speed=45.48, lat=0.41`),
   but it still went wide at `idx=153..168` (`lat=7.86 -> 19.45 m`, `FAIL 41.23s vs 26.22s`).
2. **Symmetric-chord curvature** (`ds_b8_follow_symchord12_mode1_20261226`): analyzing
   `T41Sector 1.ds` showed the old formula divided heading change over `4.5` samples by chord
   distance over `9` samples, **halving** the true curvature (`sqrt(8/curv)` was `1.414x` too fast).
   The real corner is `R≈95-103 m` (`~2.0 g` for the pro instructor at `43.6-45.3 m/s`). Switched
   `ds_local_curve_limit()` to symmetric chords (`index, index+3, index+6`, `ds = 0.5*(d1+d2)`) with
   a `12.0 m/s^2` (`~1.22 g`) cap and returned `1000.0f` when `index+6` passes the final sample
   (removing the spurious finish-line `8.19 m/s` clamp).

Result (`ds_b8_follow_symchord12_mode1_20261226`, same `b5_gtr2` profile, `steps=1`, `dsfollow=1`,
`quitafter=55`):
- **Clean track-through with zero spin/stall:** max `lat=3.29 m` (down from `26.25 m`);
  `idx=134: lat=0.04 m`, `idx=149..178: speed=35.28..36.82 m/s, lat=2.07..2.57 m, cmd=0.17..0.19`,
  `idx=248: lat=0.00 m`, `idx=270: speed=59.63 m/s, lat=0.11 m`.
- Evaluator verdict: **`FAIL (30.55s vs 26.22s, tol 1.00s)`** (down from `49.58 s -> 38.47 s -> 30.55 s`).
- Remaining 4.33 s gap is explained by the conservative `12.0 m/s^2` corner cap (`35.3..36.8` vs
  instructor `43.6..45.3 m/s`) and lower straight-line speed (`57.75` vs `71.08 m/s` at `idx=115`).
  Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_brkenv_mode1_20261226/`
  and `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_symchord12_mode1_20261226/`.

## Segment-debt attribution & car-mismatch discovery (2026-12-26)

Segment-by-segment decomposition of `ds_b8_follow_symchord12_mode1_20261226` (`elapsed - sample.time`)
against `T41Sector 1.ds` revealed a **major test-template confounder**:
- Start (`idx=0->13`): `+0.25 s`, `dv: 0.00 -> -3.12 m/s`.
- Opening straight (`idx=13->91`): `+0.81 s`, `dv: -3.12 -> -6.75 m/s` (full throttle, same gears, `pit_limiter=0`).
- Early brake + turn (`idx=91->193`): `+2.31 s` (`+0.73 s` brake + `+1.58 s` turn).
- Exit straight (`idx=193->270`): `+1.04 s`, `dv: -6.09 -> -7.47 m/s` (full throttle, same gears, `pit_limiter=0`).

Inspecting the engine log showed **why** straight-line acceleration was 22–25% slower than the
instructor: `autotest.txt` specified `veh=03064_NGT_PORSCHE_GT3.car`, overriding `game/main.c:1710`'s
lesson-car auto-selection (`04005_GT_SALEEN_S7R.CAR`). Every prior B8 follower run had been driving
an NGT **Porsche 996 GT3 RS** (`8400 rpm`, `996GT3.aud`) against a GT1 **Saleen S7-R** (`6600 rpm`,
`saleensounds.aud`) recording.

### 18 m/s² lateral-cap discriminator (Porsche vs true Saleen S7-R)
- **Porsche 996 GT3 RS, `18.0 m/s^2`** (`ds_b8_follow_symchord18_mode1_20261226`): overshoots T1
  (`idx=154: lat=10.38 m`, `idx=168: lat=29.44 m`, `FAIL 42.75s vs 26.22s`). Confirmed the GT3 RS
  cannot hold 1.83 g in T1.
- **True Saleen S7-R (`veh=` omitted), `18.0 m/s^2`** (`ds_b8_follow_saleen_symchord18_mode1_20261226`):
  straight-line pace matches the instructor immediately (`idx=101: 68.07 vs 68.5 m/s`,
  `torque=905.8 Nm` in 4th), but pure pursuit at `14 m` lookahead still overshoots T1 at 1.83 g
  (`idx=145: lat=3.99 m`, `idx=162: lat=12.73 m`, `idx=175: lat=27.99 m`, stuck at `idx=181`).

### True Saleen S7-R at `12.0 m/s^2` cap (clean baseline)
Restored `12.0 m/s^2` in `ds_local_curve_limit()` and reran with `veh=` omitted
(`ds_b8_follow_saleen_symchord12_mode1_20261226`, `b5_gtr2` profile, `steps=1`, `dsfollow=1`,
`quitafter=55`):
- Confirmed real car loaded: `sound: car bank ... saleensounds.aud`, `rev_limit=6600`,
  `04005_GT_SALEEN_S7R.car`.
- **Clean track-through with zero spin/stall:** max `lat=2.35 m` (down from `26.25 m`).
- **Opening straight (`idx=0->76`):** cumulative debt is only **`+0.21 s` over 8 s** (`dv=-0.73..-0.99 m/s`).
- **Exit straight (`idx=201->265`):** speed deficit shrinks `-4.06 -> -2.40 -> -1.69 -> -1.00 m/s`
  and `d_dt` shrinks `+0.24 -> +0.16 -> +0.10 -> +0.04 s`.
- **Corner/brake (`idx=101->185`):** `+2.02 s` from the conservative `12.0 m/s^2` cap (`35.6..36.0`
  vs instructor `43.4..44.4 m/s`).
- **Evaluator verdict: `FAIL (28.85s vs 26.22s, tol 1.00s)`** (progression:
  `49.58 s -> 38.47 s -> 30.55 s [wrong car] -> 28.85 s [Saleen S7-R]`).
- Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_symchord18_mode1_20261226/`,
  `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_saleen_symchord18_mode1_20261226/`, and
  `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_saleen_symchord12_mode1_20261226/`.

### Regression smokes after MSVC math-prototype & `start_hold` fixes (`dist/rfpc_msvc`)
- **RF1 quick (`toban_form06`):** `PASS` (`begin=1 perf=13 crash-track=0 player-crash=0 nan-pose=0 green=1 ai_path=2207 player_path=298`, 150 s).
- **GTR2 quick (`donington_viper`):** `PASS` (`begin=1 perf=14 crash-track=0 player-crash=0 nan-pose=0 green=1 ai_path=2879 player_path=2339`, `programs 12 (failed 0)`, 151 s).

## `15 m/s²` midpoint & curvature feedforward discriminators (Saleen S7-R, 2026-12-26)

1. **Pure pursuit, `15.0 m/s^2`** (`ds_b8_follow_saleen_symchord15_mode1_20261226`, `veh=` omitted,
   `saleensounds.aud`, `rev_limit=6600`):
   - Clean completion, zero spin/stall: **`FAIL (27.83s vs 26.22s, tol 1.00s)`** (only `+1.61 s`).
   - `a_dem` vs `a_ach` exposed reactive pure-pursuit lag at turn entry:
     `idx=143: lat=+2.75 m, cmd=+0.20, a_dem=14.52, a_ach=+4.99`;
     by mid-corner the car held `idx=159: a_ach=+15.52` and `idx=191: a_ach=+16.52 m/s^2`.
2. **Curvature feedforward + PP, `15.0 m/s^2`** (`ds_b8_follow_saleen_curvff15_mode1_20261226`):
   - Extracted `ds_signed_curvature(i)` (reused by `ds_local_curve_limit()` and added as
     `atanf(wheelbase * ds_signed_curvature(i))` to `steer_angle`); wrapped `dpsi` in `ds_follow_log()`.
   - Slashed turn-entry error **-67%** (`idx=143: lat=+2.75 -> +0.92 m`), mid-corner **-29%**
     (`idx=159: +5.47 -> +3.89 m`), exit dead center (`idx=210: -0.05 m`), achieved
     `a_ach=15.43 / 15.55 / 17.02 m/s^2` (`1.73 g`, zero spin/stall).
   - Finish time: **`FAIL (27.77s vs 26.22s, tol 1.00s)`** (`+1.55 s`, `0.55 s` outside tolerance).
3. **Curvature feedforward + PP, `18.0 m/s^2`** (`ds_b8_follow_saleen_curvff18_mode1_20261226`):
   - Overshoots T1 (`idx=145: lat=+1.78, a_dem=18.41, a_ach=+7.99`;
     `idx=163: lat=+9.99, cmd=+1.00, a_dem=18.28, a_ach=+15.71`; `idx=178: lat=+26.30`,
     `FAIL 33.77s vs 26.22s`).
   - **Key physics-fidelity observation (new hypothesis for Planner):** even at full lock
     (`cmd=+1.00`), the port Saleen's lateral acceleration peaked near **`15.7 m/s^2` (`1.60 g`)**,
     whereas the instructor `.ds` sustains **`18.3-20.0 m/s^2` (`1.86-2.04 g`)**. Notably,
     `T41Sector 1.ds` specifies **`TiresSurfaceTemp=90.000000`**, which `ds_frame_tick()` does not
     initialize — so the port enters T1 on cold tyres!
   - Restored `15.0 m/s^2` + curvature feedforward as the cleanest stable Saleen baseline.
   - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_follow_saleen_symchord15_mode1_20261226/`,
     `ds_b8_follow_saleen_curvff15_mode1_20261226/`, and `ds_b8_follow_saleen_curvff18_mode1_20261226/`.

## Controlled `TiresSurfaceTemp` `20°C` vs `90°C` A/B (Saleen S7-R, 2026-12-26)

Corpus audit across all **142 `.ds` lessons**: **142/142** specify `TiresSurfaceTemp=90.000000`
(matching `Pirelli_GTSET2.tyr`'s `Temperatures=(90.0, 20.0)` optimum with `GripTempPress=(2.25, 0.60, 0.30)`).
Previously `ds_frame_tick()` did not parse or apply `TiresSurfaceTemp`, starting every lesson on
cold `20°C` tyres. Added `tires_surface_temp` parsing (`game/drivingschool.h`/`.c`), lesson-scoped
`phys_set_tread_temp()` (`game/physics.h`, `game/physics_tyres.c`, regenerated `physrp_names.h`
with 739 names), and 4-wheel `dstyre:` logging (`temp`, `grip`, `wlat`, `press`).

Exact single-variable A/B (same Saleen S7-R, `b5_gtr2` profile, `15.0 m/s^2` + curvature FF):

| Metric | Cold `20°C` (`ds_b8_saleen_tread20_log_20261226`) | Warm `90°C` (`ds_b8_saleen_tread90_log_20261226`) | Delta |
|---|---|---|---|
| Turn tyre temps (`idx=159/160`) | `32.4, 29.1, 35.9, 33.5 °C` | `85.7, 82.8, 89.7, 87.2 °C` | `+53 °C` |
| Mid-corner `lat` (`idx=159/160`) | `+3.89 m` | **`+1.61 m`** | **-59%** |
| Late-corner `lat` (`idx=175/176`) | `+4.84 m` | **`+1.34 m`** | **-72%** |
| Corner-exit `lat` (`idx=192/193`) | `+2.52 m` | **`+1.65 m`** | **-35%** |
| Steering `cmd` (`idx=175/176`) | `0.43` | **`0.19`** | **-56%** |
| Grip fraction `FL,FR,RL,RR` (`idx=175/176`) | `0.581, 0.312, 0.927, 0.677` | **`0.901, 0.628, 0.964, 0.802`** | big jump |
| Peak `wlat` sum (`idx=192/193`) | `-19,765 N` | **`-21,607 N`** | **+9.3%** |
| Evaluator verdict | `FAIL (27.77s vs 26.22s)` | **`FAIL (27.57s vs 26.22s)`** | **-0.20 s** |

Warm `90°C` follow-up at `18.0 m/s^2` (`ds_b8_saleen_tread90_cap18_mode1_20261226`):
- Peak achieved lateral accel jumped from **`15.71 m/s^2` (cold)** to **`17.26 m/s^2` (`1.76 g`, warm)**
  at `idx=163` (`cmd=0.609`), and `17.02 m/s^2` at `idx=180` (`cmd=0.980`).
- Still drifted wide (`lat=5.92 -> 10.61 -> 17.52 m`, stuck at `idx=206`). This confirms the
  current follower/profile fails to hold the line at this demand; it does **not** measure a hard
  steady-state tire limit. The partial 55%-speed mode-2 trace is not a full-course control.
- Controlled slow arm (`dsfollow=2`, `ds_b8_saleen_tread90_cap18_mode2_20261226`) tracked smoothly
  at `lat=-0.14..+0.81 m` through `idx=221/275` (`t=44.35 s`) before the 200 s Wine wall-clock timeout.
- Restored `15.0 m/s^2` + curvature FF + lesson-scoped `TiresSurfaceTemp` (`27.57 s`, max `lat=1.65 m`,
  zero spin/stall). Note: original GTR2 warm-vs-cold telemetry check remains open to confirm whether
  the original applies `TiresSurfaceTemp` identically.
- Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_saleen_tread20_log_20261226/`,
  `ds_b8_saleen_tread90_log_20261226/`, `ds_b8_saleen_tread90_cap18_mode1_20261226/`, and
  `ds_b8_saleen_tread90_cap18_mode2_20261226/`.

## Player-facing Driving School Slice 2 (2026-12-26)

Shifted from follower tuning to player-facing Driving School completeness per `c6ea49a`:

- **Parsed & enforced remaining `.ds` criteria** (`game/drivingschool.h`/`.c`):
  - `SuggestedStats`, `GoalXOffset`, `GoalYOffset`, `GhostRelativeTime`, `MaxGhostCollisionImpulse`.
  - `ds_goal_point()` applies `GoalXOffset`/`GoalYOffset` relative to the final sample's `Perp` and
    forward tangent.
  - `status->ghost_time` includes `GhostRelativeTime` and exposes `status->ghost_delta`.
  - `ds_eval_impact()` enforces `MaxTrackCollisionImpulse` via `phys_last_impact()` during
    `DS_MODE_ATTEMPT`, failing immediately with impulse detail when exceeded.
  - Added `ds_observe_step()` sample-interpolated playback for `DS_MODE_OBSERVE` and populated live
    instructor cues (`cue_gear`, `cue_throttle`, `cue_brake`, `cue_speed`) across modes.
- **`DisableObserve` enforcement** (`game/apps_input.c`): launching `DS_MODE_OBSERVE` on a lesson
  with `DisableObserve != 0` refuses cleanly with a message.
- **Upgraded HUD overlay & heading-up radar** (`game/hud.c`):
  - `gtr2_drivingschool_overlay()` displays mode (`ATTEMPT`/`TRAIN`/`OBSERVE`), color-coded ghost
    delta (green/yellow/red vs `LineTimeTolerance`), live pedal/gear/speed cue
    (`HOLD ACCELERATOR`/`BRAKE`/`THROTTLE`/`COAST`), `LAT`, and `END`.
  - `gtr2_drivingschool_radar()` draws a compact heading-up preview of the upcoming `.ds` racing
    line when `Ghostline > 0`.
- **Verification:**
  - `./scripts/ci_preflight.sh --mode quick`: all 7 checks green.
  - MSVC rebuild + Brno `T41Sector` Wine runtime (`ds_b8_slice2_attempt_20261226`, `ENGINE_RC=0`):
    live `ds:` log reports `mode=3 ... tire=90.0C`, `delta=+0.00..+1.50s`, `lat`, `to_end`, and
    reaches `ds: verdict FAIL (27.57s vs 26.22s, tol 1.00s)`.
  - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_slice2_attempt_20261226/`.
- **Still open for original parity:** original GTR2 warm-vs-cold `TiresSurfaceTemp` telemetry check,
  visual capture confirmation of the upgraded overlay/radar, `OBSERVE`/`TRAIN` end-to-end UI launch
  & return to the lesson page, and one non-Brno lesson check.

## Slice 2 review fixes, `shotat=` visual proof, `OBSERVE`, and non-Brno lesson (2026-12-26)

Executed the autonomous plan from `7bbdf6a`/`277e4ee`:

1. **`ds_stop()` lifecycle cleanup** (`game/apps_input.c:140`): calls `ds_stop()` on non-DS track
   launches so exiting a Driving School lesson does not leak `g_status.active` (`start_hold`,
   overlay/radar, `ds_frame_tick()`) into subsequent normal races.
2. **Stale-impact guard** (`game/drivingschool.c:394`): added `age > g_status.elapsed` to
   `ds_eval_impact()` so a restarted attempt cannot false-fail on a prior run's impact.
3. **Minimal test-only `dsmode=attempt|train|observe`** (`game/main_internal.h`,
   `game/main_autotest_read.c`, `game/main.c:1703`).
4. **Wine runtime verification** (`dist/rfpc_msvc`, `TMPDIR=/tmp`, `ENGINE_RC=0` on all 3):
   - **Brno `ATTEMPT` with `shotat=4,16,28.5`** (`ds_b8_fix_attempt_shotat_20261226`):
     wrote `UserData/ScreenShots/GRAB_000.jpg`, `GRAB_001.jpg`, `GRAB_002.jpg`;
     reached `ds: verdict FAIL (27.57s vs 26.22s, tol 1.00s)`.
     - Visual check confirmed the 3-line overlay, color-coded delta, live cues
       (`HOLD ACCELERATOR G4 REF 182 KPH`, `THROTTLE G3 REF 159 KPH`), and red `FAIL` banner.
     - **Visual ground-truth correction on radar sign (`game/hud.c:1987`):** in `GRAB_001.jpg`
       (Brno T1), the real track curves **right** (apex kerb on right), while the `- lat * scale`
       radar curved **left**. Restored `px = x + size * 0.5f + lat * scale` (visual evidence
       supersedes the `7bbdf6a` sign analysis).
   - **Brno `OBSERVE`** (`ds_b8_fix_observe_brno_20261226`):
     `ds: verdict OBSERVE COMPLETE (26.22s) 'Circuit Coaching - Brno - T41Sector 1'` (exact match to
     `26.22s` lesson duration).
   - **Non-Brno lesson (`3ANDERSTORP`, Lotus Elise)** (`ds_b8_fix_anderstorp_observe_20261226`):
     `ds: loaded 'Basics - Acceleration - A1_Level 1' mode=1 track=3ANDERSTORP car=03118_NG3_ELISE.CAR samples=91 dur=13.93s tol=2.00s max_imp=3500`,
     `ds: verdict OBSERVE COMPLETE (13.95s) 'Basics - Acceleration - A1_Level 1'`.
   - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_fix_attempt_shotat_20261226/`,
     `ds_b8_fix_observe_brno_20261226/`, and `ds_b8_fix_anderstorp_observe_20261226/`.

## 3-tier `GOLD`/`PASS`/`FAIL` grading, persistence, and `f6e40dc` targeted Wine checks (2026-12-26)

1. **Three-tier grading & persistence** (`game/drivingschool.h`/`.c`, `game/hud.c`):
   - `DS_MODE_ATTEMPT` now distinguishes **`GOLD`** (`diff < 0.0f`, bright gold HUD banner),
     **`PASS`** (`0 <= diff <= LineTimeTolerance`, green), and **`FAIL`** (red).
   - Added lightweight persistence in `<port_dir>/drivingschool.ini` (`ds_best_grade()`,
     `ds_best_time()`); never touches read-only game installs.
   - Extended `ds_start()` log line with `rel=`, `ghost_imp=`, `dis_obs=`, `stats=`.
2. **Targeted Wine verification** (`dist/rfpc_msvc`, `TMPDIR=/tmp`, `ENGINE_RC=0` on all 4):
   - **Right-turning radar pixel proof** (`ds_b8_radar_right_proof_20261226`, `shotat=16`):
     in `UserData/ScreenShots/GRAB_000.jpg`, **both** Brno T1 (apex kerb on right) **and** the
     heading-up radar (`+ lat * scale`) curve **right**. This confirms the `+ lat * scale` sign
     unambiguously by visual ground truth.
   - **Brno `TRAIN` ungraded** (`ds_b8_train_brno_20261226`, `dsmode=train`):
     initialized `mode=2` rolling at `90.0C`, drifted off with zero input (`lat=-18.11m`), no false
     `FAIL` verdict.
   - **Donington `O11` nonzero-field check** (`ds_b8_o11_meta_20261226`, BMW M Coupe):
     `ds: loaded 'Basics - Overtaking - O11Overtaking on a straight line' mode=3 track=nDonington car=03115_NG3_BMW_MCOUPE.CAR samples=187 dur=26.70s tol=1.00s max_imp=3500 rel=0.300 ghost_imp=3500 dis_obs=1 stats=1`;
     at `t=0.02s`: `ghost_t=0.32s delta=-0.30s` confirming `GhostRelativeTime=+0.300` offset.
   - **`A1_Level 3` autotest note** (`ds_b8_a1_level3_obs_20261226`): `drivingschool=A1_Level 3`
     stopped at the space in `main_autotest_read.c:852` (`while (*t > ' ')`) and matched `A1_Level 1`
     (`OBSERVE COMPLETE 13.95s`). Need underscore/substring matching or no-space query to target
     `A1_Level 3` directly.
   - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_radar_right_proof_20261226/`,
     `ds_b8_train_brno_20261226/`, `ds_b8_o11_meta_20261226/`, and `ds_b8_a1_level3_obs_20261226/`.
3. **CI:** `./scripts/ci_preflight.sh --mode quick` passed all 7 checks.

## UI grade display, replacement save, classifier matrix, `A1_Level_3`, and `O13` (2026-12-26)

Executed the `7e3b84f` follow-up unit:
- **UI integration** (`game/apps_lists.c:878`): `rows_drivingschool()` displays `[G %.2fs]` / `[P %.2fs]`
  from `ds_best_grade()` / `ds_best_time()` right beside each lesson title.
- **Replacement persistence** (`game/drivingschool.c`): `ds_prog_save()` writes to `<path>.tmp`,
  flushes and closes, then replaces the target through `plat_rename()`. Platform-specific crash and
  power-loss guarantees were not tested by this implementation check.
- **Pure deterministic classifier** (`ds_classify_attempt()` in `game/drivingschool.h`/`.c`):
  boundary matrix unit test passed **5/5** (`26.21→GOLD`, `26.22→PASS`, `27.22→PASS`,
  `27.23→FAIL`, `27.57→FAIL` at `ref=26.22, tol=1.00`).
- **Selector normalization** (`ds_find_by_name()`): treats `_` and `' '` interchangeably so
  `drivingschool=A1_Level_3` targets `A1_Level 3.ds` unambiguously (removed unused `ds_contains_ci`).
- **Targeted Wine verification** (`dist/rfpc_msvc`, `TMPDIR=/tmp`, `ENGINE_RC=0` on both):
  - **`A1_Level_3`** (`ds_b8_a1_level3_exact_20261226`, `3ANDERSTORP`, Lotus Elise):
    `rel=-0.100 ghost_imp=0 dis_obs=0 stats=1 tol=0.30s`; at `t=0.02s`:
    `ghost_t=-0.08s delta=+0.10s`.
  - **`O13`** (`ds_b8_o13_exact_20261226`, `nDonington`, BMW M Coupe):
    `rel=0.500 ghost_imp=3500 dis_obs=1 stats=0 tol=2.00s`; at `t=0.02s`:
    `ghost_t=0.53s delta=-0.51s`.
  - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_a1_level3_exact_20261226/`
    and `ds_b8_o13_exact_20261226/`.
- **CI:** `./scripts/ci_preflight.sh --mode quick` passed all 7 checks.

## `plat_rename` persistence fix & 2-process reload test (2026-12-26)

- **Fix (`game/drivingschool.c:444`):** replaced `remove(path); rename(tmp, path);` with
  `plat_rename(tmp, path)` (`MoveFileExW(..., MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED)`
  on Windows in `platforms/pc/src/platform/plat_pc_fs.c:478`; replacement rename on POSIX), removing
  the explicit delete-before-rename loss window. Failed close/replace cleans up via `plat_remove(tmp)`.
- **2-process persistence test:** verified across separate processes (`p1` → `p2`) that `FAIL`
  neither creates nor downgrades a grade, `PASS` saves & reloads (`27.100s`), slower `PASS`
  cannot worsen `best_time`, `GOLD` upgrades (`26.100s`), and no `.tmp` file remains.
- **Limits:** in-engine earned `PASS`/`GOLD` runtime capture and original GTR2 scoring/OBSERVE
  comparisons remain open. The two-process test does not establish power-loss durability or crash
  atomicity across supported filesystems; it records functional replacement/readback for its setup.
- **CI:** `./scripts/ci_preflight.sh --mode quick` passed all 7 checks.

## Title-key audit, `DisableObserve` enforcement, and per-kind peak impacts (2026-12-26)

1. **142-lesson corpus title-key audit** (read-only Python scan of all `.ds` files under
   `GTR2Steam`): **142** `.ds` files, **142** unique lowercase titles (**0 collisions**),
   **0** titles containing `=`, and **55** titles containing `,` (safe because
   `ds_prog_load()` splits on `=` before searching for `,` in the value portion).
2. **`DisableObserve` enforcement fix (`621b549`):**
   - **Before** (`ds_b8_o11_observe_dis_20261226`, `ENGINE_RC=0`): `drivingschool=O11 dsmode=observe`
     bypassed the UI-only check in `game/apps_input.c` and entered `OBSERVE` (`mode=1`) despite
     `dis_obs=1` (`ds: mode=1 start pose initialized at (-670.64 8.17 131.58)...`).
   - **Fix:** moved enforcement into `ds_start()` (`game/drivingschool.c`) so both UI and autotest
     paths refuse `DS_MODE_OBSERVE` when `disable_observe != 0`; updated `apps_input.c` and
     `main.c` refusal messages.
   - **After** (`ds_b8_o11_observe_refused_20261226`, `ENGINE_RC=0`):
     `ds: observe disabled for 'Basics - Overtaking - O11Overtaking on a straight line'`.
   - **Verified on rebuilt `621b549` (`ENGINE_RC=0` on all 3):**
     - `ds_b8_o11_obs_621b549` (`dsmode=observe`): refused (`ds: observe disabled ...` +
       `autotest: drivingschool lesson unavailable or observe disabled`, no start pose).
     - `ds_b8_o11_att_621b549` (`dsmode=attempt`): launches and evaluates normally
       (`mode=3 start pose initialized`, `t=0.08s delta=-0.23s`).
     - `ds_b8_o11_train_621b549` (`dsmode=train`): launches and tracks normally
       (`mode=2 start pose initialized`, `t=0.08s delta=-0.23s`, ungraded).
   - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_o11_observe_dis_20261226/`,
     `ds_b8_o11_observe_refused_20261226/`, `ds_b8_o11_obs_621b549/`,
     `ds_b8_o11_att_621b549/`, and `ds_b8_o11_train_621b549/`.
3. **Per-kind peak impact accumulators (`621b549`, addressing `92249e4`):**
   - Added `int li_kind` and `float imp_max[5]` (indexed by `PHYS_REC_*`) to `Car` in
     `game/physics_internal.h` and serialized both in `game/physics_resim.c`.
   - Added `phys_last_impact_kind()`, `phys_clear_impact_max()`, and clear-on-read
     `phys_take_impact_max(kind)` in `game/physics.h` / `game/physics_collision.c`
     (regenerated `game/physrp_names.h`).
   - This prevents a stronger `PHYS_REC_CAR` impact from masking a smaller
     `PHYS_REC_TRACK` / `PHYS_REC_IMMOVABLE` / `PHYS_REC_OBJECT` hit inside
     `coll_last_impact()`'s 0.25 s retention window. `ds_eval_impact()` now reads each kind
     independently, logs ignored car-only hits, and prints `(trk=... imm=... obj=... car=...)`
     on impact fail. Accumulators are cleared in both `ds_start()` and first-pose init in
     `ds_frame_tick()`.
   - Standalone mixed-contact unit test (`imp_max[5]`): **PASS (3/3)** — simultaneous
     `car=9000`, `track=4000`, `obj=1200` preserved independently; clear-on-read zeroes next
     tick; `phys_clear_impact_max()` drops stale pre-lesson impact.
   - **Live in-engine Wine impact verification (`621b549`, `ENGINE_RC=0` on both):**
     - **Wall-hit fail (`ds_b8_brno_wall_621b549`, `walldrive wallthrottle=1.0`):**
       `ds: verdict FAIL (impact 3932 > 3500 N s) kind=3 (trk=3932 imm=0 obj=0 car=0) 'Circuit Coaching - Brno - T41Sector 1'`
       (`kind=3` = `PHYS_REC_TRACK`).
     - **Clean follower non-regression (`ds_b8_brno_follow_621b549`, `dsfollow=1 steps=1`):**
       zero false impact fails; bit-for-bit same
       `ds: verdict FAIL (27.57s vs 26.22s, tol 1.00s) 'Circuit Coaching - Brno - T41Sector 1'`.
     - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_brno_wall_621b549/` and
       `ds_b8_brno_follow_621b549/`.
   - **Cone probe (`ds_b8_brno_conehit_621b549`, `walldrive wallthrottle=1.0 conehit`, `ENGINE_RC=0`):**
     `conehit: object -1 set down 25 m ahead at 0.3 km/h` (Brno has no matching cone object type),
     and `walldrive` repeated the live track-impact verdict:
     `ds: verdict FAIL (impact 3922 > 3500 N s) kind=3 (trk=3922 imm=0 obj=0 car=0)`.
4. **Fresh-process `MONITOR_SCHOOL` UI readback fixture & `ds_describe()` CRLF fix (`703fa13`):**
   - Pre-seeded `<run>/drivingschool.ini` (`T41Sector 1` `GOLD 25.88s`, `A1_Level 1` `PASS 14.50s`)
     in a fresh game process (`page=MONITOR_SCHOOL`, **fixture test — NOT player-earned**).
   - **Before (`ds_b8_ui_readback_621b549`):** `monitor_school.png` proved
     `[P 14.50s] Basics - Acceleration - A1_Level 1` renders in `rows_drivingschool()`, and exposed
     a CRLF bug in `ds_describe()` (`strpbrk(p, "\r\n")` left `\n` as a blank line after
     `<SET_FONT>`, resetting `skip_next` so raw `FT_LISTBOX_InPit`, `FT_LISTBOX_HEADER`,
     `FT_LISTBOX_BLUE_SMALL`, `FT_Standard_TEXT_SMALL` leaked into the description pane).
   - **Fix (`703fa13`):** consume `\r\n` together in `ds_describe()` (`game/drivingschool.c`),
     only clear `skip_next` on a non-empty line, and render `<STATUS>` / `<BESTTIME>` from
     `ds_best_grade()` / `ds_best_time()`.
   - **After (`ds_b8_ui_readback_703fa13`):** `monitor_school.png` shows zero leaked `FT_*`
     tokens, **`[P 14.50s] Basics - Acceleration - A1_Level 1`** in the list, and
     **`Status: PASS`** / **`Best Time: 14.50s`** in the description pane.
   - **Follow-up UI polish noticed in screenshot (not yet wired):**
     - `TECHNIQUE TOTALS: Challenges Completed: 0 / 7` and Gold Gear count `0` remain static
       (not yet wired to `ds_best_grade()`).
     - Description pane wraps mid-word (`As s` / `oon`, `spi` / `n`).
   - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_brno_conehit_621b549/`,
     `ds_b8_ui_readback_621b549/`, and `ds_b8_ui_readback_703fa13/`.
5. **First end-to-end earned `PASS` & fresh-process `MONITOR_SCHOOL` readback (`A1_Level_1`, 2026-12-26):**
   - **Standing-start root cause:** `A1_Level 1.ds` (`3ANDERSTORP`, Lotus Elise, `13.93s` target,
     `tol=2.00s`) begins at `Gear=(0)`.
     - `dsfollow=1` (`ds_b8_a1_earn_703fa13`) stayed in neutral at `8399 RPM`.
     - Original `dsfollow=3` (`ds_b8_a1_earn_m3_703fa13`, hardcoded Saleen `40/50/60/70 m/s`
       starting in 2nd) bounced on the 2nd-gear rev limiter at `36.15 m/s` and still finished
       **`16.63s vs 13.93s, tol 2.00s` (`FAIL`)**.
   - **Fix (test-only `dsfollow=3`, `game/drivingschool.c`):** shift from 1st gear (`g < 1 -> 1`)
     and upshift at `0.93 * phys_rev_limit()`.
   - **Step 1 — Earned `PASS` (no pre-seeded `drivingschool.ini`, `ds_b8_a1_earn_seq`, `ENGINE_RC=0`):**
     `ds: verdict PASS (14.83s vs 13.93s, tol 2.00s) 'Basics - Acceleration - A1_Level 1'`
     wrote `drivingschool.ini`: `Basics - Acceleration - A1_Level 1=1,14.833`.
   - **Step 2 — Fresh game process readback (`ds_b8_a1_earn_seq_step2_ui`, same `--run` dir):**
     `monitor_school_earned.png` shows **`[P 14.83s] Basics - Acceleration - A1_Level 1`** in
     the lesson list and **`Status: PASS`** / **`Best Time: 14.83s`** in the description pane,
     with zero leaked `FT_*` tokens.
   - **Step 3 note (`ds_b8_a1_earn_seq_step3_fail`, `ENGINE_RC=0`):** `dsfollow=2` stayed in
     neutral (`gear=0`) and did not reach a finish `FAIL` verdict; `drivingschool.ini` remained
     unchanged at `1,14.833` with no `.tmp` leftover.
   - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_a1_earn_703fa13/`,
     `ds_b8_a1_earn_m3_703fa13/`, `ds_b8_a1_earn_seq_step1/`, `ds_b8_a1_earn_seq_step2_ui/`,
     and `ds_b8_a1_earn_seq_step3_fail/`.
6. **Wet-weather lesson check (`A1_Level_7`), second-circuit earned `PASS` (`B1_Level_1`), and `FAIL`-after-`PASS` non-downgrade (2026-12-26):**
   - **`A1_Level_7` wet launch (`ds_b8_a1_l7_gold_try`, `3ANDERSTORP`, `WeatherMode=3`, `ENGINE_RC=0`):**
     confirmed `weather: session 7 ... Weather mode 3` with `ponds 270, holding water 270`;
     tracked `delta=+0.12s` through `t=8.05s`, then spun off in rain (`lat=-10.55m → +11.48m`,
     no verdict before `quitafter=25`).
   - **`B1_Level_1` earned `PASS` (`ds_b8_b1_l1_m3`, `3Magny`, Lotus Elise, `dur=17.78s`, `tol=2.00s`, `ENGINE_RC=0`):**
     `ds: verdict PASS (19.27s vs 17.78s, tol 2.00s) 'Basics - Braking - B1_Level 1'`
     wrote `drivingschool.ini`: `Basics - Braking - B1_Level 1=1,19.267`.
   - **`B1_Level_1` completed `FAIL` after `PASS` (`ds_b8_b1_l1_m3_fail_after_pass`, same `--run` dir, `dsfollow=2`, `ENGINE_RC=0`):**
     `ds: verdict FAIL (impact 5366 > 3500 N s) kind=3 (trk=5366 imm=0 obj=0 car=0) 'Basics - Braking - B1_Level 1'`;
     `drivingschool.ini` remained unchanged (`Basics - Braking - B1_Level 1=1,19.267`, original
     timestamp preserved, no `.tmp` leftover). Also serves as a second-circuit live
     `PHYS_REC_TRACK` impact fail proof.
   - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_a1_l7_gold_try/`,
     `ds_b8_b1_l1_m3/`, and `ds_b8_b1_l1_m3_fail_after_pass/`.
7. **Time-based `FAIL` (`B1_Level_2`) & `A1_Level_1` 1st-gear launch hold (2026-12-27):**
   - **Time-based `FAIL` (`ds_b8_b1_l2_timefail`, `3Magny`, `tol=1.00s`, `ENGINE_RC=0`):**
     `ds: verdict FAIL (19.27s vs 17.78s, tol 1.00s) 'Basics - Braking - B1_Level 2'`,
     no `drivingschool.ini` written (clean contrast with `B1_Level_1`'s `19.27s` `PASS` at
     `tol=2.00s`; distinct from impact `FAIL`).
   - **1st-gear launch hold in test-only `dsfollow=3` (`game/drivingschool.c`):**
     in `ds_b8_a1_earn_seq_step1`, wheelspin/clutch spike right after `in->select_gear = 1`
     triggered an immediate `1→2` upshift (`speed=8.98 m/s`, `gear=2`, `rpm=2120` at `t=2.02s`).
     Adding `g > 1 || speed >= 18.0f` before upshifting dropped `A1_Level_1`
     (`ds_b8_a1_l1_gold`, `ENGINE_RC=0`) from **`14.83s → 14.03s vs 13.93s`** (**`-0.80 s`**,
     **`+0.10 s`** from `GOLD`; wrote `Basics - Acceleration - A1_Level 1=1,14.033`).
   - Note: `t=2.02s` showed `thr=0.96` (slight lift) and `t=12.07s` showed `torque=-15.8`;
     still need one earned `GOLD` run (`<13.93s`) and post-`GOLD` retention verification.
   - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_b1_l2_timefail/` and
     `ds_b8_a1_l1_gold/`.
   - **Single-variable full-throttle follower probe (2026-12-27):** mode-3 ATTEMPT now commands
     full throttle when target speed is at least 1.5 m/s ahead; this changes only the test follower.
     On the same A1 Level 1 lesson, the 2.02 s sample changed from 12.15 to 12.26 m/s at a
     18.29 m/s target, and finish improved from 14.033 to **13.967 s**. The evaluator logged
     `PASS (13.97s vs 13.93s, tol 2.00s)` and the run-local store contains
     `Basics - Acceleration - A1_Level 1=1,13.967`; GOLD requires elapsed `<13.93 s`, so the
     result is still 0.037 s outside the boundary. At 12.07 s the full-throttle run had
     49.35 m/s versus a 51.36 m/s target, gear 4, 6841 RPM and +250.4 shaft torque (the previous
     run showed −15.8 at the same log interval). That supports the measured controller change,
     but does not identify a production physics defect. Host timeout `ENGINE_RC=124` occurred
     after the PASS was saved and before a clean `quitafter` exit; classify the verdict and
     persistence as observed, with process shutdown unclean. Stop this follower tuning here.
     Run log: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_a1_l1_throttle_20261227/`.
   - **Fresh-process readback of the earned faster PASS (same date):** reused that run directory
     in a separate port process with `page=MONITOR_SCHOOL`. The process exited cleanly by
     `quitafter`; its screenshot visibly shows `[P 13.97s] Basics - Acceleration - A1_Level 1`,
     `Status: PASS`, `Best Time: 13.97s`, `Challenges Completed: 1 / 7`, and Gold Gear `0`.
     This confirms the 13.967 s ATTEMPT result persisted and the UI reads it back after relaunch;
     it does not establish GOLD. Capture: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_a1_l1_readback_20261227/`.
8. **Original GTR2 screenshot ground truth & canonical `TECHNIQUE TOTALS` wiring (`415ee40`, 2026-12-27):**
   - **Original GTR2 pixel verification** (`ds_b8_original_ui/school_page2.png` and
     `brno_challenges.png`):
     - `Pass: Reach the goal no more than 1 second behind the instructor` and
       `Gold Gear: Beat the instructor to the goal line` — matches `ds_classify_attempt()`.
     - `CAREER TOTALS` (`school_page2.png`): `Challenges Completed: 0 of 142` and Gold Gear `0`
       across all 20 categories.
     - `TECHNIQUE TOTALS` (`brno_challenges.png`): `Challenges Completed: 0 / 7`
       (`APP_TEXT_TECHNIQUEPASS`) and Gold Gear `0` (`APP_TEXT_TECHNIQUEGOLD`) for the **selected
       category**.
   - **Canonical implementation (`415ee40`):** added `ds_category_totals(index, &p, &g, &n)`
     (`game/drivingschool.h`/`.c`) derived live from `ds_best_grade()` (zero separate mutable
     counters); wired `APP_TEXT_TECHNIQUEPASS` and `APP_TEXT_TECHNIQUEGOLD` in
     `game/apps.c` / `game/apps_draw.c`.
   - **Visual verification (`ds_b8_totals_ui_415ee40`, pre-seeded UI fixture — NOT player-earned):**
     with `A1_Level 1=GOLD (13.50s)`, `A1_Level 2=PASS (14.50s)`, and
     `Brno T41Sector 1=GOLD (25.88s)`, `monitor_school_totals.png` displays:
     - **`[G 13.50s] Basics - Acceleration - A1_Level 1`** and
       **`[P 14.50s] Basics - Acceleration - A1_Level 2`**
     - **`Challenges Completed: 2 / 7`** (correctly excludes Brno)
     - **Gold Gear: `1`** (correctly excludes `A1_Level 2` PASS and Brno GOLD)
     - **`Status: GOLD`** / **`Best Time: 13.50s`** in the detail pane.
   - Durable evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_totals_ui_415ee40/`.
   - **CI:** `code_quality --check` passed (`long_functions: 0`).
9. **142/142 corpus audit of `GhostRelativeTime != 0` & Gold margin rule (2026-12-27, read-only):**
   - Cross-tabulating all 142 `.ds` + `.txt` lesson pairs revealed an **exact 142/142 partition (0 mismatches)**:
     - **101/142 lessons** (`GhostRelativeTime == 0.0`):
       - `Pass:` *"Reach the goal no more than {1|2} second(s) behind the instructor"*
       - `Gold Gear:` *"Beat the instructor to the goal line"*
       - Formula implied by corpus: `PASS` = `elapsed <= ref + tol`, `GOLD` = `elapsed < ref`.
     - **34/142 lessons** (`GhostRelativeTime < 0.0`, incl. **33 lessons using `-0.000001` sentinel** and `A1_Level 3` using `-0.1001`):
       - `Pass:` *"Beat the instructor to the goal line"* / *"Reach the goal before the instructor"*
       - `Gold Gear:` *"Beat the instructor to the goal line by `<tol>` seconds"*
       - Formula implied by corpus: `PASS` = `elapsed <= ref`, `GOLD` = `elapsed < ref - tol`.
     - **7/142 lessons** (`GhostRelativeTime > 0.0`: `O11..O12` `+0.3`, `O13..O17` `+0.5`):
       - `Pass:` *"Beat the instructor to the goal line"*
       - `Gold Gear:` *"Beat the instructor to the goal line by `<tol>` seconds"*
       - Formula implied by corpus: `PASS` = `elapsed <= ref`, `GOLD` = `elapsed < ref - tol`.
   - Regex verification of every `"by X seconds"` value against `LineTimeTolerance` matched **142/142 (0 mismatches)**, including word numbers (`"one"`=1.0, `"two"`=2.0).
   - **Important:** `ds_classify_attempt()` was **NOT** changed yet per `docs/MISSION.md` `2026-12-26q` — this is recorded as a 142/142 corpus-derived finding/hypothesis awaiting original GTR2 runtime verification (especially `elapsed == ref`, `GhostRelativeTime = -0.1001` on `A1_Level 3`, and `+0.3`/`+0.5` on `O11..O17`).
10. **Still open:**
   - Separate live `PHYS_REC_OBJECT`, `PHYS_REC_IMMOVABLE`, and `PHYS_REC_CAR` runtime probes in
     Wine (only `PHYS_REC_TRACK` triggered in the Brno wall-hit test).
   - In-engine earned `PASS`/`GOLD` runtime verdict and fresh-game-process lesson-list `[G]`/`[P]`
     readback.
   - Original GTR2 scoring (`ATTEMPT` tiers and `GhostRelativeTime` effect) and `OBSERVE`
     parity under AL1.
   - `SuggestedStats` and `MaxGhostCollisionImpulse` behavioral consumers (deferred until
     original semantics/ghost contact source are established).

   **Object-probe qualification:** the earlier `ds_b8_brno_conehit_621b549` run is not a live
   `PHYS_REC_OBJECT` observation. Its log records `conehit: object -1 set down 25 m ahead at
   0.3 km/h`; no cone was created and no object collision occurred. The same run's DS verdict
   was the already-established track hit (`kind=3`, `trk=3922`, `obj=0`, `imm=0`, `car=0`).
   Do not count the conehit test word as object-kind coverage. A future probe needs to prove
   successful object creation and a nonzero object-kind accumulator before judging the lesson
   threshold behavior. Raw run: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_brno_conehit_621b549/log.txt`.
   A read-only content check found why this Brno setup is unsuitable: the track's `.trk` has no
   `ConesWithShadows` instances, while Imola's `.trk` has `ConesWithShadows00..07` marked
   `CollTarget=True`, and Monza's `JnMonza.trk` has `CONEJ01..04` marked `CollTarget=True`.
   These are candidate locations only; static collidable meshes do not prove that the runtime
   exposes a droppable `OBJ_CONE`. A follow-up must assert `objects_test_drop() >= 0` and then
   observe the impact kind before interpreting any result.
   **Imola runtime checks (2026-12-27):** on `4Imol`, 0 AI, Saleen S7-R, the full-throttle
   `race drive rfmap walldrive conehit quitafter=45` arm reached `Race begins`, hit the track by
   3.5 s and entered crash-track relocation. At 4.0 s, `conehit` logged `object -1` (0.6 km/h).
   That failure was not evidence that Imola lacks runtime cones: the track summary reported
   `objects 8 (cones 8)`, but the fast arm put its 25 m drop point beyond valid ground.

   The discriminating retry added `wallthrottle=0.25`. It reached the same race on the NVIDIA
   GeForce GTX 1060 (Vulkan 1.4.312, driver 580.196.11), selected object 0 and placed it 25 m
   ahead at 37.8 km/h. It stayed asleep through 4.75 s, then at 5.00 s was awake and moving at
   10.47 m/s; the player `phys_last_impact` sample was 12 N s, 0.24 s old. This is evidence that
   the diagnostic reached and moved a runtime cone, consistent with a contact. It is **not yet a
   `PHYS_REC_OBJECT` accumulator observation**: this non-Driving-School test logs no impact kind,
   and no lesson verdict. Next use this safe-speed setup with a diagnostic that reads the
   per-kind object accumulator without consuming it before `ds_eval_impact()`.

   First launch attempt used stale display `:90` and failed before window creation (`nodrv`); a
   fresh Xvfb `:91` made the run succeed. Build under test: MSVC `rfpc_msvc`, source `415ee40`
   (subsequent commits were documentation-only). Successful run log:
   `${TMPDIR:-/tmp}/open-gtr2/ds-cone-imola.HhMIXf/log.txt`.

11. **Non-consuming impact-kind diagnostic and Imola runtime follow-up (2026-12-27):**
   - `game/main_drive_tests.c`'s existing `conehit` diagnostic now logs
     `phys_last_impact_kind()` with `phys_last_impact()`. The kind accessor does not consume the
     per-kind accumulators. The line buffer was increased to 240 bytes for the added field.
   - Built with `scripts/build_pc_msvc_full.sh --mode normal --jobs 1 --out
     dist/rfpc_msvc_dsprobe`: **354/354 game/platform objects passed**, link exit 0, staged 9,041,408-byte
     executable. Existing `/FORCE` link warnings remain in the builder output and did not prevent
     the link. Build log: `${TMPDIR:-/tmp}/open-gtr2/evidence/msvc_full_normal_20261227-011130.log`.
   - Safe-speed ordinary race (`4Imol`, Saleen S7-R, 0 AI, `wallthrottle=0.25`, `walldrive
     conehit`, Xvfb `:91`) placed object 0 at 37.8 km/h. At t=5.00 s the object was awake and
     moving 8.42 m/s; the contemporaneous last impact was 12 N s, kind **2** (`PHYS_REC_OBJECT`),
     0.03 s old. At t=5.25 s it was still moving 10.66 m/s and last impact kind remained 2.
     Renderer: NVIDIA GeForce GTX 1060, Vulkan 1.4.312, NVIDIA 580.196.11. Run log:
     `${TMPDIR:-/tmp}/open-gtr2/ds-cone-kind.NnqrK5/log.txt`.
   - Stock lesson ATTEMPT (`Ta2Lap Challenge, Level 1`, `TrackName=4Imol`, Ferrari 360 Modena,
     `MaxTrackCollisionImpulse=3500`, same safe throttle plus `conehit`) loaded correctly. It
     placed object 0, but the object remained asleep through the probe. Logged hits were kind 3
     (`PHYS_REC_TRACK`), up to 123 N s; no object-kind contact and no impact verdict occurred.
     This is a valid test-driver lesson attempt but not object-threshold evidence. The 25 m drop
     point misses the lesson follower's trajectory; add a configurable drop distance or otherwise
     place the cone on the observed player trajectory before rerunning. Run log:
     `${TMPDIR:-/tmp}/open-gtr2/ds-attempt-cone.u79iHn/log.txt`.
12. **Configurable cone distance and follow-up probe (2026-12-27):**
   - Added `conehitdist=F` to the existing test-only diagnostic, with a 25 m default and a
     `(0, 50]` m accepted range. The setting is parsed from `autotest.txt` and is logged with
     the drop. The `conehit` switch uses exact whitespace-delimited token matching so the
     parameter by itself does not enable the diagnostic. Existing 25 m runs retain their
     previous behavior.
   - The first release cross-build exposed a pre-existing direct dependency in
     `game/drivingschool.c`: `settings_value()` was used without including `settings.h` (Zig
     rejected the implicit declaration). Added the direct include and made the file header
     comment avoid the `/*` sequence embedded in the old `*.dst` pattern. The retry completed
     the 155-step release build and linked `dist/rfpc/rfpc.exe` successfully. After tightening
     the exact-token handling, the incremental release rebuild also passed (20 steps, link 0).
   - On the stock Imola ATTEMPT, `conehitdist=5` placed object 0 at 32.5 km/h and the object
     became awake/moving, but sampled player impacts stayed kind 3 (`PHYS_REC_TRACK`); no
     object-kind sample or lesson impact verdict appeared. Run:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-attempt-cone-short.DMgMZB/log.txt`.
   - At `conehitdist=1`, object 0 was placed at 32.1 km/h. At probe t=4.25 s the object was
     awake/moving at 2.52 m/s and `phys_last_impact()` reported 8 N s, kind 2
     (`PHYS_REC_OBJECT`), 0.49 s old. At t=4.50 s the latest impact had changed to 273 N s,
     kind 3 (`PHYS_REC_TRACK`). No impact verdict occurred; the object sample is far below the
     lesson's 3500 N s threshold. This proves a live lesson-mode object contact, not threshold
     behavior. Run:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-attempt-cone-near.4c4Y7i/log.txt`.
   - A preliminary 1 m run with `quitafter=16` exited before the t=4 s cone drop, so it is not
     evidence about contact. The completed 1 m run used `quitafter=45`; its ATTEMPT follower
     remained far behind the 114.10 s lesson at the end, and no timing verdict was expected.
     This probe was intentionally bounded to impact kind, not follower success.
13. **Natural car-contact discriminator (2026-12-27):**
   - Ran an ordinary Imola race with one AI opponent, `walldrive wallthrottle=0.25`, and
     `conehitdist=1`. The race began with one AI; object 0 was placed at 32.6 km/h and produced
     kind-2 object samples. Later samples were track-kind. No `kind=1` (`PHYS_REC_CAR`) sample
     appeared in the complete probe window. This is a valid negative result for this natural
     setup only; it does not test or disprove car classification. Run:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-car-kind.hKFnM5/log.txt`.
   - The `walldrive` straight-ahead arm does not create a controlled player/AI encounter. Next
     car probe needs a controlled overlap or another measured contact setup; the existing
     `aihit` word strikes AI 0, not the player's car, so it is not sufficient by itself.
14. **Controlled player/AI contact probe (2026-12-27):**
   - Added test-only `carprobe` (used with `walldrive` and at least one opponent). At t=4 s it
     reads AI 0's live pose, puts the player 2 m ahead along AI 0's heading, and logs the
     player's latest impact kind without consuming per-kind accumulators.
   - The first exact-pose attempt produced only `PHYS_REC_TRACK` (peak latest sample 1890 N s).
     The player was stationary at the AI pose while AI 0 was moving at 31.07 m/s, so exact
     overlap was too brief to establish a car contact.
   - The 2 m-ahead refinement produced kind 1 (`PHYS_REC_CAR`) at t=4.25 s with a signed latest
     impulse of -909 N s, then -111 N s at t=4.50 s. Later samples changed to kind 3
     (`PHYS_REC_TRACK`). These signed latest-impact values are not the per-kind positive peak
     accumulator used by the lesson evaluator. The probe establishes live car-kind
     classification only; it does not test lesson threshold exclusion or mixed-contact
     retention. Run:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-carprobe-ahead.dJRVWJ/log.txt`.
   - This controlled setup is the replacement for the natural one-opponent discriminator in
     section 13; that earlier negative result remains valid only for its natural setup.
   - The release cross-build passed after adding the probe (35 steps); the 2 m-ahead refinement
     rebuilt and linked successfully (21 steps). Runtime logs are in the path above. The
     first exact-pose run is at `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-carprobe.u33iMr/log.txt`.
15. **Static immovable-contact candidate review (2026-12-27):**
   - The live classifier in `game/physics_collision.c` assigns track kind when `q->ter` exists
     with `dry > 0`; otherwise, absent a car or free object, it assigns
     `PHYS_REC_IMMOVABLE`. Thus a trackside collidable mesh is only a candidate until its
     runtime collision record is observed.
   - Read-only inspection of the installed Imola track descriptor found `Barrier01` at
     `GameData/Locations/Imola/4Imol.trk` with `CollTarget=True`, `HATTarget=False`, and
     `ShadowReceiver=True` (the same pattern continues through the numbered Barrier instances).
     HAT exclusion does not establish the collision record's terrain pointer or dry value.
   - Next: recover a Barrier instance's world pose from the port's scene survey/GMT data, place
     the car at a measured approach point, and use `carprobe`'s non-consuming kind log (or a
     small generalized static-contact probe) to verify kind 4. No immovable runtime contact is
     claimed yet.
   - Strategy check: the existing `tracksurvey` report records instance/mesh collision status
     and triangle counts near AIW/grid/pit places, but does not expose each instance's world
     pose. It cannot by itself supply a Barrier approach point. A targeted scene-pose diagnostic
     or a GMT survey that resolves world-space collision vertices is needed; do not infer a
     pose from `CollTarget`/`HATTarget` flags alone.
16. **Barrier first-mesh-origin placement (2026-12-27; inconclusive):**
   - Added a narrow scene query for a named loaded instance's first-mesh posed origin and
     collidable flag, plus `immprobe=NAME` to place the player there and log latest impact kind.
     Release cross-build passed (164 steps).
   - `immprobe=Barrier01` found the instance and reported `collidable=1`, but its first-mesh
     origin was `(0,0,0)`. The player placed there logged kind 2 with 0 N s, then later kind 3
     with 3806 N s. No kind-4 sample appeared. Since this is only the mesh origin and not its
     collision vertex bounds, neither sample is attributable to Barrier01. The arm is not an
     immovable-contact result. Run:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-immprobe.LldEP0/log.txt`.
   - The attempted all-vertex bounds placement and its no-contact result are recorded in
     section 17; use transformed collision-face geometry before interpreting
     `PHYS_REC_IMMOVABLE`.
   - Survey-path check: `gmtsurvey` writes material and stage records from
     `gmt_survey_material()`; a narrow Barrier01-only bounds line was added at the track-loader
     join. The resulting bounds are documented in section 17. They include render-mesh vertices
     and did not produce a contact placement, so the next diagnostic must use the collision
     triangle list and a face normal.
17. **Barrier render-mesh AABB placement (2026-12-27; no contact):**
   - The targeted census reported 439 transformed Barrier01 vertices with bounds
     `lo=(-118.203,-28.453,329.149)`, `hi=(306.421,-24.952,410.526)`. The bounds were computed
     from all primitive vertices after applying the scene request pose, not from a selected
     collision face.
   - The runtime probe placed the player at the AABB center `(94.11,-26.70,369.84)` and
     reported `collidable=1`. The wall follower drove through approximately x=92 to x=173
     while z moved from 370 to 357; all latest-impact samples from game t=4.00 through 8.75 s
     remained `0 N s kind=0`. The run exited with rc=0. Raw log:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-immprobe-bounds.e96gHe/stdout.txt`.
   - This is a failed contact placement, not evidence that Barrier01 is absent from collision
     or that its runtime kind is not immovable. The render-mesh AABB is too broad to identify a
     physical surface and normal. The loader's authoritative collision list is `GmtMesh.tris`
     consumed by `tri_append_mesh`; next derive transformed face candidates from that list and
     approach a vertical face centroid from its normal side. No kind-4 result is claimed.
18. **Barrier01 transformed collision-face contact (2026-12-27; classified TRACK):**
   - The first candidate selector handled only an explicit `GmtMesh.tris` array. On Imola's
     Barrier01 that array was absent, while `tri_append_mesh()` uses primitive index triples as
     its fallback. The first run logged `instance Barrier01 pose unavailable`; it was not a
     contact test. The selector now mirrors both branches of `tri_append_mesh()`.
   - The resulting largest near-vertical face near mesh mid-height had centroid
     `(21.87,-27.00,408.19)` and normal `(-0.01,-0.00,-1.00)`. The probe placed the car's
     position point 3 m along that normal and aimed it toward the face. At t=4.00 s there was no
     impact; by t=5.75 s, the latest record was a fresh `66 N s`, kind 3, age `0.12 s`, local
     point approximately `(0,0,-2.44)`. Subsequent fresh samples stayed kind 3 (56–66 N s,
     ages 0.00–0.26 s) while the car was held against the face. The run exited cleanly (rc=0).
     Raw log: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-immprobe-face.b2lu1m/stdout.txt`.
   - This is positive evidence of contact with the selected Barrier01 face and `PHYS_REC_TRACK`
     classification. It also confirms `HATTarget=False` does not imply a null/dry-zero terrain
     pointer for collision records. It does not establish `PHYS_REC_IMMOVABLE`; search for a
     collidable face whose mapped terrain is absent or has `dry <= 0`, then use the same normal
     approach and require a fresh impact sample before classifying it.
19. **Second Barrier family sample, Imola Barrier08A (2026-12-27; also TRACK):**
   - Generalized the targeted face selector to named `Barrier*` instances and selected
     Barrier08A's near-vertical face at `(-8.29,3.26,-15.93)`, normal `(0.71,0,0.71)`,
     approaching from `(-6.17,3.25,-13.81)`. The instance reported `collidable=1`.
   - At t=7.50 s the probe recorded a fresh 780 N s kind-3 impact, age 0.22 s, local point
     `(0.98,0,-2.34)`. Follow-up samples remained kind 3 at 49–56 N s with fresh ages. The run
     exited cleanly. Raw log:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-immprobe-barrier08a.r73uZr/stdout.txt`.
   - This independently confirms the visible Imola Barrier family is not a useful immovable
     candidate. Next switch candidate class to invisible collision-only meshes or use a track
     survey that identifies collidable faces with no positive-dry terrain before another runtime
     placement. Do not spend further placements on the same Barrier family.
20. **Imola hidden collision-only Barrier30 (2026-12-27; still TRACK):**
   - A read-only SCN block scan found `Barrier30` as the only `Render=False, CollTarget=True`
     non-trigger instance among the inspected matches. The targeted selector was generalized to
     `Barrier*` names, then the same 3 m normal-guided approach was run against Barrier30.
   - The selected face was `(465.13,-10.10,278.52)`, normal `(-0.66,0,0.75)`, approach start
     `(463.15,-10.10,280.77)`, `collidable=1`. Fresh kind-3 impacts occurred at t=6.75 s
     (`89 N s`, age 0.08 s), t=8.50 s (`12452 N s`, age 0.09 s), and afterward. Run exited
     cleanly. Raw log:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-immprobe-barrier30.xlZe5h/stdout.txt`.
   - A hidden collision-only instance can still map to positive-dry terrain. Barrier30 is not a
     kind-4 candidate. The next useful step is a survey of collidable triangle material→terrain
     mappings (including `dry`) so runtime placement is reserved for a face predicted to classify
     as IMMOVABLE; do not continue testing Barrier instances.
21. **Imola collision material→terrain census (2026-12-27; no dry-zero candidate):**
   - Added `C` census rows for each unique material on every loaded `CollTarget` mesh. Each row
     records the instance, GMT, material, internal terrain index, and that terrain's `dry` value.
     Correctly convert `terrain_for()`'s array index to the public terrain number (`2 + index`)
     before looking up `TrackTerrain`; the first census attempt omitted this offset and its
     `terrain=none` rows are invalid, not content evidence.
   - The corrected Imola survey emitted 857 collision-material rows. **None** had
     `terrain=none` or `dry=0.000`. Barrier01 materials map to terrain 0, `dry=1.000`; the
     surveyed `GRASS*` materials map to terrain 1, `dry=0.600`. The runtime log confirms the
     install has no `TerrainDataFile` and uses the documented name-classified fallback.
   - Raw corrected survey:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-collision-terrain-survey.yLWTZH/gmtsurvey.txt`.
     Because the fallback classifier maps all material names to one of its positive-dry terrains,
     another static Imola collider is unlikely to produce kind 4. Next trace other collision
     record sources and the original terrain rule; continue the planned mixed-contact accumulator
     sequence independently. Do not interpret the first, offset-bugged census as a finding.
22. **Impact-record source tracing and Imola conclusion (2026-12-27):**
   - `physics_collision.c` sets a record's `ter` only for a non-car static track feeler
     (`!o && sign < 0 ? pass->th[i].terrain : 0`); detached/free objects instead carry `q->obj`,
     and rival contacts carry `o`. The final kind decision checks car, then object, then
     `q->ter && q->ter->dry > 0`, with IMMOVABLE as the remaining case. Therefore a static
     collider with an absent or nonpositive-dry terrain is the concrete kind-4 candidate.
   - In this installed GTR2 copy, the no-TDF fallback maps materials by name to terrains whose
     observed dry values are positive. Combined with the corrected 857-row Imola census, the
     stock Imola fixed collision mesh set has no candidate for kind 4 under the port's current
     mapping. This is an environment/content finding, not evidence that the classifier branch is
     wrong or unreachable on every supported track.
   - Next continue the planned mixed-contact runtime sequence (car/object followed by track,
     checking the independent per-kind maxima), then investigate an owned track with an explicit
     TDF or a specific unmapped/nonpositive-dry collision material for live IMMOVABLE evidence.

23. **Mixed car→track accumulator sequence (2026-12-27; port-side PASS):**
   - The first extended 2 m-ahead run captured `car=3385`, `object=28`, and `track=2217 N s` at
     t=5.50 s, then `car=0`, `object=0`, and `track=16098 N s` at t=9.00 s after Barrier30
     contact. It showed independent retention but did not establish a car peak above the 3500 N s
     lesson threshold. That attempt hit the external runtime timeout before its clean-exit marker,
     so it is tuning evidence only.
   - Tightened the test-only `carprobe` placement from 2 m to 1 m ahead of AI 0. The repeat logged
     a player/AI contact incident and, at t=5.50 s, read per-kind maxima `car=10463`, `object=0`,
     `track=4310`, `immovable=0 N s`. The car peak is above the 3500 N s lesson threshold.
   - At t=6.00 s the player was placed 3 m along the selected Barrier30 face normal. Fresh
     kind-3 contacts followed; the peak reached 16960 N s. At t=9.00 s, the second consuming
     checkpoint read `car=0`, `object=0`, `track=16960`, `immovable=0 N s`. The later track
     threshold-sized maximum remained independently visible after the stronger car-kind maximum
     was read and cleared. This validates the port's per-kind accumulator path in a race harness;
     it does not validate the original game's collision semantics or produce a Driving School
     verdict.
   - Run exited cleanly (`quitafter: clean exit requested`, runtime rc=0). Full output:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-mixprobe-near.2tdsnr/stdout.txt`; game log:
     `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds-mixprobe-near.2tdsnr/log.txt`. The release
     cross-build after the 1 m test-only placement edit passed (210 build steps).
   - A separate 45 s attempt ended around simulated t=8.50 s, before the t=9.00 checkpoint; it
     established no second-phase result. Extending the bounded race timeout produced the complete
     sequence above. A later static audit found no statically identified stock track/material
     candidate for live `PHYS_REC_IMMOVABLE` (§26); do not repeat the mixed-contact sequence.

24. **Driving School persistence identity census (2026-12-27; read-only):**
   - The persistence key is the generated display title, `category - lesson stem`; lookup and
     update compare it case-insensitively (`game/drivingschool.c`, `ds_prog_record`,
     `ds_best_grade`, `ds_best_time`). A direct scan of all 142 owned `.ds` files generated the
     same title form and found 142 case-folded unique keys, with no collisions. The longest is
     61 bytes, below the 128-byte stored-title capacity.
   - This closes the current-corpus collision check. It does not establish stability across
     content renames, category moves, or user-created lessons; those would leave old title-keyed
     records orphaned. No stable ID migration is justified for this corpus by collision evidence.

25. **Persistence replacement source review (2026-12-28; static evidence only):**
   - `ds_prog_load()` opens only `<port_dir>/drivingschool.ini`; it never reads or promotes the
     sibling `.tmp`. A stale temporary file is therefore ignored by the current loader.
   - `ds_prog_save()` writes the sibling temporary file, checks `fclose()`, calls `plat_rename()`,
     and removes the temporary file when close or rename reports failure. The destination is not
     explicitly removed before replacement. `plat_rename()` in the Windows PC layer uses
     `MoveFileExW(..., MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED)` and reports the API
     result.
   - This is source-level control-flow evidence, not a failed-replacement test. No fault injection
     established whether a failed `MoveFileExW` leaves the old destination intact on every
     supported filesystem; `fflush()`'s return is also not checked directly. The successful
     two-process Wine fixture remains the runtime evidence. Neither filesystem-crash nor power-loss
     durability has been tested. No failure harness was added because there is no observed failure
     or declared crash-durability guarantee to support it.

26. **Stock track terrain candidate audit for `PHYS_REC_IMMOVABLE` (2026-12-27; read-only):**
   - `game/physics_collision.c` sets a collision record's `ter` for non-car static track feelers;
     detached/free objects and rival contacts are tagged separately. Both impact-kind assignment
     paths classify a static record as `PHYS_REC_TRACK` when `q->ter && q->ter->dry > 0`, and use
     `PHYS_REC_IMMOVABLE` for the residual case (no terrain pointer or nonpositive dry value).
   - The installed GTR2 `GameData/Locations` tree contains 34 track GDB files and no `.tdf` files.
     A case-insensitive search of its GDB/TRK/SCN files found no `TerrainDataFile` or `.tdf`
     reference. This is a static inventory of that installed tree, not a statement about other
     game versions, mods, archives, or runtime-loaded content.
   - `game/track_gdb.c`'s no-TDF fallback maps material names to road/default, grass, gravel/sand,
     or kerb/rumble entries, with dry values 1.0, 0.6, 0.55, and 0.95 respectively. Unknown and
     empty material names map to the positive-dry default as well. Therefore this audit identified
     no static stock-content route to the absent/nonpositive-dry predicate; it does not exclude a
     runtime missing pointer, a different content package, or a future fallback change.
   - Do not run the same barrier-contact scan across the remaining stock tracks without new
     evidence. The useful next step for this branch is to establish the residual classifier path
     through a controlled source/fixture check, or resume live evidence only after locating a
     concrete absent/nonpositive-dry terrain source. Original collision threshold semantics and
     other B8 score/lifecycle cases remain open independently.

27. **Collision-query injection seam for the residual classifier (2026-12-27; source review):**
   - `game/physics.h` exposes `PhysTrackQuery` and `phys_set_track_query()`. The callback receives
     the current feeler endpoints and fills `PhysFeelerHit` records; `coll_meet_track()` uses it
     in place of `track_feelers()` when installed. This is a deterministic seam for supplying a
     static track hit without searching or driving another stock barrier.
   - A useful fixture must create a real positive-impulse `CollRec` from a hit whose terrain is
     null or has `dry <= 0`, then verify both `phys_last_impact_kind()==PHYS_REC_IMMOVABLE` and
     the corresponding per-kind maximum. It should include a positive-dry control that reports
     `PHYS_REC_TRACK`; a zero-impulse or unconsumed hit would not exercise `coll_impulses()`.
   - This is an untested harness design, not runtime evidence. The callback's global lifetime and
     the physics reset/cleanup needed to isolate it still need inspection before implementation.
   - Follow-up lifecycle trace: an active race installs `track_feelers_game` in
     `race_session.c`; session teardown clears the callback to null. Although the setter has no
     getter, the normal active-race callback is a named public function, so a fixture can restore
     it explicitly after the injected phase. It must do so before any subsequent physics step; do
     not leave a synthetic callback installed for the rest of the session.

28. **Terrain-source trace for the residual classifier (2026-12-27; source review):**
   - `track_ground.c:feeler_grid()` and `track_feelers_game()` assign every accepted static
     collision hit `terrain_of(tag)`. `terrain_of()` returns a non-null positive-dry default
     terrain for an invalid tag. Thus ordinary track-query hits do not naturally deliver a null
     terrain pointer through this path; the meaningful content-driven residual case is a valid
     terrain whose `dry` is nonpositive.
   - `track_gdb.c:ter_commit()` zero-initializes each `[FEEDBACK]` terrain and sets `dry` only
     when a `Dry=` token is present. `terrain_for()` binds a matching `Materials=` prefix to that
     terrain index, `track_build.c:tri_append_one()` stores the index on the collision triangle,
     and the feeler path resolves it back without replacing a valid zero-dry terrain. Therefore
     a TDF `[FEEDBACK]` block with a matching collision material and omitted `Dry=` (or explicit
     zero) is a concrete source-level route to `PHYS_REC_IMMOVABLE`. This is a port-source
     conclusion, not evidence that original GTR2 uses the same rule or that any installed stock
     track contains such a block.
   - A read-only search of the available RF1Vanilla `GameData/Locations/*.tdf` files found no
     literal `Dry=0`; their observed explicit dry values are positive or variable-backed. GTR2's
     installed Locations tree has no TDF, so no already-installed runtime candidate was found.
   - No fixture or runtime run was performed. The `PhysTrackQuery` injection seam remains the
     bounded next source/fixture route: supply a non-null zero-dry `TrackTerrain` and a positive-dry
     control, then produce a positive impulse before checking latest impact kind and per-kind
     maxima. Keep original collision-threshold parity and live content evidence open.
5. **CI:** `./scripts/ci_preflight.sh --mode quick` passed all 7 checks.


## O13 known-margin ATTEMPT result (2026-12-27)

A one-shot port test-driver ATTEMPT used the stock O13 lesson (`GhostRelativeTime=+0.5`,
`LineTimeTolerance=2.00 s`) with the existing test-only `dsfollow=3` mode and no follower/source
tuning. The exact run used `drivingschool=O13`, `dsmode=attempt`, and `drive`; it loaded the BMW M
Coupe on nDonington and completed in 39.133 s against the 38.70 s lesson reference. The port
reported `PASS (39.13s vs 38.70s, tol 2.00s)` and saved
`Basics - Overtaking - O13Overtaking through a series of corners, part 1=1,39.133`. This does
not earn GOLD. The corpus-derived original rule for nonzero `GhostRelativeTime` predicts PASS only
at or before the reference and GOLD faster by tolerance, but remains a text-derived hypothesis
awaiting original GTR2 runtime validation. This observed port PASS 0.433 s after the reference
shows the port's current classifier behavior; do not present it as original parity or change the
classifier from this comparison.

An initial attempt omitted the autotest `drive` word: the lesson loaded but no attempt verdict was
produced, so that run was stopped and excluded. The corrected attempt was run under the repository
runtime lock. It saved the PASS record before the app was terminated with `ENGINE_RC=143` to avoid
leaving an idle process; no clean shutdown is claimed. The raw `autotest.txt`, log, and saved store
are under `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ds_b8_o13_gold_attempt_20261227/`. Earned GOLD
and post-GOLD retention remain open; stop follower tuning absent a concrete controller cause.

### Fresh-process monitor probe (2026-12-27)

The saved store was then reopened by a fresh port process under Wine using the correct separate
game-root and run-root arguments. `MONITOR_SCHOOL` opened and the port scanned all 142 lessons,
but its default selected row remained `Basics - Acceleration - A1_Level 1`; the visible detail
panel said `Status: Not completed`, and the selected category showed `Challenges Completed: 0 / 7`.
The saved file still contains O13 grade 1 / 39.133 s. This is not an O13 UI readback: the monitor
page test word opens the page but does not select the `drivingschool=` lesson, which is consumed
by the direct lesson-start path. O13 is sorted row index 43. Forty-three simulated keyboard Down
taps left the visible selection unchanged. Follow-up source review found that `menus_press()`
calls `apps_move()` only for `frame->pressed` pad-direction bits (`game/main.c:1427–1434`); the
PC keyboard is read separately and does not synthesize those pad bits (`plat_pc_input.c:832–840`).
Thus the keyboard taps were not a valid test of the list's d-pad selection path. Do not claim
that O13's saved result is visible until its row is selected through a supported menu input.

The fresh process was terminated after capture, so clean shutdown is not claimed. The screenshot,
saved store, and monitor log are retained at
`../open-gtr2-evidence/ds_b8_o13_pass_ui_probe_20261227/` (the screenshot SHA-256 is in that
folder's README). Initial keyboard taps did not exercise the d-pad selection path. The first mouse
attempts used a wrong scrollbar target or a malformed XTest call and are retained as inconclusive.
A corrected XTest sequence advanced the lesson-list scrollbar, selected the O13 row, and captured
the fresh process. The UI displayed `[P 39.13s]`, `Status: PASS`, `Best Time: 39.13s`, category
total `1 / 7`, and Gold Gear `0`. This closes the port-side earned-PASS persistence/readback slice;
it does not establish original scoring parity or GOLD. The process was terminated after capture,
so clean shutdown is not claimed. The renderer and exact retained screenshot hash are recorded in
the external evidence folder's README.
