# T21 pre-registration — the representative GT car: the fallback record + the per-experiment metadata

**Unit:** guidance #15.5's remainder, queued by #25.3 ("the queue returns to guidance #15").
**Declared:** 2026-12-18 09:43 host (worker, on the recurring prompt; no new planner guidance).

## What #15.5 asks and what already exists

| #15.5 clause | state before this unit |
|---|---|
| why the original falls back to the SafetyCar (series/class filters, championship, profile, CAR-tab, runtime) | the facts exist but SCATTERED: T2's board record (the `[ DRIVER ]` pair revert), `gtr2-binary-reverse.md` (the `PlayerFile::Restart` NULL crash + the bisect matrix), `gtr2-shared-telemetry.md` (the identity field) — no single record with each candidate's evidence status |
| automate one ordinary GT car with a runtime identity assert | **DONE de facto**: `am_diff.sh`'s fix stack races `03064_NGT_PORSCHE_GT3.car` both sides (T17's 8 valid original runs) and asserts at runtime — `--veh-name` fails on mismatch, `control=0` always asserted (line ~691); T17 recorded `identity: vehicle='Porsche GT3-RS' class='FULL, 2003, NG_2003, 996GT3-RS,'` |
| record vehicle/track/config/assists/setup/initial conditions per experiment | **GAP**: a run's `result.txt` carries identity + track + mode + the sheet metadata, not the assists/setup/initial block |

## Done-when (pre-registered)

1. **The consolidated record**: `knowledge/topics/gtr2-car-selection.md` — the selection
   mechanism chain (the pair revert → the Restart rejection → the CAR-tab as the game's
   consistent path → the fix-stack path) with a candidate-cause table for
   *series/class filters, championship, profile, CAR-tab, runtime* where every row says
   CONFIRMED / CORRELATED / OPEN with its evidence pointer; the open probe spelled out;
   INDEX entry + cross-links. No cause claimed beyond what the runs observed.
2. **The metadata block**: `am_diff.sh` emits a `meta:` block into each run's
   `result.txt` — vehicle, track, mode/engine, the PLR's `[ DRIVING AIDS ]` and
   `[ Race Conditions ]` keys, the setup gallery's `AutoLoadEntry`, and the initial
   fuel/tyre state the config sets (or `default` where none is set) — factored into one
   function and **demonstrated standalone** against the existing PLR/config files
   (no game run required for the demonstration).
3. The GT-car identity assert stays as-is (capability proven); its use on future GT runs
   noted in the record (pass `--veh-name "Porsche GT3-RS"`).

## Out of scope

- No new original-GTR2 run (the assert is already demonstrated by T17/T2's runs).
- No CAR-tab navigation rework (its flaked flow is recorded as OPEN, not fixed here).
- The crash's exact rejecting check stays OPEN (the probe needs the game's own selection
  flow — recorded, not attempted).
