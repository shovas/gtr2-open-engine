# T9 triage so far — the Monza no-lap stall (M5's blocker, a candidate engine finding)

Pre-registration: `t9_preregister.md`. Evidence: `dist/rfpc/run/m5_wet4/log.txt` (config A)
with `m5_wet` (Imola) as the control. Recorded 2026-12-17.

## Premise correction (the pre-registration's fact 3 was wrong)

The race **DID green at Monza**: `green: Race at 17.67 s` (Imola control: 17.30) — the
lights/phase machinery works. The `lights 0 lit 0` line read at t=710 is the **post-green**
state (lights out = normal). The presentation was already exonerated (both runs log the
identical `phase 2: the pre-race presentation` → `phase 2: over`).

## The real anomaly

After the green, **no car ever completes a lap** — `carlog` `lap>=1` count = **0** across
710 s of session: ai0 launches to 65 m/s then most cars park; the player's bot crawls at
full steering lock (`sw=-1.000`, `lat=-12`, 1.3–6.9 m/s) for 690 s.

## The smoking gun — the timing triggers never register at Monza

| `ai aiw:` line | Monza (broken) | Imola (control) |
|---|---|---|
| `line at` | **-1.0** | 4920.1 ✓ |
| `sector 1` | **-1.0** | 1349.5 ✓ |
| `sector 2` | **-1.0** | 3219.2 ✓ |

`g_tline_s[3]` (`ai_lines.c:262`, init `-1,-1,-1`) is filled only by `lines_find()`
(`ai_laps.c:142`): it walks the **branch-0 waypoint segments** and tests each against
`track_triggers()` — the cut answers only where the SCN's `Response=VEHICLE,TIMING/SECTOR`
instance has a plane (`track_scn.c:1143` parses the Response; the trigger mesh is hidden and
the instance marked `trigger=1`). With no hits, the line/sectors stay -1 → **no lap can ever
count** (the trigger order line→s1→s2, `ai_laps.c:74`) and the AI's line-following/pacing
degrades — matching the observed crawling/locking.

## Eliminated suspects (with evidence)

