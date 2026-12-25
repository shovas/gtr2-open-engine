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
