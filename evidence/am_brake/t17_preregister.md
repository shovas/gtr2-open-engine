# T17 pre-registration — AM2 Row 5: steady-state cornering (the grip discriminator, guidance #11.3/#15.4)

Recorded 2026-12-17 15:45 host, **before any run**. Question: does the port's tyre/road
grip differ from the original's in steady-state cornering — the discriminator the braking
Δ (T6: −8.5 %, brake-system) and the coast-down (T7: the port coasts 5.3 % longer,
passive) could not provide? Guidance #11.3: "the queued steady-state-cornering row remains
the grip-specific discriminator"; #15.4's scope: steady-state cornering among the
physics-differentiation rows, matched conditions, repeated, no single-statistic tuning.

## The maneuver (cmd-scriptable on both sides)

A **fixed-input circle at the adhesion limit** — the only steady-state cornering maneuver
the harness can script without per-frame steering:

1. Rolling start on the straight, `Accelerate` held until ~60 km/h (the port `cmd=`;
   the original: the A key via xdotool, timed from the video start as in `am_diff`).
2. **`Steer Left` held** (the port `cmd=Steer_Left@…`; the original: ArrowLeft keydown)
   while the throttle keeps the speed roughly constant — the car settles into a
   steady-state turn and the lateral acceleration approaches the limit.
3. The window: from the steer onset until the car's lateral offset from the start heading
   exceeds the track's half-width (the surface changes after that — samples beyond are
   discarded by rule, not by outcome). Expected usable window ≈ 1–2 s (15–40 samples at
   15–20 Hz), after a ~0.5 s transient.

## The measure

Algebraic circle fit (Kasa) to the window's (x, z) → radius `r`; `a_lat = v̄² / r` with `v̄`
the window's mean speed. Reported per run; the row's verdict = the port-vs-original Δ of
`a_lat` with the run-to-run spread (n ≥ 3 per side, same car 03064_NGT_PORSCHE_GT3, same
track, same start region, dry, the same speed target).

## Judged by (in order)

1. Both sides produce a valid window (the fit residual < 10 % of r; the speed within
   ±10 % of the target) — else the run is invalid (recorded, not silently dropped).
2. The Δ(a_lat) with the spread: a Δ outside the combined spread = a grip difference
   (then: which side is higher, and consistent with T6/T7's picture?); within the spread =
   "no steady-state grip difference detected at this operating point" (a bounded negative).
3. The result feeds the "one general correction" question (#15.4: no brake-torque change
   from SafetyCar-only results; held-out cases) — this row alone does not tune anything.

## Outcomes

- A measured Δ → the grip discriminator's answer (recorded in AM2's row table);
- A bounded negative → the grip hypothesis for T6's braking Δ weakens (the brake system
  stands as the explanation);
- Invalid windows only → the maneuver is unworkable as scripted (record; redesign: a
  lower speed target or a specific corner entry).
