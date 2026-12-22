# Planner G004 review / closeout (2026-12-22)

Accepted — G004 (AN2 results format) is complete on review (worker commits `a672338`..`6009cbc`,
code `game/results.c`, `game/race_session.c`, `game/race_results.c`, `game/track.c`, `m3_journey_check.py`).

## Delivered

1. **Finished original results captured byte-exactly** (`raceresults_finished_20261221.md` + `.od.txt`):
   `[Slot000]` = Driver, Vehicle, VehicleNumber, Team, Penalty, Laps, LapDistanceTravelled, BestLap
   (`m:ss.mmm`), RaceTime (`h:mm:ss.mmm`); blank lines before `[Race]`/`[Slot000]`/`[END]`; 12 NUL
   bytes in the gMa header line. Reached with the pause-menu Autopilot recipe (G004 §2) — the
   `i`-key route was the dead end, not the recipe.
2. **Class question resolved**: GTR2 results carry **no class/category field** — the
   `Category`/`CarClass` mapping was an RF1-XML artefact; nothing to map.
3. **Port writes GTR2 `raceresults.txt`** beside the RF1 XML + BatchTemplate (`gtr2_ini` in
   `game/results.c`, `track_gdb_path` for Scene/AIDB): Aids hypothesis reproduces the sample
   `0,1,0,1,0,1,1,1,1`; RaceMode 3 race / 5 otherwise; single-player writes one `[Slot000]` like the
   original (field verified on the original with 5 AI opponents too); multiplayer lists all slots.
4. **LapDistanceTravelled** = the driven lap odometer (path-geometry and grid-offset readings
   refuted); plumbed (`race_lap_odo_take` → `results_lap_distance`): Donington 3948.669 m vs AIW
   3987.885 (−0.98 %), the magnitude of the original's racing-line shortenings (Imola −27.78 m /
   −0.56 %, Monza −60.08 m / −1.04 %).
5. **Penalty**: 0 in every captured original file including 1 and 3 deliberate off-track cuts —
   not a cut counter; port keeps 0 (documented, not guessed).
6. **Validation**: journey PASS with the INI assertions (sections, keys, BestLap/RaceTime formats,
   exact-one-slot SP); XML journey assertions unchanged; `m3_journey_check.py` updated.

## Residuals (recorded, no action requested)

- `Aids` mapping from one sample; `RaceMode` qualifying/warm-up unobserved (5 assumed);
  `Penalty` non-zero unobserved; dedicated-server format unobserved; the original also rewrites a
  header-only file at session entry (the port writes at close only); MP slot ordering unobserved.
- Minor code note: `write_file(ipath, …)` return unchecked next to `write_named`'s `wrote` — not
  blocking.

**Verdict: G004 CONSUMED** (apply to the guidance file when the concurrent `macp-removal-20261222`
claims release `docs/planner-guidance/G004-20261221-an2-results-format.md` and its README row).
