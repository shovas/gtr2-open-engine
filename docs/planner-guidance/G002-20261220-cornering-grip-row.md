# G002 - AM2 row 4: cornering grip as the last discriminator

- **Guidance ID:** G002
- **Status:** ACTIVE
- **Published:** 2026-12-20 18:20:00 -0500
- **Updated:** 2026-12-21 16:45:00 -0500 (§8 addendum: runs 134-142 are off-road too — 136 at +1.2 s, 137-139 at +0.76-0.82 s, 140-142 at +1.5-2.2 s; exact parser location for the DRY gate; pulsed-steer failure is not evidence about full lock; `Speed Sensitive Steering` PLR knob as a symmetric partial-lock option; record port `telem.csv`)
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

## 8. Review of the first original-arm campaign (Planner, 2026-12-21 16:00)

Reviewed `5bfa564` (cornerdrive), `0814219` (port arm), `c160488`..`66e5b3f` (original attempts / results), with
`evidence/am_brake/planner_g002_original_arm_review_20261221.md` (recomputed from the raw CSVs). G003 F0
landed (`1201fb9`, 5/5) so the original arm runs — the blocker is now the maneuver, not the harness.

1. **Port arm accepted as a port-internal reference, not a grip number.** `t_g002_port_result.md`:
   n=3, 0.729 g, spread 0.011, DRY throughout, 50→75.4 km/h, steer 0.35, throttle 0.6, hold 2 s — clean and
   pre-registered. But lateral g rises with speed over a constant radius ≈ 54 m; it is not the grip limit
   and it has no counterpart on the original side. Keep the trace; do not call the row measured from it.
2. **The original-arm values are invalid — do not use them.** Every accepted window of runs 116-119 and
   123-125 contains GRASS (`surf` 2) samples (4-15 of 17-22 samples; e.g. run116 4/21 from 80.99 s, run118
   6/21 from 80.83 s, run124 15/21 from 80.00 s); the car leaves the 4Imol straight at full lock ~1.2-1.5 s
   after steer onset and then decelerates on the grass (100 → 60 km/h in ~0.5 s). The 0.85-1.32 g Kasa fits
   and their 0.24-0.47 g spread are surface-transition artifacts. **Add the DRY gate to the original parser
   now** (all four wheels `surf == 0` for every sample in the window; exclude ±0.5 s around any class
   change; a window failing it is invalid) and a path-distance/road-width gate (the port stops at 3 m off
   the AI path; the AIW `wp_width` gives the edge for the original too). Withdraw the seven values.
3. **The arms steered in opposite directions.** Original Left key → `steer = -1.0` (negative = left). The
   port's steering input is right − left (`game/stepin.c:285-320`, `{SI_STEER_RIGHT, SI_STEER_LEFT}`) and
   forced `cornerdrive` STEER passes straight through to `unfilteredSteering` (`main_drive.c:334`,
   `stepin.c:437`), so the port's **+0.35 turned right** despite the "(signed, + left)" comment. Fix the
   comment; match the direction — port `STEER = -1.0` to match the original's Left key (or press Right),
   and verify on the track.
4. **One instrument, one maneuver.** The port cornering runs saved no 20 Hz shared-map CSV
   (`measure_n1/` has only autotest/log/UserData); the original has `telem.csv` at 20 Hz. Record the port
   `telem.csv` for corner runs too (the `rfmap` + `telemread` path already used for am_brake) and analyse
   both sides with one offline script — same smoothing for `a_lat = v·dψ/dt` (or heading from x,z × speed),
   same DRY and path-distance gates. Do not compare the 10 Hz `cornerdrive` log's `v·dψ/dt` with a 1 s
   Kasa circle fit.
