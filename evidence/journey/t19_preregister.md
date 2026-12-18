# T19 pre-registration — the pit-service clobber fix (+ the two placed-path gaps as sub-checks)

Recorded 2026-12-18 04:49 host, **before any T19 run** (planner guidance #21.1/#21.2, from
review #21). Evidence base: `evidence/journey/t15_runs.md` (the four-way classification:
**the clobber = the AI state-sync's ownership** — while `aid=1`, the pittest's
`phys_set_fuel(5.0)` and the placement's `phys_set_fuel`/`set_tyre_wear` writes are
overwritten within a frame: fuel 49.5–49.8 instead of 5.0, wear 1.000 instead of
0.9/0.75/0.6/0.45; T5's `fuel 49.79 not 5.0` is this mechanism) and the T15 row's two named
placed-path gaps.

## What is being fixed

1. **The clobber (the primary ask):** the AI's per-frame state sync (the
   `phys_player_to_ai` family — the live object takes pose/speeds/wheels/gear/rpm/**fuel**/
   tread from the full model each step) must **not overwrite state an active pit service
   owns**. Ownership rule to implement: while the car's pit service is running (the pit
   object's service state, `spec_stands` §8.5/8.6), the service-owned fields — fuel, tyre
   tread/wear, the repair/damage state — are written by the service and the sync skips them;
   everything else (pose, speeds, wheels, gear, rpm) keeps syncing unchanged.
2. **Sub-check A (#21.2):** the placed car must establish a lane waypoint —
   `race_pits.c:344-351` currently resets it ("waypoint 64 (branch 0) → not a lane point →
   stop 2→0" 0.03 s after the placement) where the real path gets a mid-lane point + the
   hint chain (T5's AI0 serviced 5.7→10.0 L ✓ as the reference behaviour).
3. **Sub-check B (#21.2):** the placed car's arrival must complete — iteration 5 showed
   **117 samples stuck in `state=approach`**, creeping 0.1–0.6 m/s at the stall, then reset.

## Judged by (in order)

1. **The clobber check (the pre-registered one from #21.1):** a player-side service's
   deltas (fuel → the target, tread → 1.0000, the repair values) **apply and persist under
   AI takeover** — measured from the same T5 forcepit config (`m4_pits/autotest.txt` +
   `cmd=Toggle AI Control@27`), the run's own log values, with `aid=1` in the window
   (the i5 instrumentation kept). Pass = the service values survive ≥1 s after the write and
   through the next sync frames; fail = any overwrite observed (record which field and when).
2. **Sub-checks A and B:** each judged on its own run evidence (the lane waypoint seeded
   and kept; the arrival reaching the stall and the service starting), or filed as a
   standalone engine issue with the exact code path if a fix is out of this unit's safe
   scope (the planner's #21.2 allows filing).
3. **No harness special-casing** (T15's lesson): the fix lives in the engine's sync/pit
   code, not in the test words. Regression: the GTR2 normal gate after the change (the same
   tier as T18's fix).

## Outcomes

- Fix + the check passes → T19 DONE with the before/after (the clobber present in every
  `aid=1` window before; absent after).
- A sub-check that proves out of scope → filed as an engine issue with file:line and the
  repro evidence, the unit still DONE on the primary check.
- If the primary check cannot be made to pass without breaking the AI's own driving state
  (the sync's legitimacy), record the ownership conflict as the classified outcome with the
  exact interleaving (which frame, which field, both writers).
