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

## Probe results — the mechanism CORRECTED (2026-12-18 05:40 host, runs `t19_clobprobe`)

Bounded interleaving probes (14 `state_load` sites in ai.c, the four `phys_set_fuel` call
sites, and the `phys_set_fuel` primitive itself — the forward-declared `glview_log` avoiding
the poisoned gfx layer the physics must not include):

1. **The writer is CORRECT and its writes PERSIST.** The forcepit's service fill runs
   (16 `SET fuelflow target=10.00` events) and `phys_set_fuel`'s own result probe shows
   `arg == result` at 9.57/9.85/6.50… — the value lands and nothing reverts it. The
   `state_load` probes fired **0 times** — no save/restore path touches the fuel.
2. **The reader is the mismatch.** The pittest's log (the check's measurement path) reads
   **49.4 and declining** throughout — because `phys_probe_full` is documented as
   *"the live car, or the model frozen while the AI drives (Toggle AI Control)"* and reads
   `g_pl_on ? &g_pl_full : &g_car` — the **frozen full model** — while the service writes
   the **live object**. The two models carry different fuels for the whole window; they
   converge at the switch-back (`phys_player_from_ai` takes the object's fuel and tread,
   spec 3.2/10.3), so the service's work is not lost — it is *invisible to that reader*.
3. **Premise corrections recorded:** guidance #21.1 named the mechanism as "the AI's
   per-tick `phys_state` sync" clobbering the writes — the instrumentation shows the sync
   never runs in this window (0 `state_load` events); and T15's "overwritten within a
   frame" inference was the same reader artifact: **no overwrite occurs — the observation
   read a different model.** (The values T15 saw, 49.5–49.8 declining, are the frozen
   model's burn.)
4. **Sub-check A reproduced live:** `pitobj: t=42.57 the car's waypoint 6 (branch 0) is not
   a lane point: the lane left (stop 2 -> 0)` — the placed car's lane-waypoint seeding
   fails exactly as `race_pits.c:344-351` describes (T15 saw waypoint 64, this run 6 —
   same class).
5. **Sub-check B not exercised in this run:** the player's pittest stayed `state=none`
   (the forcepit's fill ran without the arrival) — the arrival path needs its own run.

**Outcome shape (per the pre-registration):** the primary check fails *as written* (the
observed log values do not show the service) — with the ownership conflict now classified
to the exact field and both models: the writer (live object, correct, persistent) vs the
reader (frozen full model, documented, blind to the service). Fix candidates: (a) the
service-state readers (the pittest's state line, the HUD's pit view) read the live car
during `aid=1`; (b) the full model follows the service's writes during `aid=1` — the
choice needs the original's Toggle-AI-Control-with-a-stop behaviour as the parity reference
(the bounded original-side observation), or the spec's reading of which model the pit
object's state view is defined on (spec_stands/spec_controle_ia).
