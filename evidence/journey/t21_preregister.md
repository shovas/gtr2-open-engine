# T21 pre-registration — the representative GT car: the fallback record + the per-experiment metadata

**Unit:** earlier review note's remainder, queued by #25.3 ("the queue returns to earlier review note").
**Declared:** 2026-12-18 09:43 host (implementation, on the recurring prompt; no new analysis guidance).

## What #15.5 asks and what already exists

| #15.5 clause | state before this unit |
|---|---|
| why the original falls back to the SafetyCar (series/class filters, championship, profile, CAR-tab, runtime) | the facts exist but SCATTERED: T2's evidence note (the `[ DRIVER ]` pair revert), `gtr2-binary-reverse.md` (the `PlayerFile::Restart` NULL crash + the bisect matrix), `gtr2-shared-telemetry.md` (the identity field) — no single record with each candidate's evidence status |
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

## Deliverables (2026-12-18 09:50 host)

1. **`knowledge/topics/gtr2-car-selection.md`** — the consolidated record: the five-fact
   mechanism chain (the pair revert → the pair edit sticking → the `PlayerFile::Restart`
   rejection with the five-config bisect → the CAR-tab as the game's consistent selector →
   am_diff's fix-stack path), the #15.5 candidate-cause table with per-row evidence status
   (profile CONFIRMED as the fallback's vehicle; runtime CONFIRMED as the failure site with
   the exact check OPEN; series/class filters CORRELATED not isolated; championship OPEN;
   CAR-tab flow OPEN), the open probe spelled out, and the identity-assert usage
   (`--veh-name "Porsche GT3-RS"` for GT runs; T2 proved the assert path 3/3, T17 recorded
   the GT3-RS identity). INDEX row + the cross-link from `gtr2-binary-reverse.md`'s open
   question. No cause claimed beyond the observed runs (the record says so explicitly).
2. **`am_diff.sh`'s `emit_meta`** — the `meta:` block on both sides' `result.txt`:
   `veh/track/mode/engine`, the profile's `[ DRIVING AIDS ]` and `[ Race Conditions ]`
   blocks verbatim (comments stripped), the gallery's `AutoLoadEntry` (or its absence, said
   so), and `fuel=tyres=default` with the reason (no session keys exist). **Standalone
   demonstration** (extracted function, no game run) on the real install root:

```
meta: veh=03064_NGT_PORSCHE_GT3.car track=4Imol mode=corner engine=original
meta: assists: Steering Help="1"; Steering Help Functionality="1"; Throttle Control="2"; ...
meta: race-conditions: Run Practice1="0"; ... Race Start Hour="13"; ...
meta: gallery: no AutoLoadEntry (the game/series default setup applies)
meta: initial: fuel=default tyres=default (no session fuel/tyre keys in [ Race Conditions ]; ...)
```

   `bash -n` + `shellcheck -x` clean (0 findings — the T20 gate stays green).

## Status: the done-when met; the `ci_preflight --mode normal` (review #26.1) runs before
the closeout claim — T21 changed a shared script again.

## Closeout — `ci_preflight --mode normal` (review #26.1), 2026-12-18 09:54 host

`./scripts/ci_preflight.sh --mode normal` → **"every step green (mode=normal)"** — the full
step set: code_quality, doc_refs, compileall, gen_physrp, check_docs, tracked assets,
shellcheck (with T20's two file-wide accepts visible in the files), check_build 166 s, and
all six fuzz steps (netfuzz/filefuzz × standalone/libFuzzer/ASan+UBSan). The shared-script
changes of T20 + T21 are validated at the normal tier — the gate claim is no longer
quick-only.
