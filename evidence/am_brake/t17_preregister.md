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

## Batch 1 — INVALID (recorded per the pre-registration's rules; 2026-12-17 16:12)

Three compounding defects, all fixed and committed BEFORE batch 2 (`51fa9a4`, `a46bf0b`,
`6b2a73a`):

1. **The parser did not run**: four `write_text("…\n")` literals contained real newlines
   (unescaped through the nested heredoc) → SyntaxError on every parse; run3's
   `result.txt` was a stale accel leftover (caught, cleaned, not misread).
2. **The column order**: the carlog branch appended `(t, speed, x, z)` while the fit
   expects `(t, x, z, v)` — batch1's `r=52,641,519 m` degenerate fit and `vbar=393.9
   km/h` (the z-values!) were this bug.
3. **The port's timings ended before the launch**: the standing start launches at
   t≈10.7 (the am1 protocol's known timing); `Accelerate@8+2.5` released at 10.5 — the
   car rolled out at zero throttle (0.0 m/s through t=10.5, peak 6.2 m/s). Retuned:
   `Accelerate@8+5.5` (through the launch + ~2.8 s of driving), `Steer_Left@15.5+4`,
   onset 16.0.
4. Batch 1's shell also died at `line 637: syntax error near ';;'` — **editing am_diff.sh
   while bash was running it** (the documented trap): bash's incremental read was
   corrupted by the byte-shift. Batch 2 launches on the final script with no mid-run edits.

No verdict is taken from batch 1. The original-side timings (A 5.5 s from the press-offset
— the original's green lands ~4-5 s in) were NOT part of these defects and stand for
batch 2's original run.

## Batch 3 (the 20 Hz telemetry path) — partial, 2026-12-17 16:33

The `rfmap` + telemread path **works**: n=50/57 samples per window (vs 4-5 on the carlog),
`vbar` 72.2 / 68.9 km/h (run2 inside the 60±10 gate). But the fits are degenerate
(r = 36 M / 20 M m) because **the CSV's `et` runs ~1.47 s ahead of the carlog/session
clock** — onset 16.0 therefore opened the window at carlog-time 14.53, i.e. **1.5 s
before `Steer_Left` fires at 15.5**, so the fit saw mostly straight line. Two fixes queued
for after this batch (no mid-run edits — batch 1's lesson):

1. **Per-run clock auto-alignment**: match carlog positions to CSV rows to derive the
   et-offset, then onset_csv = 16.0 + offset (the offset varies with the stream start —
   a constant would be another premise error).
2. **Radius sanity in the validity flag**: a degenerate fit passes `resid < 0.1*r`
   trivially (r huge) — add `r <= 500 m` (a corner's circle) to the reported validity.

## Original-side field-size deviation (recorded 2026-12-17 17:59, before batch 6)

The port's corner runs raced with **15 AI** (the port's default; `session: Race begins (type
7, 15 AI)`). The original's Race Weekend reads `CURNT`/`FRACE Opponents` — at 15 they render
**red/invalid for the GT3 class the Porsche selection pulls up**, and the DRIVE never starts
the session (four runs then failed a bogus engine-ensure comparing *menu* screenshots).
The original now runs with those keys set to **0 (solo)**. The field size is **not** among
the pre-registration's matched variables (car, track, start region, dry, speed target), and
the ~1.2 s circle window on the straight does not overlap traffic in either run — recorded
here rather than silently changed.