- **The AIW file has the keys**: `sector_1_length=1927.410767`, `sector_2_length=3858.480225`,
  `wp_score=(2,5781.454)` — same key style as Imola's; the AIW read succeeds (`keys read,
  1397 points, lap 5782.6 m`).
- **The mesh exists and case-matches**: both packs index `XSECTOR1.GMT`/`XSECTOR2.GMT`
  (uppercase; the TRK's `xsector1.gmt`/`.GMT` spelling is normalized — `gmt.c` uppercases
  names). Monza's pack additionally has `XSECTOR1JN`/`XSECTOR2JN` (the Junior layout).
- **The Response parses** (`ci_contains`, case-insensitive) on both tracks.
- The presentation, the lights, `procedure_go`, `start_lights`, `start_update`'s green gate —
  all confirmed working (the green happened).

## Remaining suspects (the next instrumentation)

`lines_find()` skips a segment when `branch != 0`, `next < 0` (a waypoint-chain gap) or
`track_triggers()` returns 0 (the plane missing/not intersected). Distinguish with a
temporary debug build counting: segments tested / skipped-branch / skipped-next / hits —
one reproduction run names the exact condition; then the fix (waypoint-chain gap at the
sector stations? the plane's geometry for the JN-variant pack? a scan bound?).

## Why it matters

M5's completing run (the tyre-stop XML) is blocked behind a race that can finish only if
laps count; a lap that never counts is either a **port bug** (fix → M5 unblocked) or a
content/layout fact (record → M5's config changes). Either way the finding stands on its own
as a candidate engine deficiency (earlier review note: it outranks polishing M5).

## ROOT CAUSE (2026-12-17 10:38) — confirmed by instrumentation + file evidence

The instrumented reproduction (`m5_wet5`, pre-registered Config A; `green: Race at 14.32 s`,
0 laps, line/sectors -1.0) printed on the `ai aiw:` note:

    scan tested=1120 br_skip=277 next_skip=0 trig_hit=0

All three skip suspects resolved: **1120 branch-0 waypoint segments were tested, the chain is
intact (0 next-skips), and `track_triggers()` returned 0 for EVERY segment.** The trigger
grid itself is empty — run 4's own collision note said it all along: `grids: ground 40797,
walls 111585, **triggers 0**` and `prof track: triggers ... (0 tests)`.

**The gate** — `trigger_close` (game/track_scn.c:714):

    q->trigger = q->mesh_coll && f->resp ? bit : 0;

`q->mesh_coll` comes from the MeshFile line's `CollTarget=` key. Retail `4Monza.trk` carries
**`CollTarget=False` on all five trigger instances** (xfinish, xsector1, xsector2, xpitin,
xpitout — lines 3337-3368), while Imola's five are all `CollTarget=True` (lines 3859-3888).
At Monza `mesh_coll=0` → no `MeshReq.trigger` → `tri_append_one` (track_build.c:527) never
routes a triangle to `g_trig` → `g_trig.count=0` → `triggers_query` always answers 0 →
`lines_find` never fills `g_tline_s` (-1,-1,-1) → **no lap can ever count**, and every
consumer of the line/sector triggers (AI pacing, split times, pit triggers) is degraded —
matching the observed field: cars launch, then park/crawl, zero laps in 710 s.

Chain of evidence (all observed, no inference gaps):
1. `4Monza.trk` `CollTarget=False` on the five (file read) vs Imola `True`.
2. `collision check: ... triggers 0` at Monza (run 4 log line 141) — the grid is empty.
3. `ai aiw: ... line at -1.0, sector 1 -1.0, sector 2 -1.0 ... trig_hit=0` (m5_wet5).
4. Control Imola: `line at 4920.1, sector 1 1349.5, sector 2 3219.2` (valid) + laps count.

## The fix

`trigger_close`: `q->trigger = f->resp ? bit : 0;` (drop the `mesh_coll` gate; keep the
response gate). Justification: spec_collisions_joueur §27 — the five are found BY NAME and
kept out of the fixed list "whatever their lines", given to the search grid as type-7
triggers; §26 — the RESPONSE gates what a cut sends, not CollTarget (CollTarget marks the
fixed-collision meshes, §3.1). Retail Monza content (CollTarget=False on the five) must work:
the original ships it. A named trigger without a response still does nothing (the plane's
existence is unobservable when a cut sends nothing).

## Original-side evidence examined (run1-3: the original at Monza, T7's coast batch)

- The original's telemetry `lap`/`lapDist` fields are FROZEN at their initial values in ALL
  runs (Monza AND Imola) while cars moved 540+ m — the fields do not track live position
  (format semantics; noted for `knowledge/topics/gtr2-shared-telemetry.md`), so they cannot
  answer the timing question.
- `run1.mp4` (16.5 s of the drive): the original at Monza's grid — the start/finish line
  (checkered band) and the lights gantry ~60-80 m ahead of the player's slot; the car
  launches, passes the gantry at t≈6 s and the line at t≈7-8 s, reaches 153 km/h, then goes
  off into the grass (it never completes a full lap — the harness does not steer).
  Through 430 m past the line the HUD shows `LAP 01/`, `CURRENT LAP` counting up
  continuously (0:04.288 → 0:18.793, never reset), `BEST LAP --:--.--`, and a **yellow flag
  icon throughout** (session = RACE, asserted by the harness's own crop).
- Reading: the grid sits at the AIW loop's end (~80 m before the line — the AIW lap 5782.6,
  the car's lapDist 5782.64; the line lies past the AIW end, as at Imola where line 4920.1 >
  lap 4912.5). A car placed there is past sector 2 in score terms; the lap scores only after
  sector 1 → sector 2 → line (the trigger order, ai_laps.c:74) — i.e. after a FULL lap. The
  original's run1 never completed one, so its HUD showing LAP 01 throughout does NOT
  contradict the original timing Monza; it is equally consistent with "the first crossing
  after the grid does not score". The video therefore does not refute the fix; it also does
  not by itself prove the original's timing fires at Monza — that question needs an original
  run that completes a lap (queued as a follow-up; the port's post-fix run below is the
  primary evidence either way).

## Post-fix verification (running): Config A at Monza with the fixed build

Expected, in order: `triggers > 0` in the collision note, `trig_hit > 0`, valid
`line at/sector 1/sector 2` on the `ai aiw:` note, then laps counting (`carlog lap>=1`).

## Verification (2026-12-17 10:57, run `m5_wet8` = Config A + the fix) — PASSED at load and in the race

Two gates were needed (both found by runtime instrumentation, both in `f1a8142` + `ecf23fe`):

1. **`scn_mesh_line`'s keep condition** dropped the five named triggers' meshes when
   `Render=False` AND `CollTarget=False` (retail 4Monza): `t9probe: trigger_close xfinish
   inst=679 resp=1 bit=0x1 **reqs_matched=0**` — no request existed to mark. The keep
   condition now includes `trigger_for(top->name)`.
2. **`trigger_close`'s gate** (`q->mesh_coll && f->resp`) rejected them for the same
   CollTarget reason. Now `q->trigger = f->resp ? bit : 0` (response per spec §26).

Post-fix (`m5_wet8`), all measured outcomes:

| Signal | Before (m5_wet5/6,7) | After (m5_wet8) |
|---|---|---|
| `t9probe trigger_close … reqs_matched` | 0 (all five) | **1 (all five)** |
| `t9probe load trigger mesh` | none | **xsector1/2, xfinish, xpitin, xpitout with tags 0x1/0x2/0x4/0x8/0x10** |
| collision grid `triggers` | 0 | **52** |
| `ai aiw: line at / sector 1 / sector 2` | -1.0 / -1.0 / -1.0 | **1.3 / 1924.8 / 3855.9** |
| `scan … trig_hit` | 0 | **3** |
| race green | at 14.50 s (but no lap ever) | **at 21.10 s** |
| `carlog` laps | `lap 0` only (0 laps in 710 s) | **`lap 1` × 859 — laps count** |

The line/sector values cross-check against Monza's AIW keys: sector_1_length 1927.41 →
1924.8 + 1.3 = 1926.1; sector_2_length 3858.48 → 3855.9 + 1.3 = 3857.2 (the line at 1.3
offsets both, within the ~1.5 m midpoint-estimate of `lines_find`) — the trigger planes are
where the AIW says the sectors are.

Regression risk to the control (Imola): none by construction — its five were already kept
(`coll=1`) and `trigger_close`'s gate evaluates identically (`mesh_coll=1 && resp` ≡ `resp`);
the keep-condition change only adds requests where none were kept before.

The `t9probe:` lines are temporary triage instrumentation (removed after this verification);
the `scan tested/…/trig_hit` counters ride the existing `ai aiw:` note permanently.

## Regression tier (reviews #13.1, #14.1, earlier review note) — ALL GREEN (2026-12-17 12:33, unit T12)

| Check | Evidence | Verdict |
|---|---|---|
| Different-track smoke | GTR2 quick smoke `3Donington`, PASS 1/1 in 90 s (`green=1 begin=1 crash-track=0 nan-pose=0`; `ai_lap_max=0` expected — a Donington lap exceeds the 90 s window). Log: `${TMPDIR:-/tmp}/open-gtr2/evidence/journey/t9_smoke_quick.log` | PASS |
| Imola control at the post-strip HEAD | `t9_imola_ctrl`: race greened 10.13 s; **`line at 4920.1 / sector 1 1349.5 / sector 2 3219.2` — identical to every pre-fix Imola run**; `scan tested=947 br_skip=177 next_skip=0 trig_hit=3`; laps count (17,019 carlog lines at lap≥1, field to lap 3 at record time); **all three grids byte-identical to the pre-fix runs** (`ground 28958, walls 29235, triggers 10` — m5_wet/m3_journey/m4_pits all the same) | PASS |
| RF1 control (shared trigger code) | `smoke_rf1_wine.sh --mode quick`: PASS 1/1 in 151 s on Toban Long — `green=1 crash-track=0 nan-pose=0`, **`ai_lap_max=1`** (an AI completed a lap through the shared `trigger_close`/keep path). Log: `${TMPDIR:-/tmp}/open-gtr2/evidence/journey/t12_rf1_smoke.log` | PASS |
| (a) non-collidable trigger meshes stay non-collidable | Monza's collision note post-fix: `ground 40797, walls 111585` — **identical to pre-fix run 4**; the 52 new triangles went only to the `triggers` grid; `trigger_close` also clears `MESH_COLL` on the five | PASS |
| (b) no duplicate trigger events | `trig_hit=3` (line + s1 + s2, once each) at BOTH tracks; lap counting one-per-crossing (Monza 0→7 clean, Imola progressive); T10's XML `<Pitstops>1</Pitstops>` (one stop, not doubled) | PASS |
| (c) other named trigger types | T10's own pit stop exercised `xpitin`/`xpitout` at Monza (entry → stall → service → release → race continued to P1); RF1's five go through the same code (smoke PASS, lap counted) | PASS |
| Build identity for #14.1 | the `ecf23fe`→`03d5c6e` game/ diff is exactly the two `glview_log` probe blocks; strip+build 11:05:52 < smoke launch 11:15:10; obj+exe newer than sources at HEAD | PROVEN output-only |

No parity claim: all of the above is port-side; whether the original counts laps in the same
Monza scenario remains unmeasured (the open follow-up named above).
