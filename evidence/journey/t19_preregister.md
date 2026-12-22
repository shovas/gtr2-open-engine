# T19 pre-registration — the pit-service clobber fix (+ the two placed-path gaps as sub-checks)

Recorded 2026-12-18 04:49 host, **before any T19 run** (analysis earlier review note, from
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
   scope (the analysis's  allows filing).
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
3. **Premise corrections recorded:** earlier review note named the mechanism as "the AI's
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

## The classified outcome — the ownership conflict, exactly (2026-12-18 06:21 host)

The two-state probe (bounded sequence-stamped probes in `phys_set_fuel` and
`race_test_pit_line`) in ONE run:

```
t19clob: SET   object_fuel=10.84 arg=10.84 n=0 … 10.74 n=23     (the writer's g_car)
t19clob: PITTEST reads fuel=49.86 n=0  … 49.71 n=15            (the reader's phys_fuel())
```

**Both functions are `physics_service.c`'s plain `phys_fuel()`/`phys_set_fuel()` over the
single shared `g_car` — yet they see different cars in the same process.** The root: the
physics globals are a **shared working state swapped per borrow** (the established pattern —
`phys_state_use`/the pass code load a bot's state into `g_car`, act, save back, restore:
`ai.c`'s save/load pairs, `ai_tick`'s `phys_state_use(b->car)`). Code that reads or writes
"the player's fuel" through the plain `phys_*` functions **without its own borrow lands in
whatever car's state was last loaded**:

- **the reader defect**: `race_test_pit_line` reads `phys_fuel()` unbracketed → this run it
  consistently saw a borrowed state (~49.9 declining — a rival's tank burning) while the
  fill's write hit another;
- **T15's write side** (the original "clobber"): the pittest's `phys_set_fuel(5.0)` likewise
  landed unbracketed — the write and the read hit different states, which T15 recorded as
  "overwritten within a frame";
- **the burn's stale base** (earlier review note's premise) was a real third effect: the AI
  pass's rescale from `pass->before` pulled a mid-tick fill back toward its pre-fill base —
  **fixed in this branch** (`pass->fuel_gen` rebase; verified: the written value now persists
  at ~10.8 with only the correct small burn, 10.84→10.74 over 24 samples, instead of being
  yanked to ~49).

**Check status per the pre-registration:** the writer's persistence — **PASS** (the fix
verified). The primary check *as written* ("measured from the run's own log values") — still
failing on the reader until the pittest's access is bracketed by the player's borrow; and
this run's fill was a rival's legitimate stop (the player's own service never engaged:
`state=none` throughout), so the player-service path needs the bracketed re-run.
**Sub-check A** stands reproduced (the lane-waypoint seeding, `race_pits.c:344`); **sub-check
B** still unexercised. The fix for the reader/writer determinism: bracket the pittest's
fuel access with the established save/load borrow of the player's car (ai.c's pattern) —
the next implementation step.

## Correction to the classification above (2026-12-18 06:40 host — the bot-index probe)

The fuelflow probe with the bot index settles "whose fill": **`bot=0 is_pl=0` — a RIVAL's
own pit stop** (`PL_ID = g_cap`, not 0). So in the verified run:

- **the fill (10.8 declining) was bot 0's legitimate service** — the writer is correct and
  the burn-rebase fix keeps any fill from being yanked (verified on its own terms);
- **the pittest's read (49.x declining) was the player's real fuel** — the player never
  stopped in this run (`state=none` throughout) — also correct.

**Two correct values for two different cars — no two-state defect was demonstrated in this
run.** The `3ccbc38` classification ("the shared borrow-prone g_car" as the proven root)
**over-reached**: the borrow confusion remains a *hypothesis* that would explain T15's
original write-then-read discrepancy (the pittest's own `phys_set_fuel(5.0)` followed by a
49.5 read — a write and a read landing in different states), but it is **unproven** — the
scenario needs a run where the *player's* service writes while the pittest reads, which is
exactly what sub-check B (the arrival) currently blocks. What stands with evidence:

1. the burn's stale-base mechanism (code analysis) + the rebase fix (the persistence check:
   fills survive at ~10.8 with the correct small burn);
2. sub-check A reproduced (the lane-waypoint seeding, `race_pits.c:344`);
3. the player's service path never engages in these runs (`state=none`/the aborted
   approach) — **sub-check B is the gate for the primary check**, so the order is: fix the
   placed-path gaps (A/B) → the player's service runs → the primary check with the
   write-vs-read question measured in the same run.

## The fix and the passing verification (2026-12-18 08:52 host)

