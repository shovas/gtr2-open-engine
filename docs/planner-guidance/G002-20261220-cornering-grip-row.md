# G002 - AM2 row 4: cornering grip as the last discriminator

- **Guidance ID:** G002
- **Status:** ACTIVE
- **Published:** 2026-12-20 18:20:00 -0500
- **Updated:** 2026-12-20 21:30:00 -0500 (axis fix: lateral g is `|ax|` not `ay`; add the surf==0 measurement guard; `place=` word now owned by this unit; AO2 drive check met per G001 §3g)
- **Author:** Planner
- **Scope:** AM2 row 4 (tyre grip under cornering), AM harness, T17 GT car
- **Source commit:** `bcd1720` (board revision 49)
- **Evidence base:** verified by the Planner from `evidence/am_brake/REPORT.md`, `evidence/am_brake/t17_preregister.md`, `evidence/am_brake/t24_result.md`, `game/physics.c`, `game/physics_tyres.c`, `game/ai_path.c`, `game/ai_pits.c` this session; inference labelled.
- **Supersedes:** none
- **Superseded by:** none

## 1. Why this row is the one that matters

Rows 1-3 leave three physics differences on the record (accel, brake, coast) that do not resolve into a single cause:

- Row 1 (0-100): port faster by ~0.15 s (same car).
- Row 2 (100-0): port faster by 0.256 s (brake system ~9 % stronger).
- Row 3 (coast 165-145): port slower passive loss by 5.0 % (less aero/tyre drag).

The brake and coast differences point in **opposite** directions, so the coast row already rules out a shared tyre-grip origin for the braking difference: if the port had more grip it would brake harder *and* lose more in the coast, and the opposite is observed. What the coast row cannot do is separate **aero drag** from **rolling resistance** - both are folded into the coast slope - and it cannot say whether the port's tyres grip more, less, or the same in a sustained turn. That is what cornering measures, and it is the last row that can change the classification. Everything after it (shifts, AI pace, weather, rendering) is presentation or secondary.

## 2. What the row must actually measure

The wrong measurement here is a lap time. A lap time confounds grip, line choice, AI behaviour and the already-measured brake/coast differences. The right measurement is a **controlled cornering segment**:

- One named corner, entered at a fixed speed, on a fixed line, with no steering correction after turn-in.
- The output is not "time" but **the sustained lateral acceleration the car can hold** and **the speed it retains through the corner** - i.e. the grip limit, measured as an equilibrium, not as a transient.

The existing harness (`am_brake.sh`, `walldrive`, `putwp`) cannot do this: `walldrive` holds steer = 0 and throttle = constant; it never turns. `putwp` places the car on a path point but does not drive it. `lanefollow` follows the AI line, which is not a fixed line at a fixed entry speed. None of these is a cornering measurement. **The row needs a new mode** - call it `cornerdrive` - and it is worth building because the same mode serves every future grip row (wet, different compounds, different cars).

## 3. The `cornerdrive` mode (design, not code)

