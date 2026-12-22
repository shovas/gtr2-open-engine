# T18 run 1 — the first pinned-condition launch capture (2026-12-18 00:55–01:14 host)

Pre-registration: `t18_preregister.md`. Pinned conditions: `run/t18_run/CONDITIONS.txt` —
HEAD `740650e`, the baseline config byte-identical (sha `9f726f171119e834`, + the `rfmap`
telemetry word as the one recorded delta), display :96, **fps 25.4**, game cap 400 s,
telemread 20 Hz (`run/t18_run/telem.csv`, 7,182 rows, `mapped+filled … vehicle=03064_NGT_PORSCHE_GT3`).

## The run

11 launch events (carlog y crossing 50 upward), max y **724.8 m**, 33 relocations —
including **the player at the primary target origin: car −1 crossing at t=26.0,
(269.9, −334.9)** (present in both prior runs). Conditions-dependence confirmed again: the
same config class produced 843 / 1044 / 725 m maxima across three runs (fps 10 / 23.8 / 25.4).

## The primary origin — the climb, time-resolved (telem.csv, the player)

| et (s) | position | y | state |
|---|---|---|---|
| 10.85 | (351.6, −348.7) | −24.86 | rolling 13.4 m/s, **gear 0 (neutral), rpm 2467→1175 (idle), thr=brk=steer=0** |
| 11.47 | (344.4, −351.2) | −25.23 | 13.6 m/s, idle, no inputs |
| 11.82 | (340.4, −352.5) | −26.39 | 15.1 m/s — **the climb starts** |
| 11.88–12.57 | (339.5→331.9, −352.8→−354.5) | −25.17→**−19.15** | a steady **41° rise** (6.6 m up over 7.4 m horizontal) |
| 25.15 | (270.8, −340.2) | +15.76 | airborne, neutral/idle, no inputs |
| 25.75 | (270.0, −336.0) | **+51.24** | **vy ≈ 63 m/s upward**, speed 56 m/s |

The HAT under the whole climb is **flat at −26.67…−26.70** (one 28–49 m input triangle,
`input#875`, ter=0) — the car rises up to 7.5 m above it. **No collision geometry within
8 m** of the climb path: the only CollTarget triangles there are TRACK02's flat road faces
(normal (0,−1,0), y −26.68). No wall face explains the 41° line.

The y profile is a slow climb for ~13 s then a violent upward acceleration near et 25.5
(vy 5→63 m/s) — a runaway, not a ballistic arc (it never falls).

## Discriminator status (per `t18_preregister.md`)

1. **Surface material** — LIVE data unavailable on the port (below); offline via the hatdump
   tag + the input-mesh mapping is ready (the origin is TRACK02 road, ter=0).
