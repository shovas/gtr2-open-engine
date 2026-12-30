# AM2 SafetyCar shift transient recheck — preregistration

Date: 2026-12-29. Status: planned before analysis; no game launch or physics edit.

## Question and scope

The earlier differential report described a port 94–96 km/h 1→2 plateau of about 0.25 s and no visible original plateau, but its original comparison sampled at 0.5 s. Later retained SafetyCar/Imola acceleration telemetry exists at roughly 0.05 s on both engines: original runs 452/454 and port runs 447/448/449 under `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/`. This task checks whether a matched, sample-resolved shift discrepancy remains before any gearbox tuning. The existing AM2 endpoint/tail audit concerns a different coast/acceleration question and is not repeated.

## Ordered offline method

1. Preserve each of the five `result.txt` and `telem.csv` files in a new external SHA-256 bundle. Verify car, track, mode, assist/throttle/shift control, setup provenance and capture version. If an effective setup mismatch cannot be excluded, make the verdict conditional rather than claiming a matched physics comparison.
2. Parse elapsed time, speed, gear, RPM, throttle and brake. Report duplicate/nonincreasing elapsed-time counts and whether first-versus-last duplicate choice alters a shift boundary. Select one deterministic dedup rule before comparing durations; do not interpolate a gear state through a missing sample.
3. For the first accelerating 1→0→2 transition in each run, tabulate bracketing row times, speeds, RPM and controls; derive a duration interval bounded by adjacent sample times, not a false millisecond point estimate. Also tabulate 80→100 km/h time and local speed slope around the transition. Disclose gearless/missing rows and any run without that transition.
4. Compare within-engine spread before between-engine differences. Reassess the old 0.25 s plateau claim at its original sampling resolution. Only if a persistent material discrepancy survives, inspect at most two targeted `game/physics_drivetrain.c`/same-car HDV pivots and propose a separately falsifiable code card. Otherwise record the corrected inference and stop.

Acceptance is a five-run hashed table and an explicit supported/unsupported/unknown shift-discrepancy verdict, with sample bounds and setup caveats. Budget: ≤60 minutes offline, five retained files, ≤2 source pivots; no game launch, build, code edit or broad physics sweep. Stop at mismatched identity, ambiguous duplicate handling or inadequate samples, preserving the smallest next discriminator. Analyzer owns this evidence and raw bundle; coordinator owns mission/ledger/knowledge. Continue through the ordered steps autonomously, as far as prerequisites, authorization, resource limits, and evidence allow. If an item is blocked, record the exact blocker and move to the next eligible item; do not wait for another planning run.
