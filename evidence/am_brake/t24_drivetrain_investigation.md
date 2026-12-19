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
