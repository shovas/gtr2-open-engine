# AM2 SafetyCar matched-condition shift subset — preregistration

Date: 2026-12-29. Status: planned before six-run analysis. This is distinct from the stopped five-run comparison in `am2_shift_transient_20261229.md`.

## Question and expected benefit

Does a reproducible 1→0→2 shift-duration or speed discontinuity remain between the original GTR2 and the port in retained same-car, nominally same-weather acceleration traces? A supported mismatch could justify a small, source-backed drivetrain correction; a negative or inconclusive result prevents tuning against the historical mixed-car plateau.

## Inputs and comparability gate

Use only existing `am_diff` original runs 443/444/445 and successful port runs 447/448/449, each `result.txt` plus `telem.csv` under `${TMPDIR:-/tmp}/open-gtr2/evidence/am_diff/`. The candidate metadata names SafetyCar/Imola acceleration, hour 13, FRACE/CURNT Weather 1, Auto Clutch 1 and Shift Mode 3. The initially considered port 443/445/446 set was rejected before this analysis: 443 peaked at 8.6 km/h, 445 at 94.7 km/h, and 446 reached 100 only after 8.59 s. These metadata observations are not proof of effective setup or weather parity. Copy the 12 raw files to a new external `../open-gtr2-evidence/am2_shift_matched_20261229/` bundle with a SHA-256 manifest before analysis. Verify actual player car, track, controls, temperatures, throttle/brake and available effective setup/fuel/tyre/reader-version provenance. Record unknowns. A material identity, setup or input mismatch stops the causal comparison; descriptive metrics may still be reported with that caveat.

## Ordered analysis

1. Read the six raw metadata and CSV headers; tabulate identity, input, temperature and sample spacing, plus duplicate/nonincreasing elapsed times and missing gear rows. Preserve the raw hashes.
2. Sort numeric elapsed times and keep the **last** row for duplicate timestamps, as in the earlier card; compare first-versus-last choice around the shift and speed crossings. Do not interpolate missing gear states.
3. For the first full-throttle 1→0→2 between 75 and 100 km/h, report last gear-1, first/last gear-0 and first gear-2 sample time, RPM, speed and controls. Bound duration by adjacent samples. Compute 80→100 km/h by bracketed linear crossing interpolation and local speed slopes over ≤0.25 s before/after the shift, with sample-width uncertainty.
4. Compare within-original and within-port spread before between-side differences. A material persistent mismatch across the retained runs may justify at most two targeted source/HDV pivots and a **separate** falsifiable code card. If intervals overlap or provenance remains inadequate, state the limited verdict and stop without physics edits.

## Budget, stop and acceptance

Offline only, ≤60 minutes, exactly six retained run pairs and ≤2 source pivots only after a persistent measured mismatch. No game launch, build, conversion, broad sweep or code edit. Stop at missing/corrupt input, identity/setup/input mismatch, ambiguous duplicate handling or inadequate transition samples; preserve the smallest next discriminator. Acceptance is a six-run hashed table, transparent sample-bounded metrics and a supported/unsupported/unknown shift-defect verdict proportional to comparability. Analyzer owns this evidence and external raw bundle; coordinator owns mission, ledger and knowledge updates. Continue through the ordered steps autonomously, as far as prerequisites, authorization, resource limits, and evidence allow. If blocked, record the exact boundary and move to another eligible engine task.
