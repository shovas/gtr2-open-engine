# GTR2 safety car parking and the Donington field jam (K11)

## Symptom
On Donington, six to seven of nine AI cars braked to a standstill around **(675–680, z ≈ 3)**
and stayed there for the rest of the run, creeping at 0.2–4 m/s while the rest of the field
queued behind them. `crash-track` for that track swung between 3 and 30 across runs of identical
code, and `ai_lap_max` stayed 0. Earlier notes blamed a "field jam at Barcelona (675, z≈3)" —
**that label was wrong**: the log in question (`686/686 meshes`) is Donington's.

## Root cause (evidenced, fixed in `90b5511`)
A **stationary, solid safety car parked on the racing line.**

- `PhysRival.id == -2` is the safety car (`game/physics.h`, `PhysImpact.rec_id`). The
  collision records that stopped the lead car read
  `J=10838/12666/21231 sound=11 obj=-1 who=1 id=-2` at **(676.4, 3.7)** — a point no `sim`
  line ever reports a car at, because the safety car is not in the AI field.
- **No GTR2 AIW defines `[AUX]`** (34 of 34 checked in `GTR2Steam/GameData/**`), so
  `g_lead.park_ok` (`track_aux(1, …)`, `ai.c:8234`) is always false and `sc_park_home()`
  falls back to `lead_park_wp()` — "No [AUX] 1: at the end of the lane". The body ends up at
  (676.4, 3.7), which is **on the main line**, not the pit lane.
- `Safety Car Collidable` defaults to **1**, so `set_traffic()` (`ai.c`) registers it as an
  immovable rival. Its own comment (`ai.c:8049`) states the design intent: it *"parks on
  [AUX] 1 and stays in the session there (drawn and, with Safety Car Collidable, solid as an
  immovable)"* — sound only when `[AUX] 1` actually puts it in the pits.
- Impact: `coll_pass()` applies `c->vel[k] += q->j * q->e[k] / m40` per record
  (`physics.c`, record loop), so the lead car's velocity collapsed **35.3 → 2.5 m/s in a single
  call** with `thr=1.00 brk=0.00`. `ai_call_end` → `coll_pass` is where it happens (probed
  stage by stage: after `ai_call_passes` nothing is lost; after `coll_pass` everything is).

### Why nothing reported it
`impact_damage()` is called for AI bodies only when `!g_ai_spared || b->pl_car`, and
`g_ai_spared` (spec_contact 11.1, AI phases 1 and 3) is set — so AI body impacts are a **no-op**:
no `incident:` line, no `colbox`/`colai` line, while `coll_recs` (`crec`) still ticks. Probes
placed *after* that gate saw nothing; probes placed *before* it (and in `coll_pass` itself) saw
the impulses immediately. **Lesson: a "no contact logged" result proves nothing until you know
which gate ate the log.**

### What followed was ordinary traffic, not a fault
Once the leader stopped, `keep_gap()` lowered `cap_b` — documented in `ai.c` as the *"traffic
ceiling of the target speed"* — to 5/9/11 m, and the queue crept at 2–4 m/s **by design**,
with `shaftT` 500–1600 Nm available, `clutchT` 1400, `thr=1.00`, `brk=0.00`, and the speed
planner asking for more (`margin_h` 3.9–6.6). All four wheels spun at 23–40 rad/s (160–340 %
slip) on a **dry** track (`wetness 0.00`) because the car was held by the obstacle.

## Ruled out with evidence
| Hypothesis | Result |
|---|---|
| Ground hole | **No** — HAT at the jam is present and sane (−1.08…−0.85 m), point-in-triangle test |
| Wall / kerb / object impact | **No** — 0 non-car AI contacts in the entire run (`sound != 11` never fired) |
| Car–car pileup as the trigger | **No** — the leader was alone, nearest real car 24.7 m away |
| Loss of torque / K12-style engine fault | **No** — `shaftT` 500–1600 Nm at the stall |
| Traffic cap on the leader | **No** — `A=500 B=999999` (both unlimited) at the moment it stopped |
| Speed lost in the AI's own passes | **No** — probing after `ai_call_passes` logged nothing; it is `coll_pass` |

## Fix (`90b5511`)
`set_traffic()` now adds the safety-car rival only when `(g_lead.on || g_lead.park_ok)`:
actually leading, or parked at a real `[AUX] 1`. A deployed safety car stays collidable
everywhere; a parked one stays solid only where it is known to be off the line.

- RF1's AIWs **do** define `[AUX]`, so a parked RF1 safety car behaves exactly as before.
- GTR2 (no `[AUX]` anywhere) no longer has a phantom obstacle on the line.

**Verified:** safety-car contacts 8+ → **0**; speed collapses 3 → **0**; cars now transit
(675–680, 5–11) at **27–38 m/s** (previously 500–750 samples below 1 m/s per car).
Smokes after the fix: GTR2 quick PASS (`crash-track=3`, `ai_path=5590`), GTR2 normal
Donington PASS (`12`) and Dubai PASS (`0`), RF1 quick PASS (`crash-track=0`, `ai_path=4667`).

## Mechanism 2 — the surface holes (triaged: inherited content gaps — verdicts in `gtr2-ground-hat.md`)
Barcelona failed its smoke then (superseded: the gates now run green - GTR2 3/3, W12): 19 relocations, 5 of them the player, looping at a **new scene
gap at (−390, −196)** — `hatdump` shows **0 input and 0 output triangles** covering it, i.e. the
scene has no HATTarget geometry there (inherited gap, like (−474, −195)). Other hot spots:
(−567, −29), (−492, −117) and Donington (721.4, 83.4). All are scene gaps by the
point-in-triangle test; proving inheritance outright still needs `HAT_Dedicated/*.hat` **(done since: `gtr2-ground-hat.md` mapped the format and delivered the coverage verdict - every cluster is port=0 / game=0)**.

## Evidence
`${TMPDIR:-/tmp}/open-gtr2/evidence/`: `k11_collid.txt` (the `id=-2` records),
`k11_collrec2.txt` (contact point vs rival position), `k11_ailoss3.txt`, `k11_stage.txt`
(`coll_pass` vs `end_of_call`), `k11_sc_fix_verify.txt` (after the fix),
`k11_wheels.txt` (wheel speeds), `k11_aistall3.txt` (`shaftT`/`clutchT`),
`k11_hatdump_barcelona.bin`.
