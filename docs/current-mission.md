# Current mission status — 2026-12-28

The authoritative objective, six unchanged acceptance gates, gameplay milestones,
capability inventory and ordered work queue are in [`MISSION.md`](MISSION.md).

## Latest verified work

The AM3 fuel-burn pilot and its bounded formula-input trace are complete. Three original and
three port SafetyCar/Imola traces have phase-5 full-throttle windows, 50.000 L
session-start readback, at least 0.406 L fuel loss, and no measured-window rise at
0.001 L output precision. Mean loss was 0.4573 L original and 0.4480 L port; sample
SD was 0.01185 L and 0.03650 L respectively. The environment temperatures differ
(about 20.0/27.11 °C ambient/track original versus 22.4/22.78 °C port), so **fuel
parity is not established** and capability 6 remains `INH`. The port direct decrement
formula has no temperature operand; original runtime fuel decrement was not reached
in the bounded trace, leaving its temperature dependence unresolved.

Evidence: [`evidence/am3/fuel_burn_pilot_20261228.md`](../evidence/am3/fuel_burn_pilot_20261228.md)
and local raw traces under `../open-gtr2-evidence/am3_fuel_burn_20261228/`.
Implementation changes are limited to three-decimal fuel CSV output and optional
port telemetry capture / explicit shift scheduling in the existing AM runner.

## Next ordered work

1. **AM3-FUEL-RUNTIME-TRACE** (planned): follow the original GTR2 loader field into
   the live per-step player fuel decrement with a read-only Wine debugger or
   bounded cross-reference analysis. This is conditional on scratch preflight; its
   exact budget, acceptance and evidence path are in [`MISSION.md`](MISSION.md).
2. Reassess the B8 original-scoring route blocker; do not repeat ruled-out menu
   activation probes. Then B2 if a readable original time/temperature contract is
   found. The other queue items remain gated by their documented prerequisites.

No push or tag was performed.
