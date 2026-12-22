# AN2 results format closeout (2026-12-22)

The GTR2 results format work is complete. The port writes `raceresults.txt` in
the original INI format beside its inherited XML and BatchTemplate outputs.
The M3 journey passes with assertions for both formats.

## Verified results

- Captured a finished original race byte-exactly in
  `raceresults_finished_20261221.md` and `.od.txt`.
- The original `[Slot000]` fields are Driver, Vehicle, VehicleNumber, Team,
  Penalty, Laps, LapDistanceTravelled, BestLap, and RaceTime. There is no class
  or category field, so no `classes=` mapping is needed for GTR2 results.
- The port writes the GTR2 INI file and keeps the inherited RF1 XML output.
- The full Race Weekend journey passes: transitions, finish and menu return,
  four XML result files, positions, and the INI file with seven slots.
- `LapDistanceTravelled` uses the driven lap odometer. Penalty remains zero,
  consistent with the captured original files, including deliberate cuts.

## Recorded limitations

The Aids mapping is supported by one sample. Qualifying and warm-up RaceMode
values, non-zero penalties, dedicated-server output, and original multi-car
slot ordering remain unobserved. The original rewrites a header-only file at
session entry; the port writes on session close. These are documented limits,
not reasons to hold the completed journey result open.

Evidence: `raceresults_finished_20261221.md`,
`gtr2_ini_writer_20261221.md`, and `knowledge/topics/gtr2-results-format.md`.
