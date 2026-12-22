# T24 pre-registration — the neutral coast: aero/tyres vs drivetrain in the −5 % resistance delta

**Unit:** earlier review note's next row (the neutral-vs-in-gear coast pair). **Declared:**
2026-12-18 10:43 host (implementation, on the recurring prompt; no new analysis guidance — last #28).

## The question

T7 measured the coast-down **in gear** (throttle released, drivetrain engaged): the port
coasts **5.3 % longer** (2.080 ± 0.015 s vs original 1.975 ± 0.015 s over 165→145 km/h;
deceleration 2.671 vs 2.813 m/s²) → the port's passive resistance is ~5 % LOWER. In gear,
that resistance = **aero + rolling tyres + drivetrain drag** (the engine pumping/viscosity
through the gears). The neutral coast removes the drivetrain from the series:

- If the neutral Δ ≈ the in-gear Δ (−5 % class) → the delta lives in the **aero/tyres**.
- If the neutral Δ ≈ 0 → the delta lives in the **drivetrain drag**.
- Between → the shares (mixed).

## Design (pre-registered)

- **New runs: the neutral coast pair** — 2 sides × n ≥ 3 = 6 runs, same track (4Imol), same
  asserted SafetyCar, T7's window (165→145 km/h) for direct comparability with its in-gear
  reference arm (numbers above — no re-run of T7 needed).
- **Sequence (both sides):** accelerate to ≥165 km/h as T7 does, **shift to neutral**, then
  release the throttle; the coast window is measured after the speed peaks.
  - **Port:** the T7 config plus `cmd=Neutral@<t>` — `cmdt_parse` resolves any control name
    through `controls_find` (verified: the "Neutral" control exists in `controls.c`), and the
    run's `cmd:` log line must show it resolved (not UNKNOWN) — gate.
  - **Original:** the shift-to-neutral key — its binding read from the profile's control
    file (the T6 DIK method; the `[ Controls ]` section only names the file). If the binding
    is absent, add it with the established PLR/control-file edit — recorded either way.
- **Metric:** the coast time 165→145 km/h + the mean deceleration over the window (T7's
  exact definitions), per side mean ± sd; **Δ% = (port − original)/original** in the T7
  sign convention (the port positive = the port coasts longer).
- **Validity gates (all required):**
  1. The car identity per run (the original's `--veh-name` assert; the port's `veh=` log).
  2. n ≥ 3 valid runs per side.
  3. **`gear == 0` for every sample of the coast window** (the telemetry's gear column — the
     neutral is proven, not assumed).
  4. `thr ≤ 0.02` across the window; the speed strictly falling; the window ≥ 15 km/h span.
  5. The window's deceleration fit R² ≥ 0.99 (T7's runs were ~0.999 — the gate catches a
     contaminated coast).

## Outcomes (three)

- **(a) The aero/tyres carry it:** the neutral Δ's 95 % CI overlaps T7's in-gear Δ within
  2 pp (|Δ_neutral − Δ_ingear| ≤ 2 pp at the point estimates, both CIs excluding 0).
- **(b) The drivetrain carries it:** the neutral Δ's CI **includes 0** while T7's stands.
- **(c) Mixed:** the neutral CI excludes 0 but differs from the in-gear Δ by > 2 pp →
  record both shares, no single attribution.

## Standing rules

No tuning; no brake-torque change from SafetyCar-only results (#15.4); T7's numbers stay
cited as the in-gear arm with their row's caveats; every new run records the `meta:` block
(T21); the identity assert (`--veh-name "2003 SafetyCar"`) on every original run.