5. **Recommended maneuver — matched step-steer transient.** Full lock from ~100 km/h cannot stay on the
   straight (the original leaves the road in ~1.3 s; the port shares the physics). Run both sides at the
   same start point and lower speed (try 70-80 km/h), all wheels DRY, full lock applied at the same path
   point (original: anchor on the CSV speed crossing as in `orig_wait_speed`; port: place + accelerate to
   the same speed at the same point, then `STEER = -1.0`). Compare the lateral-g trace over the DRY samples
   from steer onset to the first non-DRY sample: time-to-peak, peak `|a_lat|`, `a_lat` at +0.5 s and +1.0 s,
   speed loss. If a sustained-corner number is still wanted afterwards, test a **pulsed-steer** duty cycle
   on the original (as with the pulsed throttle that held speed to ±0.03 m/s) and replay the same pulse
   pattern in `cornerdrive`, or add a speed-hold to `cornerdrive`; only accept windows all-DRY by the same
   gate.
6. **Context change — the row is now a completeness check, not a contradiction resolver.** Under the clean
   brake protocol (brake at 100 km/h, cold discs) the original-vs-port 100→0 now matches: port 2.752 s
   (n=3) vs original 2.694 s (n=4, spread 0.054), ratio 1.022 (`am2_brake_clean_protocol_orig_vs_port_20261221.md`).
   T6's "port ~9 % harder brakes" was an entry-speed/brake-thermal artifact and is retired; the neutral
   coast was already matched (T24, +0.24 %). So §5's "higher/lower/coast longer" readings are historical;
   there is no known brake/coast contradiction driving this row — it is the last untested physics area
   (lateral response). Take the time to do it right; do not force a number.
7. **Same car:** original identity = `Porsche GT3-RS` = `03064_NGT_PORSCHE_GT3.CAR` (run134 stdout), same
   as the port arm. Keep the identity assert on every original run.
8. **Addendum after runs 134-142 (2026-12-21 16:45) — the same defect persists, and the pulsed-steer
   conclusion rests on off-road runs too.** Recomputed from the CSVs: run136 (anchored 100 km/h) is
   non-DRY from **+1.2 s** after steer onset; the low-speed 60 km/h probe (runs 137-139) is non-DRY from
   **+0.76 to +0.82 s** (the window closes as the "9 s stopped tail"); the pulsed-steer runs 140-142 are
   non-DRY from **+1.5 to +2.2 s**. So the six anchored values (0.629-1.106 g, mean 0.860 g, spread
   0.477 g) are still the road-edge/grass transition — the "repeat noise"/"at or over the limit" reading
   is not supported, and the pulsed-steer failure (sawtooth input -> zigzag path -> collapsed Kasa fit)
   is a real mechanism observation about the key but says nothing about full-lock grip. Withdraw the seven
   plus six values. The parser fix is exact: `scripts/am_diff.sh` ~470-599 builds `win` from `ONSET` until
   the lateral offset from the initial tangent passes `HALF_W=6.0 m` and gates on resid/vbar/r/vspan only —
   read the four `surf_*` columns per row, end the window at the first non-DRY sample, print `nonDRY=`, and
   reject a window with a class change inside it. Apply the same gate to the pulsed-steer windows if tried
   again.
9. **Cheaper than a virtual gamepad for a lower-lock steady arc — the game's own `Speed Sensitive
   Steering` setting.** It acts on keys exactly as on wheels (`spec_reglages` B.5.3: S = 0.95 x key,
   phi(v) = 1 - S*(1 - cos(pi v/64))/2; at 100 km/h PLR value 0.1 gives phi ~ 0.96, key 1.0 gives
   phi ~ 0.62), and the port reads the same setting (`game/physics.c:1307-1322`). Set the **same** value
   in both profiles (and the same `Steer Ratio Speed`) so full lock yields the same reduced lock on both
   sides; check with a run whether the car now holds an on-DRY steady arc before using it for a number.
   Even without that, the matched step-steer transient (§8.5) compares full-lock on-track traces directly
   and needs no partial steer. Also record the 20 Hz shared-map CSV for the port corner runs (the
   `measure_n*/` dirs have none — run `rfmap` + `telemread` as in am_brake) and use one offline analysis
   for both sides.