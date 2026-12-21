# AM2 port brake sanity (2026-12-20, 4Monza / 03064_NGT_PORSCHE_GT3)

After `am_brake.sh` fix (`--track`, emit Shift_Up taps in brake mode).

- Command: `scripts/am_brake.sh --engine port --n 1 --start 516 --mode brake --track 4Monza --veh 03064_NGT_PORSCHE_GT3.car`
- Result: EXIT 0. run516: peak 114.7 km/h @15.68s, t100=16.395 t0=19.141 -> **100->0 = 2.746 s** (1198 samples).
- Confirms prior 4Imol/no-motion failures were harness setup (missing shift taps for GT car; track). Not an engine physics issue.
- n=1 sanity only (not a baseline). Original-side comparison still blocked by harness flake.
- Raw: `${TMPDIR:-/tmp}/open-gtr2/evidence/am_brake/port/run516/`.
