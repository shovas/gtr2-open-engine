# AM2 port brake baseline attempt (2026-12-20)

- Command: `scripts/am_brake.sh --engine port --n 3 --start 510 --mode brake --coast-gear ingear --veh 03064_NGT_PORSCHE_GT3.car` (4Monza default)
- Result: EXIT 1, NO VALID RUNS. All 3 runs (510-512) CROSSINGS_MISSING peak=0.0.
- Telemetry: n=1198 samples each, speed stayed 0.0, gear 0, thr/brk 0.000 throughout (max sample shows no motion). 
- Stdout showed accel+brake commands scheduled ("Accelerate at 8.00 s, held 7.00 s"; "Brake@15.5+6"), but no motion observed.
- Interpretation: grid-start/no-motion failure (same symptom class as prior 4Imol brake-mode note: thr applied/rpm 6442 gear stuck 0; but here telemetry shows thr 0). Likely harness/start condition issue, not a physics measurement. Needs debug (compare to working coast mode which moves on 4Monza).
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/am2_port_brake_baseline.stdout`, `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run510-512/`.
