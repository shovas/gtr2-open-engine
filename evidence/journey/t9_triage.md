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
as a candidate engine deficiency (guidance #12.1: it outranks polishing M5).
