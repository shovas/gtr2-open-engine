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