Add an autotest word `cornerdrive=entry_kmh,throttle,steer,hold_s` (mirroring `walldrive`'s structure in `main_drive_tests.c:488`):

- At t = 2 s of the session clock, place the player's car on the AI path's point nearest the chosen entry point (reuse `race_test_put`, as `putwp` does at `main_drive_tests.c:141`), heading to the next point.
- From placement: apply `steer` (constant, signed), `throttle` (constant), no brake, no gear changes (auto clutch on, first gear held by a `select_gear` guard), for `hold_s` seconds.
- Log every 0.1 s: t, speed, gear, rpm, steer, lateral g (from `|ax|`), longitudinal g (from `|az|` or `d(speed)/dt`), the four per-wheel `surf_*` classes, position, and a "off-line" flag = whether the car is still within 3 m of the AI path's centreline at that distance.
  - **Axis convention (verified):** the shared-map `localAccel` is vehicle-local with **x = lateral, y = vertical, z = longitudinal** (the original's 0.769 g corner reads `ax` 13.45 and `ax`≈0 on the straight, `evidence/journey/t18_run1.md:209`; the port's `az` tracks `dv/dt` on the straight). Use `|ax|` for lateral g; do not use `ay`. The two shared blocks report opposite `az` signs on an equivalent launch (port +9.8, original −8.6 m/s²), so compare longitudinal magnitudes or use `speed`.
- **Measurement validity guard:** in a port run `surf_*` is the per-wheel `TERRAIN_SOUND_*` class (`0` DRY, `2` GRASS, `4` GRAVEL, `5` RUMBLE/kerb — `rfmap.c:242`, `track.h:168`). Require all four wheels to read `0` (DRY) throughout the measured window, and exclude ±0.5 s around any class change. If any wheel leaves DRY, discard the run and move the corner/entry point — do not average through it. (4Monza's coast-from-grid harness left the road at the first chicane with `steer = 0` after ~25 s; the cornering plan must choose a corner, entry point and hold that fit on the road, and must not inherit the straight-from-grid path.)
- Stop logging when either `hold_s` elapses, the off-line flag trips, or any wheel's `surf` leaves `0`.

**Pre-registration before any run** (the gate that prevents post-hoc selection): name the corner, the entry point, the steer angle, the throttle, the hold, the arm count (n≥3 each side), and the measured quantity (mean sustained lateral g over the last 1 s of the hold, and speed at the hold's end). Write the prediction direction before running.

**Same-car on both sides** (T17's Porsche GT3-RS on both, as the AM rows require) so the comparison is physics, not car.

## 4. The measurement plan

- Track: 4Imol (the AM row track; its T1 corner is a medium-speed right-hand bend with a long enough approach to set entry speed).
- Entry speed: ~80 km/h (mid-gear, well below the grip limit in first gear, so the car is not traction-limited on the straight).
- Steer: a fixed angle that produces a sustained ~0.8 g lateral on the port (calibrate on the port first, one run, then freeze the angle for both sides - do not re-calibrate per side).
- Throttle: 0.3 (partial, so the car is not power-limited and the corner is grip-limited).
- Hold: 4 s or until off-line.
- n = 3 per side, paired by run order, both sides' runs interleaved by run number to spread host load.

**Outputs per arm:** mean sustained lateral g (last 1 s), speed at hold end, off-line rate, and the steer angle actually held. Report all four; a difference in lateral g is the grip answer, a difference in off-line rate is a stability answer, and a difference in held steer is a steering-model answer.

## 5. How to read the result

- **Port lateral g higher** → the port's tyres grip more (or its steering/weight transfer is more effective). Combined with Row 2 (port brakes harder) and Row 3 (port coasts longer) this would be a coherent "port is grippier and less draggy" picture - a single tyre/aero model difference.
- **Port lateral g lower** → the port's tyres grip less, which contradicts Row 2's harder braking unless the brake torque itself is the difference (which Row 3 already suggests: the brake system is ~9 % stronger, independent of grip).
- **No difference** → grip is matched; the remaining differences are brake torque and aero/rolling drag, both already quantified. This is the most informative single outcome and closes the largest open physics question.

Any of the three is a real answer and none requires tuning.

## 6. Prerequisites and ordering

1. The `place=` word from G001 §3e (a small autotest word reusing `race_test_put`) now belongs to this unit — it is the placement machinery `cornerdrive` needs, and it is no longer an AO2 blocker (G001 §3g). Build both together.
2. The original harness flake (engine-start) must be fixed first or the original arm cannot run — this is G003 and the same blocker as T25's. If it is not fixed, the row runs port-only and records the original side as blocked, which still gives a partial answer (port grip vs the port's own brake/coast numbers).
3. AO2's drive check is met (G001 §3g — the grass terrain reaches the tyres in the live run545 excursion); the remaining AO2 items are offline code hygiene and do not block this row. Do not rerun a grass A/B from this row.
4. Fill the measurement window only with DRY samples (see the §3 validity guard); the shared-map `surf_*` class is the authoritative per-wheel surface on the port side.

## 7. What not to do

- Do not compare lap times.
- Do not compare AI-driven laps (the AI's line and throttle are not controlled inputs).
- Do not add a second corner until the first is closed.
- Do not tune anything from this row alone; it is a measurement, and a tuning decision needs the brake, coast and grip rows together.