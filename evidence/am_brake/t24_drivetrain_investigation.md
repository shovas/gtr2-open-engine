# T24 follow-up (handoff step 2b) — drivetrain/engine-braking investigation (no engine change)

Date: 2026-12-18
Status: investigation only (no engine/physics change). Baseline evidence from T24/T24-step2.

## Measured baseline (why drivetrain)
- SafetyCar 4Monza 165->145: in-gear port 2.080s vs orig 1.975s (+5.30%, port coasts longer); neutral port 3.311s vs orig 3.303s (+0.24%, match). => (b) drivetrain/engine-braking, not aero/tyres (`evidence/am_brake/t24_result.md`).
- Porsche GT3-RS 4Monza 165->145 in-gear: port 1.844s vs orig 1.508s (+22.33%, same direction, larger) (`evidence/am_brake/t24_gt_repl_result.md`).

## Port code path (read-only inspection)
- Engine coast torque source: `RPMTorque=(rpm, coastNm, fullNm)` loaded into `torque_back/torque_full` (`game/physics_files.c`), built into `D->eng_t0/eng_d` table (`game/physics_assembly.c:engine_table/engine_curve`). `GeneralEngineBrakeMult` multiplies negative `t0` (default 1.0; neither car sets it).
- Runtime engine torque: `engine_torque()` (`game/physics_engine_life.c`) returns `t0 + gamma*d` for `wc>2 rad/s` (coast = gamma 0 => `t0`, negative = engine braking). Applied as `ti.te = engine_torque(c, c->pl_eng_omega, c->gamma)` in `game/physics_multibody.c:1518` (mb_drive).
- `gamma` comes from `throttle_chain()` after pedal/aids (`game/physics.c`); `engine_brake_map` (EngineBrakingMap setting, %throttle per rpm) raises closed-pedal throttle as `(throttle+q)/(1+q)`, q=v*rpm/100 (`game/physics.c:1115-1118`, spec `docs/specs/spec_reglages.md A.2`). Spec notes this is player-side; code currently applies it unconditionally (AI/player not gated) — but measured tests are player-controlled.
- Driveline friction: `trans_friction()` returns `-ClutchFriction` (0.35x in neutral) (`game/physics_drivetrain.c:680`).

## Car data (measured)
- SafetyCar.eng: `EngineBrakingMapRange=(0.0,0.000125,6) EngineBrakingMapSetting=2` => v=0.00025 (q~0.0175 at 7000rpm = 1.7% throttle floor). Coast torque at 7000rpm = -200.2 Nm.
- Porsche36rs.eng: no EngineBrakingMap setting/range found (=> 0). Coast torque at 7000rpm = -200.2 Nm, at 8500rpm -298.8 Nm. `GeneralEngineBrakeMult` not set (default 1.0).

## Implication / next bounded step (no change made)
- GT3 has no engine_brake_map and no brake-mult override, yet shows +22% longer in-gear coast => cause is not EngineBrakingMap. Suspects to measure next (before any change): (1) actual `gamma`/engine torque during coast (confirm gamma~0, confirm t0 magnitude applied through driveline ratio), (2) `trans_friction`/ClutchFriction magnitude and whether it's applied in the measured coast regime, (3) driveline losses/inertia path (diff/clutch) vs original. A measured harness/log of `gamma, eng_omega, t0, te, gear ratio` over a coast window would give a target without guessing.
- No engine/physics code changed.

## Computed baseline (GT3, no code change)
- 996gt3_Ratios.grb / 996gt3_Dunlop.hdc: Gear4Setting=13 => ratio 36/29=1.2414, FinalDrive 31/8=3.875 => overall 4.809. Wheel radius ~0.33m (approx).
- At 165 km/h (45.83 m/s) in 4th: rpm ~ v/r*overall*9.549 = ~6378 rpm. Coast t0 (Porsche36rs.eng) interpolated ~ -190 Nm.
- Engine-braking-only decel ~ |t0|*overall/(r*m) ~ 190*4.809/(0.33*1300) ~ 2.13 m/s^2 = 7.7 km/h/s. Observed GT3 in-gear window total decel ~13.5 km/h/s (analyzer) so engine braking is ~57% of total; remaining ~5.8 km/h/s is aero+rolling+driveline friction (neutral SC measured ~6.1 km/h/s decel equivalent at similar band, different car).
- This is a rough computed baseline (radius/mass approximate); a harness/log measuring actual gamma/te/omega/gear in-window would be the precise target.

