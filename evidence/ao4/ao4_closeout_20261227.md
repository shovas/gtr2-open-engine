# AO4 rain-tyre behavior closeout (2026-12-27)

## Acceptance review

AO4 asks for a wet session with a rain-tyre decision and an observed effect. The
preregistered T8/T10 results meet that bar:

- **Decision and causal rule:** T8 recorded both outcomes. With 2 laps left,
  expected gain was below the 39.0 s stop cost and the player stayed out. At the
  T8 execute crossing, the estimated remaining wet-lap gain exceeded the cost.
  T10's seven-lap Monza run applied the same `wx_pays` rule using the measured
  78.1 s stop cost and executed the decision with 5 laps left.
- **Executed stop and compound change:** T10 logged the player's Wet Compound
  being fitted for Medium Compound at the stall. Its completed race XML records
  `Pitstops=1` and `FinishStatus=Finished Normally`.
- **Wet-session effect:** the T8 wet race's AI-field lap time was 132.1 s versus
  the 117.0 s dry baseline (+12.9%). This is a combined wet-track and wet-
  compound session effect, not a tyre-grip-only measurement.

The pre-registration and judgments are in `evidence/journey/t8_preregister.md`,
`evidence/journey/t8_runs.md`, `evidence/journey/t10_preregister.md`, and
`evidence/journey/t10_runs.md`. M5 already records the four-leg completion.

## Boundary

AO4 is complete at its stated decision + effect criterion. The port's isolated
wet-tyre grip contribution is not measured by the lap-time comparison. Original-
to-port wetness calibration and matched cold-disc braking remain open under B2;
do not reuse the earlier entry-speed-confounded brake ratios as a wet-brake
factor.