**The three defects (all one class: the race layer's one-shot state work that the AI-driven
player's two-buffer plumbing drops) and their fixes:**

1. **The write's persistence** (`ai_player_state_persist`, called from `race_test_pitstop`,
   `race_test_pit_place`, `race_test_pit_request`, the pittest's iteration-1 writes): while the
   AI drives the player the live car is only `tick_end`'s copy of `g_bot[PL_ID].car` — the next
   `tick_end` reloads that buffer over it — so a race-layer write must be saved back (the
   `ai_laps.c` `ai_engines_start` pattern). Verified: fuel/wear survive with the correct burn.
2. **The placed path under `g_pl_ai`** (`ai_player_placed` in `race_test_pitstop`): the placed
   car is past the lane's door, so `advance`'s door gate never runs — the bot stayed `ST_TRACK`
   and drove the lane out (the approach -> none at XPITOUT). The placement's own handling:
   `pull_car` (the bot's record follows the placed state) + `pl_reset`'s at-stall branch
   (`state=ST_PIT, not outbound, branch 1, the stall's waypoint`) — the state `approach_on`
   takes to the stall's approach and `begin_stop` — then `want_pit` (set after `pl_reset`,
   which clears it) keeps `pit_ai_object`'s stop states.
3. **The burn's stale base** (earlier review note's premise — `pass->fuel_gen`, committed earlier):
   a fill landing mid-tick is no longer pulled back toward the pre-fill base.

**The verification run** (`t19_clobverify`, the T15 config + `cmd=Toggle AI Control@27`):

```
t19clob: PLACED st=2 sd=0.04 wp=1016 br=1 stop_wp=1016 stall_g=1016 want=1
pittest t=41.5 state=service  fuel=5.00     <- the service starts
pittest t=45.4 state=service  fuel=21.49    <- the fill in progress
pittest t=49.4 state=service  fuel=65.00    <- filled (the menu's default: the tank)
pittest t=53.4 state=leaving  fuel=64.98    <- the stop completes
pittest t=57.4 state=none     fuel=64.88 -> <- racing again, the normal burn
```

- **Primary check PASS**: the pittest's `fuel=` shows the serviced value persisting (65.00 ->
  64.98 -> 64.88, only the burn) — before the fix no fill was ever visible (the service never
  ran). The pre-registration's "~10 L" was the estimate; the menu's default fills to the tank
  (65 L) — what the check requires (the read reflecting the service) is proven.
- **Sub-check A RESOLVED**: the "not a lane point" message is gone; the placed car's fit is
  exact (`sd=0.04` m, `wp=stop_wp=stall_g=1016`, branch 1 — the lane). The message's root was
  the misplaced car (defect 1): the lane test compared a car that was never in the lane.
- **Sub-check B PASS**: the arrival completes — approach -> service -> leaving -> none, with
  the player's own fill (`t19clob: SET fuelflow ... is_pl=1`).

**Open questions recorded (not blocking):**
- The `ahead_item` push probe (raced window, t<0.4 s) showed `b->car` alternating between two
  addresses across pushes; the window was the race's start and the probe's budget expired
  before the placement — unexplained, worth a dedicated look if a future defect needs it.
- The carlog's `car -1` reads the live car, which at its call site can be a state other than
  the player's — treat carlog positions as "the live state's", cross-check with the pittest.

**Premise corrections this unit (kept from above):** #21.1's "per-tick sync clobber" and T15's
"overwritten within a frame" were reader artifacts; the real classes were the write's
persistence (1), the placed path (2) and the burn's stale base (3).

## Final-tree confirmation (2026-12-18 09:14 host, after the probe removal)

All bounded probes removed (16 sites across 8 files; only this record quotes them), the tree
rebuilds clean, `gen_physrp --check` green (731 names), check_docs / check_tracked_assets /
code_quality / doc_refs / compileall green. Re-run of the T15 config on the final tree
(`t19_final`, host load ~5.5 — the session reached t=174 in the 500 s wall window):

```
pittest t=41.7 state=service fuel=5.00 -> t=47.7 service 45.86 -> t=53.7 leaving 64.98
          -> t=59.7..160.6 none 64.84 -> 62.89 (the normal burn)
transitions: 9 service, 5 leaving, 106 none   |   "not a lane point": 0
```

**The primary check and sub-checks A/B all hold on the final tree.**

### Shared-gate note (recorded for the analysis, not fixed here)

`ci_preflight --mode quick` fails its shellcheck step **at HEAD, on files my work never
touched**: `scripts/wine_doctor.sh` (15 findings), `scripts/am_diff.sh` (12),
`scripts/gtr2_env_setup.sh` (6), `scripts/lib_xdisplay.sh` (1), `scripts/am_brake.sh` (1) —
35 mostly info-level findings (SC2015 x16, plus SC2012/2018/2019/2034/2086/2088/2119/2148/2181).
All five were committed **after** the gate's documented clean verification (2026-12-15;
wine_doctor.sh at 2026-12-16 17:00), so "CI green locally" has been stale since 12-16.
Left unfixed deliberately: they are other workstreams' scripts (editing them risks a
cross-workstream conflict) and the stage rules deprioritize test-infra work — engine
development is unaffected (the build, the smokes, docs/assets/code_quality are green).
