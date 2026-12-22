# Analysis: the dry 100→0 "entry-speed confound" is cold-brake fade (2026-12-21)

Author: reviewer, read-only analysis of the implementation's wet/brake evidence and the raw telemetry in
`${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/`. Sources: runs 520-522, 685-687, 631-633, 665-672,
675-677, 660-662, 710-712; `game/physics_engine_life.c:335-360` (`brake_fade`, `brake_disc`);
`game/physics_assembly.c:1125-1210`; `game/physics_tyres.c:455-516` (`tyre_after`); the GTR2 car files
`996gt3_Dunlop.hdc`, `996GT3RSR_Dunlop.hdc`, `360_Dunlop.hdc`, `TVR400R.hdc` (`BrakeOptimumTemp`,
`BrakeFadeRange`, `BrakeTorque`, `BrakeHeating`); `Dunlop_NGT.tyr` (`Temperatures`, `GripTempPress`);
`game/rfmap.c:235` (`brakeTemp` written) and `tools/telemread.c` (not printed).

## 1. The observation (verified)

The implementation found that the same GT3 on 4Monza, dry, stops 100→0 in **2.757 s** after a short
acceleration (`--hold 7` default, runs 520-522, peak 114 km/h) but **2.402 s** after a long one
(`--hold 12 --brake-at 20.5`, runs 685-687, peak 183 km/h) - 15 % shorter, with n=3 spreads of
0.018/0.009 s. Re-checked from the raw CSVs (`speed` m/s × 3.6; linear fits per speed band):

| run | brake press | speed at press | t(100 km/h) | 100→0 | decel plateau (m/s²) | gear / rpm at 100 | tyre centre temps at 100 |
|---|---:|---:|---:|---:|---|---|---|
| 520 (dry, hold 7) | 16.07 s | 110.8 km/h | 16.43 | 2.75 s | **10.0** (10.30→9.88 across 100→15) | 3 / 4185 | 21.3 / 23.2 °C |
| 685 (dry, hold 12) | 21.05 s | 177.0 km/h | 22.95 | 2.40 s | **11.5** (11.75→11.25) | 3 / 4142 | 24.0 / 26.4 °C |

So the effect is **not** the entry speed itself (the measured interval is 100→0 in both): something
state-dependent differs at the 100 km/h crossing.

## 2. What it is not

- **Drivetrain / engine braking:** gear 3 and the same rpm-speed relation throughout the window in both
  runs (4185 vs 4142 rpm at 100 km/h; 3924 rpm at 92.2 km/h in run520 vs ~3950 at 92 km/h in run685).
  Clutch 0, throttle 0.
- **Tyre temperature:** the centre-zone difference is +2.7 K (21.3→24.0°C). `Dunlop_NGT.tyr` gives
  `Temperatures=(90,20)` and `GripTempPress=(2.25,0.60,0.30)`; the port's player tyre factor
  (`physics_tyres.c:510-513`, gphi = (T_opt−T_m)·grip_tp[0]/T_opt) is 0.4256 → 0.4089, i.e. φ =
  0.9094 → 0.9164, **+0.8 %** — two orders below the 15 % gap. Pressure is likewise negligible.
- **Fuel mass:** 49.9 vs 49.7 L. **Wear:** 0.000 both. **Road/surf:** 0 everywhere in the window.
- **The brake-pressure ramp** is the same shape: both reach the decel plateau ≈0.4 s after `brk=1.0`
  (`am_diff.sh` applies a pedal ramp 0.33→0.75→1.0 over ~0.15 s).

That leaves the one state-dependent term in the brake path: **disc temperature / fade (`w->brake_cu`)**.

## 3. Cold-brake fade — the candidate and how it fits

- The GTR2 HDVs: `BrakeOptimumTemp=450.0`, `BrakeFadeRange=450.0` (996gt3_Dunlop.hdc:287-288, RSR:287-288,
  F360:288-289, TVR400R:288-289) and `BrakeHeating=0.0005`. The port implements the game's law
  (`physics_engine_life.c:335`: f = 1 from T_min to T_max, half-cosine to **0.5** at cold/hot; the port's
  `corner_brakes` sets tmin=tmax=450 °C, cold=0 °C, hot=900 °C). So at 20 °C **f ≈ 0.5025** (half torque);
  f = 0.559 at 100 °C, 0.583 at 120 °C, 0.625 at 150 °C.