2. **Wall normals** — measured: none within 8 m (the next probe widens the radius and adds
   the port's `g_walls` list rather than the scene parse).
3. **Suspension** — LIVE data unavailable on the port (below).
4. **Placement yaw** — OPEN and now leading-adjacent: the carlog carries **two interleaved
   series with two different grid formations** (grid A: player (384.3,−339.3) + cars 0–5 at
   (393.7…433.3, −334…−338), 8 m spacing; grid B: all seven at (322.5…351.2, −359…−366),
   ~4.7 m spacing) — the same parked cars logged at both within 0.1 s, and the player's live
   track interleaved with a parked grid-slot track. Cross-links to the grid-placement topic
   (T14's ~0.3° yaw item) and the `Grid Walkthrough=1` profile keys.
5. **AI inputs** — the player's physical inputs are 0 the whole climb (expected: `thr` is
   `unfilteredThrottle` = the device input, not the AI's); the AI's own inputs are in the
   `aitoggle:` lines for the rivals (all parked, v=0, through carlog t≈12.1).

## Telemetry finding (bounded, port-side)

The port's `rfmap` leaves the wheel block and the accelerations unpopulated: in **every**
port CSV `grip_fl = 0.000` constantly, `surf_fl = 0.0` only, `sus_fl ≈ 0`, and `ax/ay/az`
are noise (T17's known 5.33 m/s² corner shows ay mean 0.4, sd 2.0 — no signal). The
**original's plugin writes the same fields with real values** (`am_diff/original/run1/telem.csv`:
`grip_fl` 0.000..1.000, `surf_fl` ∈ {0.0, 2.0, 5.0}). So discriminators 1 and 3 are
available on the original side but not the port's — a bounded rfmap fidelity gap to file
(the shared-map spec's wheel@319 and localAccel@164 are not filled by `game/rfmap.c`).

## Next (run 2+)

- Widen the geometry probe (the port's own `g_walls` dump) around the climb path.
- Resolve the carlog dual-series/two-grid anomaly (grid A vs B — the placement's re-slotting?
  `Grid Walkthrough`?) — it may BE discriminator 4's answer.
- Trace the y-runaway in the physics (the contact/penetration response with the wheel fields
  reading no contact) — one cause at a time per the pre-registration.

## Addendum — the 5.03 s cycle identified: the journey's session transitions (01:40–01:46 host)

The `aitoggle` cycle in the log is **the journey's Race Weekend session ticks**, not a bug
loop: `journey: session 1 -> 5`, `5 -> 6`, `6 -> 7` (practice→qualifying→warmup→race), each
firing the session-boundary path — `journey: session kind N ended, next pressed` →
`to_start()` (`game/race_session.c:88–120`, called at :256/:975) → `ai_drop()` → the message
`aitoggle: the car back to the player without a transfer (placed again)`
(`game/race_control.c:331–333`) → the re-placement (`track_garage`/`track_teleport`/
`track_grid` + `phys_place_aiw(pos, yaw, spin_front_z(0))`), then
`aitoggle: to the AI at t X` (`race_control.c:221`). The transfers land at
**t = 5.02/5.05, 10.02/10.08, 15.07/15.12, 20.10/20.15** in BOTH the baseline and the T18 run
(a 5.03 s cadence), each logging the car's speed at takeover (**6.4–18.5 m/s — the cars are
re-placed while moving**).

**The climb correlates with the second boundary in both runs**: the T18 player's y-departure
at carlog t≈12.07 (telem et 11.82) — ~2 s after the t=10.08 give-back — culminating in the
y>50 crossing at t=26.0 (a **14.7 s climb-to-launch**); the baseline's first player crossing
at t=25.28 with the same ~14.7 s duration implies the same start ≈ t=10.5 (its transfers:
5.017/10.017). Every car is re-placed at each boundary (the grid re-plant), which fits the
multi-car launches (all 6 rivals launch in the T18 run at t=53–201); the launches recurring
long after the last boundary (baseline t=40.5/888.7/1064.5; T18 t=53.9…201.6) remain open —
either the bad state persists per car or there is a second class.

**Exonerated for the climb path** (both methods): the HAT (flat −26.67, `input#875`), the
collision geometry (centroid search AND bbox-overlap search within 1 m of the path: only
TRACK02's flat floor faces — no wall, no ramp), the inputs (zero throughout), the gear
(neutral/idle throughout). The wheel telemetry that could show contact is unavailable on the
port (the rfmap gap recorded above).

**Named code paths for the next probe**: `to_start()`'s placement pose (what `pos/yaw` it
plants for a car that is moving — `track_garage` vs `track_grid`), `phys_place_aiw` +
`spin_front_z(0)`, the `ai_field.c:1051/1184` snap/plant, and the dual gridstage sequences
(A straight-line at (393…433,−334…−338); B staggered at (328…351,−359…−366), where the
`ai0 …` state lines sit) — `to_start` places to the GARAGE (`track_garage`) unless none,
which may explain two formations.

## Correction — the carlog's clock resets per session; the boundary correlation is WITHDRAWN (01:51 host)

The carlog's `t` is the **session clock**, and the journey's four sessions reset it: the log's
t sequence drops three times (t 41.85→3.48→41.95→3.43→41.85→3.80), i.e. **four segments
(0.43–41.85, 3.48–41.95, 3.43–41.85, 3.80)** — one per weekend session (practice/qualifying/
warmup/race; the `green: … at 30.00 s` lines are per-session). The telemetry's `et` is a
different, continuous clock (1.1…230.8, no resets — the map's clock), so **the climb at
et 11.8–12.6 belongs to SESSION 1**, whose AI takeover was at **t=5.017** (not 10.083 — that
transfer belongs to session 5's clock).

Consequences:
- The "interleaved tracks" (the ground path / the climbing path / the parked (384.3,−339.3)
  and (322.5,−363.6) records) are **four sessions' player rows overlapping in t**, not
  multiple simultaneous entities. Within one session the writer emits exactly one `car -1`
  row per 0.25 s (`race_replay.c:1441–1456`, `phys_body` for the player, `car_ai_pose` for
  the rivals).
- **The addendum's "climb correlates with the 2nd session boundary" claim is withdrawn**: the
  climb is ~6.8 s after session 1's t=5.017 give-back and ~29 s BEFORE session 1's end —
  mid-session, not at a boundary. The session-transition placement hypothesis is unproven.
- The two gridstage plant sequences (A/B) and the `to_start()` re-placement remain candidate
  mechanisms but without the timing correlation previously claimed.

What stands from run 1: the pinned capture (11 launches), the climb's time-resolved state
(neutral/idle/zero inputs, flat HAT, no geometry by two methods), the rfmap wheel/accel gap,
and the session-clock structure of the carlog (a required reading rule for every future
carlog-based correlation: **join on the segment, never on the raw t**).

## Segment-aware analysis — the post-takeover elevation pattern (01:55 host)

Split positionally on the clock resets: **four segments = the weekend's four sessions**
(kind 1 practice 0.43–41.85, kind 5 qualifying 3.48–41.95, kind 6 warmup 3.43–41.85,
kind 7 race 3.80–244.17). The telemetry's `et` is the reader's own clock (monotonic to 230.8)
and aligns with **segment 2 (qualifying)** — the climb belongs to the qualifying session.

Per-session player tracks (one `car -1` row per 0.25 s within a segment):

| session | AI takeover (`to the AI at t`) | elevated shortly after | launch |
|---|---|---|---|
| 1 practice | t=5.017 | never (max y −22.7; parked at grid A t≈8.75–29.6) | none |
| 2 qualifying | **t=10.017** | **t=11.82 y=−26.4→climbing** (+1.8 s) | y>50 at t=26.0; y=+82.5 at 28.35; back to ground 32.6; up again 36.8 |
| 3 warmup | **t=15.067** | **t=16.00 y=−23.7** (~3 m up, +0.93 s) | y=+12.2 at 28.4 → **+179.7 (v=100 m/s) at 32.5** → +480 → +592 |
| 4 race | **t=20.100** | **t=24.32 y=−17.2** (~9 m up, +4.2 s) | y>50 at 185.0 and 231.3; excursions to +123 at 235 |

**Pattern: in every session with an AI takeover, the car becomes elevated above the ground
within 1–2 s of the takeover/placed-again event, then escalates to a 50–594 m launch ~10–15 s
later; session 1 (whose car stayed parked at the grid until t≈33) never climbs.** The car
also rolls in neutral with zero inputs from the takeover onward (the telem: gear 0, idle,
thr=brk=steer=0 throughout the climb).

The launches recur within sessions (launch → land/relocate → launch: session 2's y
−26 → −12 → +82 → −25.7 → +13.6; the race session's to +594 at v=100 m/s) — a cycle, not a
single event at a fixed origin. The 11 run-1 launches and the nine-origin both-covered table
from the earlier analysis are consistent with this: **the trigger is the session's AI-takeover
handover, not the ground at any particular site.**

Candidate mechanism (next probe, one cause at a time): the `Toggle AI Control` takeover path
(`game/race_control.c:221–333` — `to the AI` then `the car back to the player without a
transfer (placed again)` → `to_start()`'s placement `phys_place_aiw(pos, yaw,
spin_front_z(0))`) — the handover plants/moves the car above the ground or with an upward
component, and the physics never re-seats it (the wheel fields can't confirm contact on the
port — the rfmap gap). Discriminator 4 (placement yaw/pose) and 5 (AI inputs) now point at
this path; discriminators 1–3 remain blocked/exonerated as recorded above.

## The toggle-necessity data from existing runs (02:01 host)

Per-car maxima from the existing run logs (the launch is not uniformly tied to the toggle):

| run | config | car −1 (player) max y | rivals' max y |
|---|---|---|---|
| `brake1/2/3` (Monza) | `race drive cmd=Accelerate…`, opponents=0 | **0** | — (no AI racing) |
| `t3_roundtrip` (Imola) | `race drive cmd=Accelerate…` | **0** | 0 |
| `t9_imola_ctrl` (Imola) | `race drive` — **no toggle** | ≤74 | **car 2 = 610**, car 8 = 129 |
| `car_03004_GT_VIPER` (Dubai) | `race drive cmd=Toggle_AI_Control@20` | **38** | **car 11 = 572**, car 2 = 245 |
| `car_04142_M3GTR` (Dubai) | `race drive cmd=Toggle_AI_Control@20` | **434** | car 1 = 110 |
| the journey runs (Monza) | the journey's internal toggles | **843 / 1044 / 725** | up to 843 |

Conclusions drawn (and bounded):
- **AI rivals launch during AI racing with no toggle at all** (`t9_imola_ctrl`: car 2 to 610 m;
  `car_03004`: cars 11/2) — the `Toggle_AI_Control` is NOT necessary for the rivals' launches.
- **The player launches only where the player's car is AI-driven** (the journeys; `car_04142`
  with the toggle) — but `car_03004` has the same toggle and its player never left 38 m, so
  the toggle alone is not sufficient either (run duration/track/car differ — Dubai both, so
  the car or the timing differs).
- Non-racing runs (`brake*`, `t3_roundtrip`) never launch anything — **AI racing is
  necessary**; the handover remains a candidate for the player-specific instance only.

So the mechanism is likely **generic to the AI-driving/placement path** (the rivals prove it
without any handover), with the player's session-handover elevation (the segment pattern) as
one visible instance. Next: read the AI's placement/drive path that applies to every car
(`ai_field.c`'s plant/snap at :1051/:1184, `phys_place_aiw`, and what the AI does with the
pose right after planting) — and/or a same-track A/B run: `race drive` + opponents=6 + AI
racing vs the journey, on Monza, to isolate the journey's extras.

## The rfmap gap — exact mechanism (02:08 host, code-read of `game/rfmap.c`)

The port's shared-map writer explains both telemetry defects seen above (and withdraws the
climb's ±1500 "acceleration" reading — those numbers were this artifact, not physics):

1. **`gripFract` and `surfaceType` are never written.** The per-wheel loop
   (`rfmap.c:190–201`) writes `rotation, suspensionDeflection, tireLoad, lateralForce,
   brakeTemp, pressure, temperature[3]` — there is **no `gripFract` and no `surfaceType`
   assignment anywhere in the file**, so telemread reads the struct's zeros (every port CSV:
   `grip=0.000`, `surf=0.0`). The original's plugin fills both (its CSV: grip 0.000..1.000,
   surf ∈ {0.0, 2.0, 5.0}), and its `localAccel` is a real signal (its known 0.769 g corner:
   **ax mean 13.45, sd 1.86** — the lateral axis — with ax ≈ 0.00 on the straight).
2. **The `localAccel` estimate divides by a sub-frame `dt`.** `rfmap.c:151–159` computes
   `(lv − lv0)/dt` where `dt = g_clock − g_rfmap_lv_t`, gated `dt < 1.0` — the map is
   written more often than the session clock advances between samples, so a frame's velocity
   change divides by a ~ms dt and inflates into the observed ±1000–1900 noise (both port
   CSVs; the T17 corner shows no coherent lateral signal where the original shows 13.45).

Impact on T18: discriminators 1 (surface) and 3 (suspension) and any force-based reading of
the climb are **blocked on the port until the rfmap writes grip/surface and fixes the accel
dt** — a bounded shared-map parity fix (the spec fields exist; the original's plugin is the
reference). The original-side CSVs carry all of it, but the original's attrition is unmeasured,
so the launch forces must come from a fixed port map.

### Fix scope (the rfmap parity gap) — ready to implement

`PhysProbe` (`game/physics.h:1216–1239`) already carries the needed quantities:
`int surface[4]` (TERRAIN_SOUND_* under the tyre, −1 in the air), `float wheel_slip[4]`
(the slip angle's sine), `wheel_defl[4]` (m), `wheel_load[4]` (N). The fix in
`game/rfmap.c`'s wheel loop (:190–201) is therefore:
1. `w->surfaceType = ` a mapping from `pr.surface[i]` to the shared schema's enum 0..5
   (telemread's comment: "enum 0..5, not a float"; the original's observed values {0, 2, 5}
   — the mapping must be derived from the spec/`TERRAIN_SOUND_*` names before writing, or
   the data would lie);
2. `w->gripFract = ` the grip usage 0..1 — the source to confirm against the spec
   (`wheel_slip` is the slip angle, not the grip fraction; the physics' "under 0.985 grip"
   quantity at `physics.h:317` is the likely right one — find its accessor);
3. the `localAccel` dt: accumulate over a stable interval (or use the frame dt) instead of
   the sub-frame `g_clock` difference (`rfmap.c:151–159`).

After this, T18's discriminators 1 (the live surface at the origins) and 3 (the suspension
under load) and a trustworthy force trace of the climb become available on the port side.

## The rfmap fixes — verification (02:46 host)

`85b3583` + this follow-up implement and verify the two unambiguous parity fixes:

- **`localAccel` now carries a real signal**: the ring-window estimate (retention 0.4 s,
  the window accepted at 0.15–0.4 s) — verified on a fresh port corner run: **104/104 moving
  rows non-zero** (ax mean 1.10 sd 9.17, az mean −2.21 sd 14.78 — launch/braking dynamics),
  against the old build's mean −1.9 sd 21.7 noise and the interim all-zero bug (two rounds
  of debug: the first version's `!g_rfmap_lv_w0` tested an array address — always false —
  so the window never seeded; the second kept samples 1.0 s but only accepted a ≤0.4 s
  window, so the scan always broke on an over-age sample. Both are recorded here as the
  debugging trail; the bounded `rfmapdbg:` prints were removed after the check).
- **`surfaceType`** is written (the enum order verified: the port's `TERRAIN_SOUND_*`
  DRY/WET/GRASS/DIRT/GRAVEL/RUMBLE maps 1:1 onto `rf_shared.h`'s 0 dry/1 wet/2 grass/
  3 dirt/4 gravel/5 kerb; −1 in air and ≥6 → dry). **Positive control still pending**: the
  player touched only dry tarmac and air in both verification runs (surf_fl 0.0 throughout),
  so the mapping is logic-verified but not yet observation-verified — the next run must put
  a wheel on grass or a kerb.
- **`gripFract` stays unwritten** (open): the schema says "contact patch sliding fraction";
  the original's own values (0.19 mean through the 0.769 g corner, 0.98–1.00 at launch)
  calibrate the target, but the port's candidate sources (`grip_used` — different meaning
  for the AI vs player tyre models per `physics_internal.h:302-304`; `tyre_use`; `vc`) need a
  both-sides comparison before writing a number that would lie by resemblance.

**Side observation (pre-existing, recorded for T17's context):** both verification runs
stalled the engine mid-corner (gear → 0, rpm → idle under the full-lock scrub at low speed,
v 15.7 → 3.2 in 0.5 s) — the banked T17 runs show the same stall at ~18 s, just after their
window closed (16.30..17.75), which is why they validated and these two did not (windows
16.32..18.68 caught the stall). The stall timing is run-to-run variable; the banked T17 set
is unaffected.

## Run 3 — THE MECHANISM: the fence vault (03:00–03:04 host)

Conditions: HEAD with the accel-fixed rfmap, display :96, **fps 13.5** (vs run 1's 25.4 —
a host-load condition to note), 6,929 telemetry rows, max y 132 m, launches present.

**The climb's site differs from run 1's**: run 3's player climbs at **(304–307, −363…−365)**
— formation B's line — rising almost vertically (45 m up over only 3 m horizontal) from
y −20.8 (et 17.25) to +18 (et 19.6) while v decays **28.1 → 4.9 m/s**. The energy closes:
½mv² at 108 km/h ≈ mgh over the 45 m rise — the car's kinetic energy converted to potential
by **riding up a face**.

**The face exists (bbox-overlap probe at the site): `FENCE01.gmt` — a VERTICAL-FACE triangle
spanning y −26.57..−18.18 (8.4 m tall), 87×9 m, normal (−0.10, 0.00, −1.00)** — a catch
fence right where the car climbs. (The same probe also returns the flat TRACK02/TERRAIN03
floors and small kerb-like slopes; no other vertical structure within 6 m.)

**Refined mechanism (T13's suspect (i), now with the site):** the AI-driven car reaches the
fence at 108 km/h; the fence's normal has **ny = 0.00 exactly**, so the direct impulse is
purely horizontal — the vertical launch comes from the **moment**: the contact at the fence's
base (below the car's CG) pitches the nose up, the car climbs the 8.4 m face (scrubbing off
most of its speed — the observed 28→5 m/s), and the residual velocity carries it off the top
into the further flight (this run's max y 132). The energy budget and the near-vertical path
both fit. The pre-registered discriminators now answer: **#2 (wall normals) = the FENCE01
face at the site**; #1/#3 remain blocked on the surf positive control (all four wheels read
0.0 across this run — the player never left tarmac/air, so the mapping is still
observation-unverified); #4/#5 (placement/AI inputs) become secondary — the AI drove the car
into the fence at speed, which is the input question now (why the line reaches the fence).

**Still open for the verdict:** (a) why the AI's line ends in the fence at (306,−364)
(the waypoint/pathing at that site — `wp` values in the aitoggle lines are available); (b)
parity — whether the original's cars vault at Monza's fences too (the original's attrition is
unmeasured; the fence and the collision response are shared content, but the response code
is the port's); (c) the surf positive control run.

## Run 3 addendum — the AI-side chain into the fence (03:09 host)

The player-bot's `aitoggle:` states through the climb corridor (x 300–390, z −370..−330)
show a two-part failure:

1. **The waypoint is stuck at the grid-era index.** Every climbing line reads **`wp=5`** —
   exactly what `ai_field.c:1159` assigns at placement for `ST_GRID`
   (`b->wp = b->state == ST_GRID ? ahead_of(b, start_branch()) : -1`) — while the normal
   driving lines elsewhere in the same log read `wp=1225/1226/1238/1113` (the racing line).
   The bot drove away from the grid without ever advancing its waypoint, so its target
   remained the grid-ahead point behind/beside it.
2. **The control response to that target**: `thr=1.00` pinned, `rpm=8406` (the limiter) in
   gear 1, `sw` slamming full-lock alternately (+1.000 → −1.000 → +1.000 …), `lat` swinging
   −10.2 → +18.1 → −7.7 m — the car zigzagging (z −368 → −341 → −368) at full throttle
   straight into **FENCE01** at (303–307, −365), where the fence vault (run 3's mechanism)
   fires.

**Chain:** the session's AI handover/placed-again leaves the bot in the grid state with
`wp=5` → the AI steers full-lock toward the stale grid waypoint, throttle pinned → the
off-line zigzag → the fence contact below the CG → the 45 m ride-up and the launch.

Named candidates: `ai_player.c:503–528` (`ai_player_session` — `state = ST_GRID`,
`slot_armed = 0` on every "placed again"), `ai_field.c:1159` (the grid wp assignment), the
wp-advance path (where a bot on the line advances `wp` — the advancement evidently does not
run or is reset while the car is already moving). The connection to run 1's climb site
(340,−352) is NOT established — that site's geometry probe found no fence within 8 m, so
run 1's climb may be a second instance with a different face or an unexplained one; run 3's
is the fence.

Parity remains open: the fence, the AIW and the placement are shared content, but the
`ai_player`/wp logic and the collision response are the port's — the original's Monza
attrition is still unmeasured (the bounded original-side question of the T16/T18 line).

## The two grids identified from the AIW (03:23 host)

`GameData/Locations/Monza/3Monza.AIW` is text — its `[GRID]` section gives the official
slots: `GridIndex=0 Pos=(320.415,-26.586,-363.407)`, `GridIndex=1 Pos=(325.994,-26.604,-359.434)`
… (`startinggrid=112`, `[Waypoint] number_waypoints=1397`, `lap_length=5782.64`).

- **Formation B (322–351, −359..−366) = the AIW's official grid** (the second `gridstage`
  plant sequence lands on these slots: `d=0 after_plant (328.146,-359.637)` ≈ slot 1).
- **Formation A (384–433, −334..−338) = the other plant sequence** — a grid ~65 m from the
  AIW's. The player's run-1/2 sessions started at A, run-3's climbing car came from A too.
- **The fence-vault site (306, −364) is at the AIW grid's western edge** (slots start at
  x=320) — the car driving away from its planted slot ran into FENCE01 beside the grid.

So the interlocking picture: the placement plants at A while the AIW's grid (and its
waypoints' numbering around the start) belongs to B; the bot's `wp=5` (the grid-ahead index)
and the stale-target deadlock then play out in the space between the two grids, ending in the
fence. The grid-placement topic (T13/T14's ~0.3° yaw item) now has a much larger candidate
discrepancy to check: **which grid the placement should use** (the AIW's `[GRID]` vs whatever
produced A) — cross-link for the grid-placement work and for T18's fix choice (the fix may be
"plant on the AIW grid" rather than the wp logic alone).

Open checks for the next probe: (a) parse the AIW's waypoint 0–10 positions and confirm
`past_plane` never fires for wp=5 from the car's trajectory (the deadlock proof); (b) why two
plant sequences ran (which session/placement path each belongs to); (c) the original's grid
at Monza (parity: the original reads this same AIW — its grid must be B).

## The wp5 deadlock proof + the state desync (03:30 host)

The AIW's waypoints (parsed from `wp_pos=` lines, 5.0–5.1 m apart, running toward −x):

```
wp3 (305.93, −359.66)   wp4 (300.87, −359.14)   wp5 (295.84, −358.63)   wp6 (290.74, −358.12)
step wp5→wp6 = (−5.10, +0.51)
```

**`past_plane` for wp5 from the climbing car's position (305.0, −364.7):**
(c0−ref)·(c1−c0) = (−9.16)(−5.10) + (6.07)(0.51) = **+49.8 > 0 → not past → no advance** ✓
— so wp5 was **ahead and correct**, the car was 6–7 m off to the side (the logged lat −6.17
matches the geometry: Δz ≈ −6.07 against wp_perp ≈ (0.10, 0, 0.995)), and the car **never
reached it because FENCE01 is between the car and wp5** (the fence contact at x≈306, ~4–5 m
beside the line where wp3–wp5 run). The earlier "stale/behind waypoint" reading is therefore
refined: the waypoint logic was doing its job; **the fence cuts across the space just off the
line where the car was running**.

**The remaining anomaly is the state/output desync:** the climbing `aitoggle` lines read
**`st=0`** — the port's *waiting* state ("waiting (0), where it stands", `ai_player.c:337`)
— while the same lines output `thr=1.00` pinned, `sw` slamming ±1.0, `g=1` at the 8406 rpm
limiter (no upshift ever) and `brk=0.00`. A waiting bot should hold the brake and produce no
drive; this one produced full-lock full-throttle motion. Either the state label and the
controller are desynced after the handover ("placed again" → the state reset) or the
aitoggle's thr/sw fields report the car's actual inputs from a different source — next probe:
which writes those fields and what state the bot's machine reports in the same frames.

Net: the launch mechanism for run 3 = **the car runs slightly off the line (the weave, cause
now narrowed to this state desync) into the fence that sits beside the grid-area line → the
base-contact moment → the vault**. The weave's own cause (why lat swung −10…+18 before the
fence) is the last open step before a fix candidate.

## THE ROOT: the player's bot is not released at the green in non-race sessions (03:37 host)

`game/ai_tick.c`, `control_green()` (:957–965):

```c
if (b->state == ST_GRID && tick->release && (g_race.race || !ctl->is_pl)) {
    leave_slot(b);            /* the green's release: ST_TRACK + wp = ahead_of(...) */
```

- The release requires `g_race.race || !ctl->is_pl` — **for the player's car (`is_pl`) it only
  fires in a RACE session**. The journey's weekend sessions (practice `kind 1`, qualifying
  `kind 5`, warmup `kind 6`) are not races → **the player's bot never receives `leave_slot`
  at the green** while every rival (`!is_pl`) does.
- The safety nets also miss it: the phase-3 formation branch (:936) needs
  `g_race.phase == 3 && g_form && !b->form_done`, and the phase-5 `pl_reset` (:930–934) is
  consumed **before** the session-transition re-plant — `to_start()` (the journey's "next
  pressed") re-plants the car at the grid (`gridstage … after_plant`, `state = ST_GRID`,
  `wp = ahead_of(b, start_branch()) = 5`) *after* that moment, with nothing left to release
  it. `phase_state()` itself reads the global `g_race.phase` correctly — the state simply
  never gets re-derived.
- Meanwhile the journey's AI controller ("to the AI") drives the car regardless — producing
  `thr_out=1.00`, `cmd.steer` slamming ±1.0, `gear=1` at the 8406 limiter (no shift: the
  grid state's drive logic), from `ST_GRID` with `wp=5` — the state/output desync
  (`ai_player_debug_line`, `ai_player.c:690`, confirms the fields are the bot's own).

**Complete chain (all three runs' observations unify):**
the journey's session transition re-plants the player's car (`to_start` → ST_GRID, wp=5)
→ the non-race green gate skips its release → the AI drives it anyway (the desync: full
throttle, the grid wp, no shifts) → the weave off the line (lat −10…+18) → **FENCE01** beside
the grid-area line → the base-contact moment → the 45 m ride-up → the launch (the energy
accounting closes; run 1's (340,−352) site remains its own instance — likely the same fence
line further along, unverified).

**Fix candidates (rule 2):** (a) drop the `g_race.race` requirement for `ctl->is_pl` in
`control_green` (release the player's bot at every green, like the rivals) — the minimal,
spec-reading fix; (b) re-derive the player's bot's state when the session is already past
its release at plant time. Parity note: the original's `spec_controle_ia`-family behavior for
the player's car in a non-race session's green is the reference — the bounded original-side
observation still outstanding.

## Rule 2 — the fix VERIFIED (03:49 host, runs 3 → 4)

Fix `9ccd5a3`: `control_green` now releases the player's bot at the green when the AI
drives it (`… || g_pl_ai`), leaving the human-car protection intact.

| metric | before (run3, pre-fix) | after (run4, fixed) |
|---|---|---|
| player y>50 crossings | **1** at t=24.7 (300,−366) — the fence | **0** |
| player max y | **131.8 m** | **0.0 m** |
| all cars y>50 crossings | 8 | 3 |
| player-bot state | `st=0` (**ST_GRID**) for the whole climb | **`st=4` (ST_TRACK)** from the green on |
| player's wp | stuck at 5 | **advancing along the line** (1109→1110→1114, then 1…48…1114 around the lap) |

The mechanism-level evidence (the state and the wp behavior) is fps-independent; the run
conditions differed in host load (13.5 vs 19.0 fps) — recorded as the one non-identical
condition. The remaining 3 launches in run 4 are rivals' (the rivals' release was never
gated — their launch class is a separate, smaller instance; the player's weave-driven
secondary launches may account for part of the 8→3 field drop).

With the cause named (rule 1) and the fix verified on pinned conditions (rule 2), T18's
pre-registration outcome is **"cause + fix"** — pending: the original-side parity note
(rule 3: bounded — the original's `spec_controle_ia` behavior for the player's car in a
non-race green is the reference; the original's Monza attrition remains unmeasured) and the
analysis's review.

## Review #24.2 — the GTR2 normal gate (04:14 host): PASS 3/3

`./scripts/smoke_gtr2_wine.sh --mode normal --timeout 150 --jobs 1` → `result pass=3 fail=0
total=3 elapsed_s=451` (rc=0), with the `9ccd5a3` fix and the rfmap/doc changes in the tree:

| case | result | key figures |
|---|---|---|
| `donington_viper` (3Donington) | PASS | green=1, ai_lap_max=1, crash_per_km 1.62 (gate 25), player-crash=0, nan-pose=0 |
| `barcelona_bmw` (3Barcelona) | PASS | green=1, ai_lap_max=1, crash_per_km 1.12 (gate 27), player-crash=0 |
| `dubai_porsche` (4Dubai) | PASS | green=1, crash_per_km 0.00 (gate 26), player-crash=0 (ai_lap_max=0 = a lap longer than the window, expected) |

Three other tracks green with the shared-AI change in — the regression tier of review #24.2
is satisfied and recorded.

## T3 follow-up 1 — the surfaceType positive control: CLOSED WITH A FINDING (04:30 host)

The control was run three ways (the forced steer-off `t3_surfctl` at 55 m/s, plus the three
full-journey runs whose players race complete laps — kerbs unavoidable): **every wheel sample
reads 0.0**. The write path is verified sound end-to-end (the shared `rf_shared.h` — telemread
includes it; the tread-temps in the same struct arrive with real values, 12 distinct; the
`surfaceType` assignment is in the built wheel loop), so the zeros are the *source*:

- `pr.surface[i]` = the wheel's **terrain class** (`w->contact && w->terrain ? w->terrain->sound : -1`,
  `physics_state.c`), and **no GTR2 track ships a TDF** (none found anywhere in the install) —
  so `terrain_for()`'s no-TDF default returns ter 0 for *every* material, and kerbs/grass
  report DRY just like the asphalt. On a no-TDF install the terrain-class source **cannot**
  produce a non-zero SurfaceType at all.
- The original's plugin reports **{0, 2, 5}** at Imola — grass and kerb — so it classifies by
  something the terrain class does not carry (evidently the **material name**: the port's own
  `rf_shared.h` even documents `terrainName[16]` as "TDF material prefixes").

**Divergence by construction:** as written, the port's `surfaceType` is always dry where the
original discriminates. The fix direction (recorded for the T3 follow-up): classify from the
contact's **material name** (reachable via the contact triangle's prim → the material, the
same name `terrain_for()` matches on), with the prefix rules the original's values imply
(ROAD/ASPHALT→0, GRASS→2, RMBL/KERB→5, SAND→4, DIRT→3); do NOT synthesise extra terrain
blocks for this — the HAT build's Dry rule would change the ground itself.

## T3 follow-up 2 — gripFract CALIBRATED (04:37 host)

`grip_used` (the tyre's grip used — the field the game's own ABS/TC/the automatic box read,
"held to 1, 0 in the air") is now carried through `PhysProbe.wheel_grip[4]`
(`physics.h` + `probe_car`) and written as the shared map's `gripFract` (clamped 0..1).
Calibration against the original's observed values on the same T17 corner maneuver:

| phase | port (`grip_used`) | original (plugin) |
|---|---|---|
| accel/launch phase | **0.990–1.000** (mean 0.995) | 0.980–1.000 |
| corner window (16.3–17.75) | 0.000–0.320 (mean 0.085) | 0.000–0.370 (mean 0.192) |

The launch agrees to ~0.02; the corner has the same near-zero shape with a small mean
difference (0.085 vs 0.192 — the runs' own loading/line differ; both sit far below the
launch, exactly the original's pattern). The schema's "contact patch sliding fraction" is
therefore approximated by the grip-used quantity with an observed match, not a look-alike:
the source, the clamp and the calibration are recorded here. Both T3 rfmap follow-ups are
now closed (surfaceType closed-with-finding above; gripFract calibrated here).

## Calibration wording correction (Review note 04:38 — accepted)

The "observed match" phrasing above overclaims the corner. Stated with an explicit tolerance
on the 0–1 scale:

- **Launch/accel phase: MATCHED, |Δ| ≤ 0.02** (port 0.990–1.000 vs original 0.980–1.000).
- **Corner magnitude: NOT matched** — 0.085 vs 0.192, a 2.3× ratio (an absolute Δ of 0.107,
  which no honest ±0.1 tolerance covers). What IS established there: **the same near-zero
  shape** (both 0.000–0.3x, far below the launch, correct per-wheel behaviour in direction).

So the follow-up's status is: **`gripFract` written from a semantically-correct source with
the launch-phase parity proven and the corner magnitude open** — not "calibrated" without
qualification. The plausible contributor to the corner gap is T17's own recorded speed
mismatch between the sides (the original's window ran ~15 % faster → a higher lateral load →
a higher usage; the direction fits) — recorded as a hypothesis, not a measurement; settling
it needs the speed-matched repeat (the same open item as T17's follow-up).