## Runtime measured baseline (GT3 port, 4Monza, 165->145 in-gear, run20 diag)
- Diagnostic: `coastdiag` autotest word logs et,gear,gamma,eng_omega_rads,rpm,t0_Nm,te_Nm,ratio,throttle_in,speed_mps per mb_drive (no behavior change; g_coast_diag default 0). Build: `scripts/build_pc_linux.sh --mode release`.
- Window (telem 165->145): et 21.883-23.683 (1.800s), v 164.05->144.47 km/h, 1368 diag samples, gear=4 ratio=4.81034 (36/29*31/8), throttle_in=0.000 throughout.
- Measured: gamma mean=0.0282 (min 0.0265 max 0.0301), rpm mean=5813 (5443-6209), t0 mean=-159.80 Nm (-175.0..-142.7), te mean=-143.40 Nm (-156.9..-127.9). te/t0=0.897 (gamma floor costs 16.4 Nm = 10.3% of engine braking).
- Gamma source confirmed by data: Porsche36rs.eng EngineBrakingMapRange=(0.0,0.00025,6) Setting=2 => v=0.0005; q=v*rpm/100=0.02906 @5813rpm => gamma=q/(1+q)=0.02824 (matches). Same mechanism applies to original (same car data) so this is not a port-vs-original delta by itself.
- Remaining unexplained: ~22% longer in-gear coast on GT3 (+5.3% SafetyCar) after accounting for map. Next measured comparison: capture original-side equivalent (rpm/gear/speed vs time) to see if original achieves same rpm/decel per speed band, or instrument port for trans_friction/diff torque contribution in-window.

## Critical confound found (2026-12-18 19:30 host)
Comparing rpm/gear in the 165->145 in-gear window:
- Original GT3 (run34/36/37, valid): **gear 3**, rpm ~7070->6296 (mean ~6735).
- Port GT3 (run12/14/16/20): **gear 4**, rpm ~6230->5470 (mean ~5840), ratio 4.81034.

The port was manually shifted to 4th (fixed Shift_Up taps); the original auto-shifted to 3rd during the same speed window. This is a gear/condition mismatch, not an engine-physics difference, and **confounds the T24 step2 +22.33% GT delta** (higher gear => lower rpm, less engine braking, longer coast). Step 2 must be treated as INVALID for engine attribution until rerun with matched gear.

SafetyCar check: port in-gear T7 runs 1-3 are in gear 4 (rpm ~5430->4760, mean ~5090). Original T7 in-gear raw telem is missing (only committed numbers), so gear match is unverified for SC in-gear. SC neutral runs are gear 0 on both sides (valid). T24 outcome (b) rests on neutral match (valid) vs in-gear delta (gear-match unverified).

**No engine change justified.** Next step: rerun GT in-gear with matched gear (force port to gear 3, or confirm original gear choice and match), then re-measure.

## Matched-gear rerun (GT3 port, 3 Shift_Up taps => gear 3, rpm ~6730)
Config: 3 taps (10.0/12.5/15.0s) gives gear 3 in 165->145 window (matches original gear 3, rpm mean ~6735).
Analyzer: `--gear-mode ingear --max-decel-kmhs 20` (same as before).

| run | dur s | v0 | v1 | gear | rpm mean | decel kmh/s | r2 | valid | reason |
|---:|---:|---:|---:|:---:|---:|---:|---:|:---:|---|
| 22 | 1.516 | 164.4 | 144.6 | 3 | 6734 | 13.063 | 0.9997 | no | v0<164.5 boundary |
| 23 | 1.550 | 164.8 | 144.5 | 3 | 6734 | 13.083 | 0.9996 | yes | ok |
| 24 | 1.516 | 164.3 | 144.5 | 3 | 6719 | 13.057 | 0.9997 | no | v0<164.5 boundary |
| 25 | 1.483 | 164.0 | 144.7 | 3 | 6725 | 13.085 | 0.9996 | no | v0<164.5 boundary |
| 26 | 1.484 | 164.3 | 145.0 | 3 | 6743 | 13.089 | 0.9996 | no | v0<164.5 boundary |
| 27 | 1.517 | 164.9 | 145.0 | 3 | 6746 | 13.115 | 0.9996 | yes | ok |
| 28 | 1.533 | 164.2 | 144.2 | 3 | 6730 | 13.030 | 0.9997 | no | v0<164.5 boundary |
| 29 | 1.567 | 165.0 | 144.5 | 3 | 6706 | 13.114 | 0.9996 | yes | ok |

Strict-valid (n=3): 1.550, 1.517, 1.567 mean **1.545 s** (sd 0.025, 95% CI [1.482,1.608]). All 8 in-family (gear 3, rpm ~6730): mean **1.521 s** (sd 0.029). Original gear-3 strict-valid (n=3): 1.500, 1.543, 1.480 mean **1.508 s** (sd 0.032, 95% CI [1.428,1.588]).

**Matched-gear delta (GT3, gear 3): strict +2.45% (1.545 vs 1.508, CIs overlap heavily); all-in-family +0.87%.** Both are within noise and far below the gear-confounded +22.33% (and below SC in-gear +5.30% whose original gear was unverified). This confirms the +22.33% was caused by gear mismatch (port gear 4 vs original gear 3), not engine/drivetrain physics.

**Engine-fix conclusion:** no drivetrain/engine-braking fix justified for GT3 in-gear coast once gear is matched. Port matches original within noise. SC in-gear +5.30% (T7) remains unverified for gear match (original raw missing) — treat as inconclusive, not an engine-fix target.
