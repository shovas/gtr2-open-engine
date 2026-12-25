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
