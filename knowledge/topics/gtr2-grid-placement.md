# Grid data, slot assignment, and the K11 green-launch root cause

Scope: how a car gets its starting pose, and why GTR2 cars were ejected at the green
(K11, release-blocking on gate 2). Read with `gtr2-ground-hat.md` (the HAT was the first
suspect and is **exonerated** — see that file's "HAT flags" section).

## Where the grid comes from

- The grid is the **binary AIW's `[GRID]` section**: `GridIndex=i`, `Pos=(x,y,z)`,
  `Ori=(pitch,yaw,roll)`; the port stores yaw as `Ori[1]`. Barcelona `3Barcelona.AIW`
  `[GRID]` at offset 118, slots 0..34+, e.g. `GridIndex=0 Pos=(190.108,5.951,-180.254)
  Ori=(-0.003,1.578,0.009)`.
- The track's `.grd` is **not** the grid — it is the `PreRacePresentation` cinematic script.
- No `[ALTGRID]` and no `[START]` in Barcelona, so `g_start_loc == 0`.
- Layout: even slots are the near row (z ≈ -180.3), odd slots the far row (z ≈ -185.7);
  x advances ~6.9 m per slot, ~13.8 m per row (staggered two-column start).
- Parser: `aiw_grid()` `game/track.c:8286` — `GridIndex=` sets `g_grid_at`, `Pos=` writes
  `g_grid[i]` and sets `g_grid_on[i]`, `Ori=` writes the yaw and bumps `g_grid_count`.
  `track_grid_count()` (`track.c:10450`) = `min(max(g_grid_size, GAME_FIELD_MAX=104),
  GRID_SLOTS)` = **104** slots even though the file only gives 35.

## `track_grid()` — `game/track.c:10456`

```
if (g_grid_count <= 0) -> 0
clamp index into [0, track_grid_count())
if (!g_grid_on[index])            # a slot the file does not give
    walk j = index-2, index-4 ... while !g_grid_on[j]
    if (j >= 2 && g_grid_on[j-2]) # extrapolate down its own column
        f = (index - j) * 0.5
        pos = g_grid[j] + (g_grid[j] - g_grid[j-2]) * f ; yaw = g_grid[j]
    else index = 0
else if (g_start_loc != 0) pos = g_alt[index]      # [ALTGRID] start location
pos = g_grid[index]
```

Extrapolation stays in the same column, so it can never produce a "between the rows" z.
Diagnostic line `track_grid: <how> given= used= on= count= size= start_loc= pos= yaw=`
(`how` = `grid` | `clamped` | `extrap` | `alt`) added in `38433ff`.

## Slot assignment — `game/ai.c`

- `ai_set_grid(grid_of_slot, n)` (`ai.c:3275`): `g_grid_of[d] = grid_of_slot[1 + d]`
  for `d < n-1`, i.e. **index 0 = the player, index 1+d = entry d, value = 0-based place**.
- Four builders, all consistent with that convention (verified by reading each):
  - `apps_champ_grid()` `main.c:6267` — `grid_of_slot[0] = player's cur_grid`.
  - `apps_season_grid()` `apps.c:6345` — `grid_of_slot[order[i]] = i`.
  - `grid_from_qualifying()` `race.c:15474` — `map[ai_slot(st[i].ai)] = i`.
  - `race_grid_set()` `race.c:15482` — `map[ai_slot(id[i])] = i`.
  - `ai_slot(index)` returns `Bot.slot` = **`1 + d`** (`ai.c:218`, set at `ai.c:3713`),
    so those two `map[]`s are entry-indexed too, not slot-indexed. No off-by-one.
- `bot_make()` (`ai.c:3582`) picks the slot:
  1. `g_grid_set && d < g_wk_room && g_grid_of[d] >= 0` → `grid = g_grid_of[d]`;
  2. else if `g_grid_set` → first slot nobody else has (marks `g_grid_free[]`);
  3. else → sequential `*slot`, skipping `g_pl_grid`.
  Then `track_grid(s, pos, &yaw)`, `b->grid = s + 1`, `b->state = ST_GRID`.
- `w->grid_slot` (the player's slot, `main.c:6250..6280`): from qualifying/season, else the
  `Starting Pos` setting — **`Starting Pos = 0` means random** (`game_rand() % field + 1`),
  so `pl_grid` differs run to run. Never assume a fixed player slot when comparing runs.

**Verified on Barcelona (9 AI + player):** `gridplace:` shows `set=1 room=9 pl_grid=9`,
nine *distinct* slots 0..8, `gnum` 1..9. Slot assignment is correct; it is not the bug.

## Placement pipeline (what actually moves the car)

`start_field(1)` → `ai_start(grid_slot, 1)` → `bot_make(d, 1, ...)`:

1. `track_grid(s, pos, &yaw)` — the raw AIW point (logged `gridplace:`).
2. `snap(b, hint)` — `track_height()` probe; `b->pos[1] = ground + spin_ground_lift()`;
   `sit()` builds the axes. **Only y changes** (logged `gridstage: ... after_snap`).
3. `b->front_z = spin_front_z(b->body)`.
4. `plant(b)` (`ai.c:~3695`) → `phys_place_aiw(b->pos, b->yaw, b->front_z)` → `place_core()`
   → `phys_step_ai(&in, 1/60 s, brake=1)` → `phys_halt()` → `capture(b)`
   (logged `gridstage: ... after_plant`).

## The "+2.3 m x offset" is not a bug

`phys_place_aiw()` (`physics.c:9549`) poses the car by its **front point R**, not its CG:

```c
void phys_aiw_q(float front_z, float q[2]) {        /* physics.c:9540 */
    q[0] = c->aiw_cgx - c->go[0];
    q[1] = front_z + c->aiw_cgz - c->go[2];         /* go = GraphicalOffset */
}
o = P - M*Q      /* M = yaw rotation */
```

With `front_z ≈ -2.3` this yields `q ≈ (-0.003, -2.32)`, i.e. `Δ = (+2.32, -0.02)` at
`yaw = 1.578` — exactly the uniform offset measured on all correctly placed cars
(+2.08 .. +2.78 in x, ±0.02 in z). So the AIW `Pos` is the body's front, and the
difference between it and `b->pos` is expected.

## K11 root cause (evidenced 2026-12-10, `38433ff`)

**Fact — the bad pose.** Entry `d=4` is `04004_GT_SALEEN_S7R.car`. Its stage log:

```
gridplace:  d=4 grid=0 s=0 pos=(190.108 5.951 -180.254)   <- correct slot 0
gridstage:  d=4 after_snap  pos=(190.108 6.290 -180.254)
gridstage:  d=4 after_plant pos=(199.079 6.534 -182.356) front_z=-8.750
```

Every other car moves `(+2.3, -0.02)` from `after_snap` to `after_plant`; d=4 moves
`(+8.97, -2.10)`.

**Fact — the cause.** `front_z` for the Saleen is **-8.750** against **-2.254 .. -2.515**
for the other eight cars. Substituting into `phys_aiw_q` gives `q[1] ≈ -8.99` instead of
`≈ -2.32`, a ~6.4 m error in Q, so `o = P - M*Q` lands the car off its slot.

**Fact — the result.** The car ends at (199.08, 6.53, -182.36): same x as its neighbour
ai0 (199.30) but **3.33 m away in z**, i.e. between the two grid rows, and `wp=0` while
every other car has `wp=886..895` (`ahead_of()` finds no waypoint for a car off the line).

**Fact — the impulse.** Car bodies collide as spheres: `spin: car kind ... sphere ...
r 2.58` (2.50 for others). Two cars 3.33 m apart with r≈2.5 overlap by ~1.7 m. At green
ai0 goes `v 0.6 -> 25.1 -> 43.5 m/s` and `y 6.33 -> 6.26 -> 8.33 -> 9.41 -> 10.49` across
six sim steps, with **no `reloc:` line and no `incident:` line** — so it is not the
relocator and not a logged contact; it is the contact solver releasing the stored overlap.

**Hypothesis (well supported, not yet directly observed):** the sphere overlap between the
mis-posed Saleen and ai0 is what the solver dumps as the ~60 m/s vertical+lateral
impulse. What is *proven* is the mis-pose and its magnitude; a logged car-car contact
event between the two was not captured.

**Answered below:** the `<EXPO>` showroom floor gives `box_z` -8.750 for every car (fix `23f6a2d`); original question: why `front_z` is -8.750 for that model (see below). Fixing that
fixes the pose, the overlap and the launch.

## `front_z` derivation — `game/spin.c:5095..5130`

```c
g_front_z = minz < 1e8f ? minz : -2.0f;            /* whole outside box */
if (g_variant == VARIANT_RACE && g_m->feel.ok) {    /* spec_placement 3.3, sub_589310 */
    float z = g_m->feel.lo[2];                      /* the feelers' box */
    /* then min z over LFTIRE RFTIRE LRTIRE RRTIRE
              LFSPINDLE RFSPINDLE LRSPINDLE RRSPINDLE FWING RWING */
    if (z < 1e8f) g_front_z = z;
}
```

The whole-box pass skips scene/light/disc parts and instances without `SHOW_OUTSIDE`.
Two candidate explanations for -8.750 (**both resolved below - the `<EXPO>` showroom floor; fix `23f6a2d`**):

1. `feel.ok == 0` for the Saleen, so it falls back to the **whole-model box** — and that
   box contains a vertex ~6.4 m further forward than a GT car should have (a stray
   damage/debris/attachment vertex, or a mesh whose instance transform is wrong).
2. `feel.ok` is set but `feel.lo[2]` (or one of the ten named parts) is itself bad.

Discriminating them needs either a `front_z` log at `spin.c:5125`/`5144` or a dump of the
Saleen's part list and per-part z extents.

## Fix (2026-12-10, `23f6a2d`): `<EXPO>` is a showroom condition

`expand_gen_line()` (`game/spin.c:2608`) implements the GEN line's condition tokens: one that
does not apply writes `//` and the rest of the line becomes a comment. It handled `ID`, `VEHDIR`,
`TEAMDIR`, `NOTSPIN`, `SPIN`, the four detail levels, `DASHLOW/DASHHIGH`, `STARTUPGRADES`,
`STOPUPGRADES`, `UPNUMBER` and GEN-string chars — **but not `EXPO`**, which fell through to
`unknown_token_EXPO` and left the line alive. So every exhibition mesh loaded into a race model:
**56 car definitions, 874 `<EXPO>` lines**.

The model then measured the showroom floor as its own body:

- `box_z` (whole-model box) was **-8.750 / -8.800 for every car** — the `*_EXPO_FLOOR` plane,
  which for most cars sits in a `DEBRIS6`/`DEBRIS7` instance and for Saleen/BMW in the root `SLOT`.
- `feel.lo[2]` (root instance, `spec_placement 3.3`) is what `front_z` uses, so only the cars whose
  floor is under `SLOT` broke: **Saleen -8.750, BMW M3GTR -8.800**; Porsche 996 stayed clean at
  -2.216 because its `EXPO_FLOOR` belongs to `Instance=DEBRIS6` (line 399).
- Cutting `<EXPO>` in race models fixed every car at once: `box_z` -2.212..-2.680,
  `front_z` -2.14..-2.68, `front_z_bad` probes 0.

Safety was checked before cutting: all **73 EXPO-only mesh names** are `_EXPO` / `EXPO_FLOOR` /
`WHEELS_EXPO` / `SEAT_EXPO` variants, and where a race part shares the name it exists under
`<LOW>/<MED>/<HIGH>/<MAX>` too (GILLET's `HOOD_A/_B/_C/_D`). `GenCtx.race` is set only for
`VARIANT_RACE`, so the showroom keeps its meshes.

**Result:** GTR2 normal `pass=3 fail=0` (was 0/3), RF1 normal 2/2 PASS, UI smoke PASS.

## Open / next (mechanism 2 **triaged 2026-12-13/15: inherited content gaps** — `gtr2-ground-hat.md:409/:574`, AC5's hole-check; what remains open below is the probes' upkeep and the two unexplained items)

- **Mechanism 2 only** (mechanism 1 above is fixed): the Zhuhai/Monza/Spa/Dubai surface holes,
  plus two Donington defects found while verifying — a real hole at **(721.4, 83.4) with 0 HAT
  triangles** (ai6 falls in and is relocated 23×, a loop) and a **field jam at (675, z≈3)** *(resolved by the safety-car fix `90b5511`)* where
  cars 0,1,2,5,6,7,8 brake to a standstill and are then launched (car8 reached y=535). Ground in
  the launch region is present and sane (heights -1.5..-0.6), so it is not a hole.
- **(historical, pre-V4:** V4 later triaged Donington's relocations as an inherited HAT gap and W12's gate runs are green — kept as this investigation's record**)** — Donington `crash-track` stayed variable (3..30 across four runs) and `ai_lap_max=0`, so gate 2 passed but the ground quality was not yet clean.
- Keep the `gridplace:`/`gridstage:`/`track_grid:`/`front_z:` probes: bounded (9/90/10/10 lines
  a run, `front_z_bad` only on a defect) and they are what localized this.

## Evidence

- `${TMPDIR:-/tmp}/open-gtr2/evidence/k11_gridplace3.stdout`, `k11_gridstage.stdout`,
  `k11_frontz.stdout`, `k11_frontz_probe.stdout`, `k11_frontz_who.stdout`,
  `k11_frontz_badparts.stdout`, `k11_frontz_fixed.stdout`, `k11_donington_hatdump.stdout`,
  `k11_hatdump_barcelona2.stdout`, `k11_hatdump_rf1.stdout`
- Smoke summaries: `evidence/gtr2_smoke_normal_summary.txt`, `k11_expo_fix_quick_run{1,2}.txt`,
  `rf1_smoke_normal_summary.txt`, `k12_gtr2_normal.txt` (pre-fix)
- `dist/rfpc/run/log*.txt` (stage probes), `dist/rfpc/run/hatdump.bin` (HAT dump)
- Commits `38433ff` (probes + root-cause analysis), `23f6a2d` (fix)

## The green gate that left the player's bot on the grid (T18, 2026-12-18)

**Finding (port code, spec_controle_ia family):** `control_green` (`game/ai_tick.c:958`)
released a grid car with `leave_slot` only when `g_race.race || !ctl->is_pl` — for the
**player's car** that meant only in a race session. The journey's weekend sessions
(practice/qualifying/warmup) are not races, so after the session-transition re-plant
(`to_start()` → `gridstage … after_plant` → `ST_GRID`, `wp = ahead_of(start_branch())`,
e.g. wp=5 at Monza) the player's bot was **never released at the green** while the journey's
AI controller drove the car anyway: the state/output desync (`st=0` with `thr_out=1.00`,
`cmd.steer` slamming ±1.0, no upshifts at the limiter), the stale grid waypoint held (the
rivals' `wp` advanced 1225+, the player's stayed 5), the weave off the line, and finally the
vault. The safety nets missed it too: the phase-3 formation branch needs `g_form`, and the
phase-5 `pl_reset` had already been consumed before the re-plant.

**Mechanism at the launch site (the evidence chain in `evidence/journey/t18_run1.md`):**
the slightly off-line car (lat −10…+18) meets **FENCE01** — a vertical catch-fence face
(8.4 m, normal ny = 0.00 exactly) beside the grid-area line (the AIW's `[GRID]` sits at
(320…351, −359…−366), the placement's other plant sequence at (384…433, −334…−338)); the
contact below the CG pitches the nose up, the car rides the face (the energy accounting:
½mv² ≈ mgh over the 45 m rise) and flies off the top (y up to 594 m in one run). T13's
"wall normal" suspect is refined: the normal has no vertical component — the launch comes
from the moment of a base contact.

**Fix `9ccd5a3`** — `… || g_pl_ai` added to the gate (the AI-driven player's car joins the
release like a rival's; a human-driven car is still never grabbed). Verified on the pinned
config: the player's launches 1→0 (max y 131.8→0.0), the field 8→3, the bot
`ST_GRID`→`ST_TRACK` with `wp` advancing along the lap (runs 3→4; fps 13.5 vs 19.0 — the
state/wp evidence is fps-independent). Open/visible: run 1's climb site (340,−352) has no
fence within 8 m (its own instance, not folded into the fix); the original's non-race green
behavior for the player's car is the bounded parity reference (its Monza attrition unmeasured).