- `brake_disc` heats at dT/dt = `BrakeHeating`·|ω|·applied torque + cooling; at 175 km/h with ~1000 N·m
  per front wheel (BrakeTorque 3500, pressure 1.0, front share 0.53) that is ~70 K/s, at 100 km/h ~40 K/s.
  Braking from 177→100 km/h (1.9 s in run685) heats the discs by roughly **+100 K** before the 100 km/h
  crossing (f ≈ 0.58–0.59); braking from 111→100 km/h (0.36 s, run520) leaves them near ambient (f ≈ 0.50).
- The decel ratio 11.5/10.0 = 1.15 is the same size as the f ratio 0.58/0.50 = 1.16. Getting from
  100→0 is brake-torque-limited at cold f (observed decel is flat with speed, so not aero/downforce).
- **Caveat (why this needs one direct check before it is called confirmed):** in run685 the decel is
  already ~11.5 at 0.45 s after brake-on (t = 21.45), where heating alone (+25-30 K) would only give
  f ≈ 0.51; the fade curve would predict a slower onset unless the disc heats faster than estimated or
  another state variable is involved. The CSV has no brake-temperature column, so the hypothesis cannot be
  closed from the recorded data.

**Cheap decisive check (one small edit, two port runs):** the shared map already carries
`rfWheel.brakeTemp` (C) and the port fills it (`game/rfmap.c:235`:
`w->brakeTemp = pr.brake_temp[i]`), but `tools/telemread.c` does not print it. Add
`bt_fl,bt_fr,bt_rl,bt_rr` to the CSV header and the format string (the same place as `surf_*`/`tfl_c`),
rebuild `build/telemread.exe`, and rerun GT3 dry hold-7 and dry hold-12. Read the disc temps at the
100 km/h crossing:
- hold-12 ≈ 100–150 °C and hold-7 ≈ 20–40 °C → **cold-brake fade confirmed**; the physics is the game's
  law, not a defect; fix the measurement protocol (below).
- both ≈ ambient → fade is not the cause, and the 15 % gap is a real port question to chase (same car,
  same track, same gear/rpm at 100 km/h, same hot-fast decel - look for another run-history state:
  tyre zones, brake bias state, suspension, engine temperature).

Either outcome is worth one unit; and the column is useful for every future brake measurement.

## 4. Protocol consequences (AM2 wet rows and the future original-vs-port brake row)

1. **Do not promote the wet/dry brake ratios (1.09–1.16) or the "car-dependent wet factor" as a
   finding.** They compare dry default-hold runs (brake at ~110 km/h, cold discs) with wet hold-12 runs
   (brake at ~141–150 km/h, discs heated for 0.4–0.8 s before 100 km/h); and the GT3 wetness curve mixes
   wetness with the same drift (`dry 2.402` at 183 km/h entry / warmest discs, `w0.85 2.490` at 177,
   `w1.0 3.070` at 141 / coldest discs) - the curve's dry end is biased toward shorter times and its wet
   end toward longer. The implementation's own "entry-speed confound" note already flags the ratio issue; the
   mission should not carry the numbers as established until re-measured.
2. **Clean design — apply the brake at the measurement speed:** accelerate to 100 km/h, then press the
   brake and time 100→0 from brake application (or press at a fixed 90–100 km/h in every arm). Then every
   arm begins its braking window with the same cold brake state and the same 100 km/h speed, which full
   wet can reach (wet peak ~141–150 km/h on the straight; the earlier `--hold 12` runs prove it).
   Alternative if a higher entry is wanted: standardise a warm-up stop first and log `brakeTemp` to prove
   the discs start at the same temperature.
3. The **coast** wet-vs-dry result (in-gear coast decel ~1–2 % lower in wet at 145→135 / 135→125 km/h, two
   cars agree) is unaffected (no brakes) and stands. Likewise the `wcond` semantics
   (`rain = (C−0.70)/0.30` from `game/race.h`; wcond 0.5 = no rain, 0.85 = half, 1.0 = full) stand.
4. The same brake-history control is needed for the future **original-vs-port brake row** (AM2 row 2):
   the original's Olympus brake model has `BrakeOptimumTemp`/`BrakeFadeRange` too, so a 100→0 time from a
   higher entry is not comparable to one from a lower entry on either engine. Pre-register the same
   "brake at 100 km/h" approach on both sides after F0.

## 5. Review of the newest wet runs against this protocol (2026-12-21 00:50)

- **Which of the four car ratios were matched?** TVR `--hold 10 --brake-at 18.5` wet (peak 115.6/115.5/
  114.4 km/h, runs 670-672) matches the TVR dry default (peak ~113 km/h, hold 7): both brake from
  ~110-115 km/h, so **the TVR 1.157 is the least confounded of the four**. GT3 (wet hold-12 peak 149.8
  vs dry default peak 114.2), F360 (wet hold-12 peak ~141 vs dry default ~113) and RSR (wet peak 146.8
  vs dry default ~113) are not matched.
- **F360 clean wetness curve `755d8a4` (runs 730-742):** surf-clean everywhere, but the entry peaks
  still fall with rain (dry hold-10 157.0 km/h → 2.557 s; w0.85 144.8 → 2.629 s; w1.0 113.6 → 3.088 s).
  The dry arm therefore brakes from ~150 km/h (discs heated before 100 km/h) while full wet brakes from
  ~114 km/h (cold discs), so the half→full step (+0.46 s) is inflated by the colder brakes in the wet
  arm — exactly the direction the fade model predicts. **"The non-linear shape generalizes" is not yet
  established**; it awaits the fixed brake-at-100 protocol. (The surf-clean point is accepted; it
  supersedes the earlier contaminated attempt.)
- The F360 wet-vs-dry coast result and the GT3/F360 wetness-coast flatness are unaffected (no brakes) and
  stand. The `--hold`/`--wcond` harness additions are fine.

## 6. Confirmation and consequences (2026-12-21, implementation `afb99c6` / `c31a8ee` / `6c13a5f` / `89857cc`)

- **The check was run and confirmed the hypothesis** (`evidence/am_brake/brake_temp_check_20261221.md`,
  runs 760/761 after adding `bt_fl..bt_rr` to `tools/telemread.c`, `c31a8ee`): GT3 dry hold-7 — disc
  36.5/33.5 °C at the 100 km/h crossing, 100→0 2.753 s; hold-12 — disc 125.9/101.4 °C, 2.399 s. The
  predicted ranges (20-40 °C vs 100-150 °C) match; f(36 °C) ≈ 0.505 vs f(126 °C) ≈ 0.59. **Cold-brake
  fade confirmed; the physics is the game's law, not a defect.**
- **Clean brake protocol, original vs port** (`evidence/am_brake/am2_brake_clean_protocol_orig_vs_port_20261221.md`):
  brake pressed at ~100 km/h (cold discs) on both sides — port GT3 2.752 s (n=3, spread 0.012),
  original GT3-RS 2.694 s (n=4, spread 0.054; runs 130-133 via the `orig_wait_speed` live anchor).
  Ratio 1.022; the 0.058 s gap is about the original's own spread. **The earlier T6 "port brakes ~9 %
  harder" is not reproduced — it was an entry-speed/brake-thermal artifact.** Tightening needs more
  original repeats (n≥6), not a physics change.
- **Still not clean: the wet/dry ratios.** The "matched-recipe" 1.18-1.28 table
  (`am2_port_brake_wet_factor_matched_20261220.md`) fixes entry speed but not disc temperature: in wet
  the car reaches 100 km/h from a lower speed (141 vs 183 km/h), so its discs are colder at the window
  start. The implementation's own `brake_temp_check` note says not to carry these as a wet factor; correct.
  Use the **brake-at-100 km/h** protocol (cold discs in every arm) for dry and wet, GT3 + one second
  car, and for the GT3/F360 wetness steps.
