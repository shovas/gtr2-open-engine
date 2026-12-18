# GTR2 ground (HAT) and no-TDF tracks

## Symptom
GTR2 Donington on the MSVC probe build: `session: Race begins` and `perf drive` present, but the
player was relocated every check with `why=crash-track ... wheels 4 without ground 4` (3031
relocations in a bounded run), the car stuck near the start. `nan-pose=0` (finite, not NaN).

## Root cause (evidenced)
- `phys_wheel_surface()` counts wheels with no ground triangle under them; `track_ground()` missed at
  every wheel hub (`tg=0 tri=0 gy=-9999`).
- The ground query uses the HAT (`game/hat.c`), built from the scene's HATTarget meshes
  (`ground_gather()` -> `hat_build()`).
- GTR2 Donington ships **no `.tdf`/TerrainDataFile** (no `terrain.tdf` anywhere in the install;
  `GameData/Locations/Donington` has `.gdb/.grd/.trk/.AIW` but no `.tdf`).
- `tdf_load()` returned early with `g_ter_count==0`, so `terrain_for()` mapped every material to
  `TER_NONE`. `hat_build()` rejects `ter >= ter_count || dry[ter]==0`, i.e. all 29854 triangles
  (`rej_ter=29854, used=0`), and (with no triangles) makes the game's 1-triangle fallback at the origin:
  a degenerate HAT `w=1 h=1 count=1` centred at 0,0 with 8 m cells, while the track is at ~x=386..625,
  z=90..170. Hence every query missed.

Evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/hat_build_dbg.txt`,
`msvc_gtr2_ground_miss.txt`, `msvc_gtr2_fix26b_rebuildhat_donington.txt`.

## Fix (`game/track.c`)
- `tdf_load()`: when no TDF is found, install a minimal default road-like terrain (dry/wet 1, legal,
  dry sound) so HATTarget ground can be built; log `tdf: no TerrainDataFile found; using default terrain for ground`.
- `terrain_for()`: if no terrain matches but a default exists (`g_ter_count>0 && g_ter_match_count==0`),
  return terrain 0. RF1 (which has a TDF with matches) is unaffected.

## Result
Donington: `track ground: 29854 triangles of the scene, 29447 kept ... 40458 triangles ...` (was 1).
RF1 + GTR2 smokes: `Race begins` + `perf drive`, player-crash=0, nan-pose=0 (MSVC). Zig GTR2 shows 2
occasional AI crash-track recoveries (airborne cars) and 6 Vehicle Removals in 75 s: normal racing.

## Cache key
`ground_key()` hashes `g_ter_count`, each terrain's `dry`/`sink` and the match prefixes, so the stale
degenerate `3Donington.hat` cache is invalidated and rebuilt after the fix.

## Ground holes on 3Monza / 3Spa / 4Zhuhai (2026-12-10, K3)
All three use the default-terrain path (no TDF anywhere in the install) and build non-degenerate HATs
(Monza 42001 kept, Spa 57925 kept, Zhuhai 45982 of 61715 scene triangles), yet local holes remain:
- **4Zhuhai**: 7 fall-through points in a ~30x30 m area (x 6..34, z -34..-3, track y ≈ -302..-305).
  Cars fall ~8.5 m, are relocated back up, and fall again: **1138 crash-track relocations in 180 s,
  all AI** (ai0/ai1/ai3..ai7 x 162 each, t=9.85..53.2), `player-crash=0`, `nan-pose=0`.
- **3Monza**: 1 player relocation (t=10.25, v=1.1, "wheels 4 without ground").
- **3Spa**: 2 player relocations at the same spot (t=52.9/55.0, v≈2, to (-102.4,-13.4,846.4)).
- Evidence: `${TMPDIR:-/tmp}/open-gtr2/evidence/k3_missing_tracks/` (`run.log`, `summary.txt`).

### Open question (task K11), resolved below: scene gap vs build/probe bug
Diagnostic assets already located:
- `tools/hatcheck.py` compares a `hatdump` run against **the game's runtime cache format**
  (`UserData/LOG/HAT/<scene>.hat`: gzip, magic string, checksum, grid origin/scale, then
  counts/vertices/triangle tree). The install has **no** runtime cache (count 0).
- The install ships `GameData/Locations/HAT_Dedicated/*.hat` for **all 34 tracks** — but in a
  **different prebuilt format** (gzip; decompressed starts `//[[gMb1.000f (c)2004    ]] [[` + binary
  header + embedded text `Ver 0.08 This file is...`); `load_game()` as written in `hatcheck.py` does
  NOT parse it. Parsing it (or the scene directly) would show whether the original ground covers the
  holes.
- Our cache format is `hat_write()`/`hat_read()` in `game/hat.c` (`HatFile` header, then triangles,
  vxz vertices, start/items/kbox arrays, FNV-ish `sum`).

## HAT flags, winding and `tris_overlap` — 2026-12-10, K11 (EXONERATED)

Raised as a candidate cause of the green launches: the AI's wheel probe is
`hat_surface(..., any = 0)`, which per the comment at `track.c:~10570` *"a triangle that
lies over or under another (the game's flag) is not kept that way"*. So a wrongly flagged
road would leave the AI wheels with no ground (burnout -> grab -> catapult). All three
parts of that theory were checked and **failed to hold**:

- **Flag semantics are as designed.** `hat_query()` (`hat.c:1718`) skips `t->flag`
  triangles unless `keep_flagged`; the flag comes from `list_flags()` (`hat.c:1163`), which
  marks both members of any pair whose 2-D boxes overlap and that pass `tris_overlap()` —
  a vertex strictly inside the other's **1 mm-shrunk** sides, or two sides crossing more
  than 1 mm from their ends.
- **Flagging is normal, not a discriminator.** Barcelona: **12889 / 43276 = 30.0 %** flagged.
  RF1 Toban (same pipeline): **11075 / 63456 = 17.5 %**. RF1's grid slots 0 and 1 are also
  covered by flagged triangles (slot 0: both, slot 1: one) and RF1 launches nothing.
- **The flagger is correct.** The two triangles covering the Barcelona pit straight are a
  clean quad split (shared diagonal, third vertices on opposite sides -> no self-overlap),
  yet both are flagged because **0.32 m² sliver triangles from the build's cut/piece stage**
  (pieces cut out of a ~52 m² road triangle) lie inside the road quad and genuinely cross
  its edges (`sides_cross`, away from the ends).
- **Winding is uniform, so its sign is a convention.** All 43276 output triangles have
  negative normal-y; an initial "these face down" reading was simply the wrong sign
  convention. 0 positive / 0 flat.

Negative results worth keeping: HAT heights were already verified correct by `hatdump`
(grid y matches the built ground), and the "no triangle covers it" spots at the cars'
airborne positions are sky. The ground is not what throws the cars — see
`gtr2-grid-placement.md` for what does.

## `hatdump.bin` layout (for `tools/hatcheck.py` and ad-hoc parsing)

Produced by the `hatdump` autotest word -> `track_test_hat_dump()` -> `hat_dump()`
(`game/track.c:2760`), written to `plat_port_dir()/hatdump.bin` = **`dist/rfpc/run/hatdump.bin`**.
Little-endian throughout; sizes come from `game/hat.h`.

| Offset | Type | Field |
|---|---|---|
| 0 | `int32` | magic `0x31544148` = `"HAT1"` |
| 4 | `int32` | `n_in` — scene triangles fed to the build |
| 8 | `int32` | `n_ter` — terrain blocks |
| 12 | `int32` | `n` — ground triangles built |
| 16 | `HatIn[n_in]` | 40 B each: `float p[9]` (x y z of the three vertices), `u8 ter`, `u8 pit`, 2 pad |
| 16+40·`n_in` | `float[n_ter]` | `dry[]` |
| … | `float[n_ter]` | `sink[]` |
| 16+40·`n_in`+8·`n_ter` | `n` × 124 B | one record per built triangle |

Each 124-byte triangle record = `HatCheck` (72 B) + `HatTri.c` (48 B) + tag (4 B):

- `HatCheck`: `float x[3]`, `float z[3]` (corners), `double h[3]` (corner heights),
  `double m[3]` (heights of the **side middles**, order 0-1, 1-2, 2-0) — all **before Sink**.
- `HatTri.c`: `double c[6]` = the side coefficients `a b c d e f` (a side is inside when
  `A·x + B·z >= C` for each, per `tri_side` in `hat.c`).
- tag: `u8 ter`, **`u8 flag`**, `u8 pit`, `u8 0`.

`flag` per `HatTri` (`hat.h:33`): *"the game's: it lies over or under another triangle (the
AI's and the corners' probes then do not keep it as 'the triangle of last time')"* — see the
exoneration section above.

Python sketch (verified against Barcelona: `n_in=28844, n_ter=1, n=43276`):

```python
import struct
d = open('dist/rfpc/run/hatdump.bin','rb').read()
magic, n_in, n_ter, n = struct.unpack('<iiii', d[:16])
p = 16 + n_in*40 + 8*n_ter
for i in range(n):
    rec = d[p:p+124]; p += 124
    x   = struct.unpack('<3f', rec[0:12])
    z   = struct.unpack('<3f', rec[12:24])
    h   = struct.unpack('<3d', rec[24:48])
    m   = struct.unpack('<3d', rec[48:72])
    ter, flag, pit = rec[120], rec[121], rec[122]
```

## Mechanism 2 — the surface holes (2026-12-10, K11)

**Method (learned the hard way):** locating a hole needs a *point-in-triangle* test, not bbox
containment. A bbox test reported `INPUT=1, OUTPUT=0` at Donington (721.4, 83.4) — "our build
dropped it" — but the point is not inside that triangle; the same test on the control grid point
(190.1, -180.3) does return `inside=1`, which validates the predicate. Rounded cluster centroids
also shift the tested point by up to ~0.5 m.

Results (Barcelona `hatdump`, `evidence/k11_barcelona_hole_inherit.bin`):

| relocation hot spot | relocs | scene input covering the point | verdict |
|---|---|---|---|
| Barcelona (-474, -195) | 53 | **none — no input triangle even in the bbox** | scene gap |
| Barcelona (-567, -29) | 118 (one car) | none (ground exists ~1 m away, y 0.84–1.88) | scene gap at the exact spot |
| Barcelona (-492, -117) | 11 | none (two sliver triangles nearby) | scene gap at the exact spot |
| Donington (721.4, 83.4) | 23 (one car, a loop) | none (neighbouring triangle's bbox only) | scene gap |
| control: Barcelona grid (190.1, -180.3) | — | 1 triangle, y 5.87/5.94 | covered |

All input triangles are `ter=0` and both tracks report `tdf: no TerrainDataFile` (default-terrain
path), so nothing is being dropped on terrain grounds — the geometry simply is not there. That is
a **scene HATTarget gap the build faithfully reproduces**, i.e. documented-as-inherited rather
than a port bug. The remaining way to prove it outright is to parse the install's prebuilt
`GameData/Locations/HAT_Dedicated/*.hat` and compare coverage — that format **has since been mapped** (`:347` below: format mapped, coverage verdict delivered)
(see the K11 note above).

**Not a hole — now explained (see `gtr2-safety-car-and-traffic.md`):** the field jam was at
**(675, z≈3) on Donington, not Barcelona** (an earlier note mislabelled it — the log in question
is `686/686 meshes`, Donington). Ground there is present and sane (heights −1.03…−0.60), and the
cause turned out to be a **stationary safety car (`PhysRival.id == -2`) parked on the racing line**
at (676.4, 3.7), solid because `Safety Car Collidable` defaults to 1 and no GTR2 AIW defines
`[AUX]`. Fixed in `90b5511`. Do not re-open this as a ground question.

Barcelona's own crashes remain mechanism 2: 19 relocations with the player looping at a **new
scene gap (−390, −196)** — `hatdump` gives 0 input and 0 output triangles there.

## Spa and Zhuhai: our ground has holes the game's HAT does not (2026-12-11, K11)

Both tracks were run with the new autotest (AI-driven player) and both fail on **AI** relocations
(`player-crash=0` throughout):

| track | mode | result | relocations |
|---|---|---|---|
| `3Monza` | `--tracks` serial, 300 s | **PASS** | 12 (all `crash-flip`, normal) |
| `3Spa` | serial 300 s | FAIL | **117 `crash-track` + 71 `crash-flip`**, concentrated at 2 spots: (−174.27, 399.16) ×23, (−212.19, 480.52) ×9 |
| `4Zhuhai` | serial 300 s | FAIL | **2022 `crash-track`**, at 8 spots forming the AI grid (x 6..34, z −34..−1), each hit exactly 243× |

**Monza first failed with `green=0` in a 3-way parallel run** — that was starvation, not a bug:
5.7/5.2 fps under `--jobs 8` vs 13 fps alone, and the green needs ~10.8 s of *frame* time
(`green: Race at 10.77 s`), so the big tracks never got there inside `--timeout 150`. Serial with
`--timeout 300` they do (`perf=57`, `ai_path=14195`). **Rule: run big tracks with `--jobs 1` and a
longer timeout.**

### The comparison (our `hatdump` vs the game's `HAT_Dedicated`)

```
3Spa    (-174.27, 399.16)  ours=0  game=1     4Zhuhai ( 24.78, -18.03)  ours=0  game=1
        (-212.19, 480.52)  ours=0  game=1             (  6.57,  -2.97)  ours=0  game=1
        (-214.59, 480.74)  ours=0  game=1             ( 15.62, -18.25)  ours=0  game=1
```

**Every relocation spot: our built ground has 0 triangles, the game's shipped HAT has 1.** So these
are **port differences, not inherited gaps** (unlike 4 of the 5 Barcelona/Donington holes).

### What it looks like in the run

- **Zhuhai — the AI grid has no floor.** Cars start *on* the grid (`carlog: t 0.48 car 0 at 24.8
  **0.83** -18.0`) and immediately fall: `t 5.33 → y −69.25`, `t 22.05 → y −382.57`, i.e. ~9 s of
  free fall, which is why the first relocations all land at t=10.98 at y≈−391 and each "moves
  9.29 m" back up. The player's own slot (`gridstage: d=0 after_plant pos=(−72.798 0.400 18.245)`)
  *does* have ground — hence `player-crash=0` while every AI car loops.
- **Spa — no falling**, y stays in range (`car 0` y −14.7 → 5.0 → −12.7): the cars lose ground at
  two spots at speed (`up −0.35`, `v 34.6`) and flip — the "air ejection" pattern.

### Why our build has no triangle there

~~At each Zhuhai point our **input** has 47–48 triangles, but **all of them are perfectly vertical**
(`|n_y| = 0.00000`), which `hat_build` rejects as steep (the game's own rule), so none survives; the
only horizontal input covering two of the points is at **y = 0** while the cars are at y ≈ 0.4–0.8,
i.e. unrelated geometry. The scene loads completely (`784/784 meshes`, `files not found 0`,
`collision check: complete`, `111024 triangles kept`), so nothing failed to load — **the floor
triangles for those areas are simply not in the ground set our `ground_mesh()` gathers** (nearest
built triangle centroid 3.6–6.75 m away, so the hole is ~8–12 m across, matching the game's single
covering triangle, whose sides are ~10 m).~~
**CORRECTED 2026-12-11 — both halves wrong.** The "47–48 perfectly vertical" count was an artifact
of a degenerate-triangle bug in the point-in-triangle probe: of `n_in`'s 61,715 triangles, **3,669
have zero XZ area**, and a zero-area triangle makes the test return *inside* for **every** point
while `|n_y|/len` with `len == 0` was recorded as `0.00000` and so counted as "perfectly vertical".
Re-measured with degenerate triangles excluded: **5 of the 8 points have no covering input triangle
at all**, and the other **3 are covered by a single floor triangle at y = 0.00** (`ny = 1.000`).
The floor *is* in the HATTarget set — the box contains **45 floor-like centroids (`ny > 0.7`) and
41 vertical ones** — so "not in the set `ground_mesh()` gathers" does not hold either. The hole is a
gap at specific points, not an absent floor.

~~The game's record table carries no height (`<fIff>` = x, unassigned, unassigned, z; word2 spans only
−2.51..2.75 while our scene spans −8.47..22.07), so the comparison above is in **x/z only** — the
follow-up is to locate which mesh should provide those floors and why `ground_mesh()` leaves it out
(or to read `HAT_Dedicated/<scene>.hat` directly, which the port never does: the only `.hat` it
reads is its own cache, `ground_cache_read()` at `track.c:3687`).~~
**CORRECTED 2026-12-11:** the table *does* carry a height — an `f64` at byte 4 — so the comparison
can be done in full. (The port never used to read `HAT_Dedicated` at all; `ship_hat_load()` now does,
but reads the wrong field — see below.)

## The game reads `HAT_Dedicated`; the port builds (2026-12-11) — and the fix

**What GTR2 itself does** — from `GTR2.exe`'s own strings (read-only, `strings -a`):

```
.hat
HAT\
Always Rebuild HAT
Build HAT database everytime tracks are loaded (for development purposes)
0 = normal, 1 = extra HAT samples (...)
HATTARGET
Gaussian elimination for HAT poly failed twice
```

So by default the game **reads** `GameData/Locations/HAT_Dedicated/<scene>.hat` and only rebuilds it
when the PLR option `Always Rebuild HAT` is set (that option's help text says rebuilding "for
development purposes"). `game/track.c`'s own comment on `ground_load` already recorded the same
thing: *"Always Rebuild HAT (PLR, sub_5572A0): the game builds its ground again at every load of a
track without reading its file"* — the port chose to build from the scene and keep its own cache,
which is why the two disagree at the holes.

~~**Record layout, settled:** `<fIff>` = **(x, polygon_field, height, z)** — word2 is the *height*
(the converter's generator writes `pack("<fIff", x, polygon_field, height, z)`). That is why
Zhuhai's heights span only −2.51…2.75: they are in the scene's frame (our scene spans
−8.47…22.07), and the AI-grid triangle sits at **0.752** where the cars start (0.83).~~
**CORRECTED 2026-12-11 — wrong on every point.** The layout is `f32 x` @0, **`f64 y` @4**, `f32 z` @12;
byte 8 is the *high half of that `f64`*, which is why it spanned only −2.51…2.75 (an artifact of the
bit pattern, not a frame). The shipped heights in fact span **−8.47…15.95** — the same lower bound as
our scene — and the AI-grid triangle sits at **0.001**, not 0.752. See "The record's height is an
`f64` at byte 4" below; `ship_leaf()` still reads byte 8, so the bug is live in the code.
**[Superseded 2026-12-16: `ship_leaf()` now reads `memcpy(&y, r + 4, 8)` — the f64 at byte 4 —
see "Remaining"; this sentence recorded the state mid-investigation on 2026-12-11.]**

**Node stream** (recovered from GTL.exe's loader, `parse_hat_node_stream`'s docstring): each group is
`[u32, u32, i8 control]`; control `-1`/`-2` = one/two 34-byte leaves, `0`/`1`/`2` = one extra byte
then two recursive child groups. A leaf's three record indices live in its u32s at 24/28:
`a = u24 & 0x1FFFFF`, `b = ((u24 >> 21) & 0x7FF) | ((u28 & 0x3FF) << 11)`, `c = u28 >> 10`.
**One leaf = one triangle.**

**The fix (port code, `ground_load` in `game/track.c`):** load the shipped file as a **second**
ground (`ship_hat_load`) and consult it **only where the port's own ground has none at a point**
(`hat_surface`/`ground_probe` fall back to `g_hat_ship`). The port's ground stays primary everywhere
it answers, a track without the file (RF1) is untouched, and `Always Rebuild HAT` turns the fallback
off exactly as it turns the game's read off.

**Two bugs the first version had, both found by running it** (`902c685`):

1. **`scn` is the scene's whole `.trk` path, not its stem.** The cache names its files the same way
   and `ground_cache_path()` already works the stem out (last component, up to the first dot); my
   path came out as `.../HAT_Dedicated/Z:/…/4Zhuhai.trk.hat`, so `read_file` failed and the loader
   returned silently — the fallback never ran at all.
2. **`*tri = 0` broke the AI's wheels.** The first version zeroed the hint so the shipped hat's
   triangle numbers could never index `g_hat.tri` — but `phys_wheel_surface()` reads
   `w->ground_tri != 0` as *has ground*, so CrashRecovery relocated the car for ever (Zhuhai ran a
   **34 relocations/second** loop with the cars stationary at the grid). Nothing indexes
   `g_hat.tri` with that id (`physics.c` uses it as a boolean and for `rp_i` restore; the one flag
   reader bounds-checks it), so the answer now comes back **offset by `g_hat.count`**: our own query
   ignores a hint above its count, `g_hat.tri` can never be indexed with it, and the AI sees a
   non-zero id. A hint above our count is decoded back for the shipped hat's own query.

**Measured on Zhuhai, the worst track of the K10 sweep (300 s):**

| | baseline | with the fallback |
|---|---|---|
| `crash-track` | **2029** | **139** |
| `ai_path` | 590 | **3208** |
| `player_path` | 309 | **5482** |
| the cars | stuck at the grid, `v=0.0`, falling | driving (7.3 m/s mid-lap) |

The remaining 139 are **81× at (205.46, −123.79)**, where the game's own HAT has **0** triangles
too (and so do we) — an inherited hole, not a port gap. Both gates still pass afterwards:
RF1 quick `crash-track=0`, GTR2 normal `pass=3 fail=0` (`evidence/gates_after_shiphat.txt`).

**Why `ground_mesh()` gathers no floor (the whole chain, each step measured):**

1. `ground_mesh(q)` = `(q->flags & MESH_HAT) && !q->moveable` — the scene has **789 instances:
   79 `HATTarget=True`, 199 collision-only, 511 decoration** (`4Zhuhai.trk`).
2. `ground_gather()` adds **every triangle of those meshes** to `n_in` — the only per-triangle
   decision is the material→terrain map (`TER_NONE` = 255 is *added too* and rejected inside
   `hat_build`), so **nothing is filtered out before `n_in`**.
~~3. At each AI-grid point `n_in` holds **47–48 triangles and all of them are perfectly vertical**
   (`|n_y| = 0.00000`), which `hat_build` rejects as steep — the game's own rule. The only
   horizontal input covering two of the points sits at y = 0/0.2, i.e. ~0.8 m below the grid, not
   the surface.
4. So the **scene's HATTarget data itself has a hole** roughly 8–12 m across there (our nearest
   built triangle centroid is 3.6–6.75 m away; the shipped file bridges it with one ~10 m triangle).
   The scene loads completely (`784/784 meshes`, `files not found 0`, `collision check: complete`),
   so nothing failed to load — the floor simply is not in the HATTarget set.~~
   **CORRECTED 2026-12-11** (degenerate-triangle artifact in the probe; see the correction under
   "Why our build has no triangle there"): **5 of the 8 points have no covering input triangle**, 3
   have one floor triangle at y = 0.00, and the box holds **45 floor-like + 41 vertical** input
   centroids — so the floor *is* in the HATTarget set, and the gap is point-specific.

~~**Why the shipped height is the right one for the grid:** the AI cars are *planted* at y = 0.83
(`carlog: t 0.48 car 0 at 24.8 0.83 -18.0`), which comes from the AIW, and the shipped HAT's triangle
there is at **0.752** — the two agree to **8 cm**. The port's own scene has no floor at those points
at all (its only horizontal input nearby sits at y = 0/0.2, ~0.8 m below). So the fallback's height
is the one the AIW and the game's own ground both expect.~~
**CORRECTED 2026-12-11 — the 0.752 was the misread high half of an `f64`.** The shipped HAT's
triangle there is at **0.001**, which is what *our* ground says too (they agree to ≤3 mm across the
box), so the fallback's height is not "the one the AIW expects" — the AIW plants at 0.83 while **both**
grounds say 0.001, a 0.83 m gap that is a separate open question. The buggy byte-8 read happened to
answer ≈0.752, within 8 cm of the planting height, which is why this looked like agreement.

**Validated before building** (the C walk replayed line-for-line in Python against
`media_tool.py`'s parser, `4Zhuhai.hat`): the walk consumes the body **exactly** to EOF, `bad=0`,
**59100 triangles — identical, in order and values, to the reference parser**, and every AI-grid
point comes back with 1 triangle at height **0.750–0.752**. *(Framing and counts re-validated
2026-12-11; the height figure used byte 8 and is superseded — the correct value is 0.000–0.001.)*

## `HAT_Dedicated/*.hat` — format mapped, and the coverage verdict (2026-12-10)

The install ships 34 prebuilt ground files at `GameData/Locations/HAT_Dedicated/*.hat`
(gzip + `//[[gMb1.000f ...]]` prefix + `Ver 0.08 This file is automatically generated\0`),
which `tools/hatcheck.py`'s `load_game()` cannot read — that reader is for the *port's own*
`UserData/LOG/HAT` cache. The layout is documented in
`/home/agentshare/gtr2-agent-conv/knowledge/topics/hat.md` and its parser lives in
`media_tool.py` (**read it, do not copy it** — clean-room):

- `hat_decompress(path)` → payload; `hat_declared_counts(payload)` → the three u32 counts at
  `body+36/40/44` = (input polygons, bisection nodes, **16-byte records**), body starting after
  `generated\0`.
- record table at `body + 48`, `records × 16 bytes`, format **`f32 x` @0, `f64 y` @4, `f32 z` @12**
  (`<fIff>` only *looks* like four 4-byte fields: bytes 4–12 are one little-endian `f64`).
  ~~word0 = x, word3 = z, words 1/2 are unassigned~~ — word3 = z is right, but the middle is not
  unassigned; it is the height (99.4 % match against our built ground, 2026-12-11).
- `parse_hat_node_stream(payload)` walks the `[u32,u32,i8 control]` node grammar
  (`-1`/`-2` = one/two 34-byte leaves, `0/1/2` = extra byte + two children) and
  `hat_leaf_record_indices()` yields each leaf's three record indices — the triangles.

Measured: Barcelona **30385 polygons / 21645 records / 30385 leaves**, word0 `-736.5..685.7`,
word3 `-228.9..327.7`; Donington **39645 / 28985 / 39645**. Leaf count equals polygon count,
as documented.

### Coverage comparison: game's HAT vs our `hatdump`

| point | game | port | verdict |
|---|---|---|---|
| Barcelona (−390, −196) — the player's loop | 0 | 0 | **inherited gap** |
| Barcelona (−474, −195) — 53 AI relocations | 0 | 0 | **inherited gap** |
| Barcelona (−567, −29) — 118 relocations | 0 | 0 | **inherited gap** |
| Barcelona **(−492, −117)** — 11 relocations | **1** | **0** | **port difference** |
| Donington (721.4, 83.4) — ai6 loop ×23 | 0 | 0 | **inherited gap** |
| NTHockenheim (−76.6, −169.5) — 74 of the sweep's 91 relocations | 0 | 0 | **inherited gap** (V4) |
| NTHockenheim (−164, −318), (−319, −466), (−21, −166) — the re-run's other clusters | 0 | 0 | **inherited gaps** (V4) |
| 4Imol (−258.5, −29.0) — ai2's 3.1 s relocation loop, 57 of 84 | 0 | 0 | **inherited gap** (V4) |
| 4Imol (203, 79.5) — the re-run's cluster | 0 | 0 | **inherited gap** (V4) |
| controls: Barcelona grid (190.1,−180.3), Donington grid (386.6,110.7) | 1 | 1 | both cover |
| controls (V4): NTHockenheim (−611.9,−2.04) −2.531/−2.573; 4Imol (−258.4,−27.2) −4.613/−4.613 | 1 | 1 | both cover, heights agree |

Four of five are **inherited**: the game's own prebuilt ground has no triangle there either, so
the shipped content has the same hole and the build is not at fault for them.

**The one port difference — Barcelona (−492, −117):** our *input* has 42 triangles whose
footprint contains the point, but **all 42 are near-vertical** (`|n_y|/len < 0.001`) and are
dropped by the game's own rule (`hat.c` `hat_build`: keep only normals with `n_y >= 0.001`).
No flat input triangle covers it, our output has **0** triangles there (not even a bbox
candidate), yet the game emits a flat one with vertices `(-487.66,-108.36) (-494.29,-111.7)
(-491.61,-118.2)` — and `(-487.66,-108.36)` is the **midpoint of two of our own input
vertices**, while it appears in **none** of our 43276 output triangles. Our declared input is
**28844 polygons vs the game's 30385**, so the two builds start from different polygon sets and
subdivide differently (ours cuts into 4/2/1 pieces, the game bisects). This one needs a build
comparison, not a scene fix.

### V4's two PASS→FAIL flips (2026-12-13): both inherited, and the f64 read is confirmed

The 34-track sweep at this HEAD went **20/34 (K10) → 30/34**: 11 of K10's failures now pass, and
two tracks flipped the other way — `NTHockenheim` (K10: 8 relocations → 91 in the sweep, 172 in the
triage re-run) and `4Imol` (S5's f64 run: 19 → 84 → 50). Both were triaged with the method above
(`evidence/s6_sweep/v4_hole_analysis.txt`, tool `v4_hole_check.py`, self-tested against the
recorded Barcelona verdicts):

- **Every cluster point is `port=0 / game=0` — an inherited gap.** The shipped
  `HAT_Dedicated/NTHockenheim.hat` and `4Imol.hat` have no triangle there either, so the game's
  own ground drops cars the same way; the build is not at fault and there is nothing to fix in
  the engine. `4Imol (−258.5, −29.0)` shows the mechanism cleanly: one car falls **26 m below the
  ~21 m surface**, is lifted to `y=20.96`, and falls again every **3.1 s for 175 s**
  (`t=113..288`) — a loop at a single hole, exactly K11 mechanism 2.
- **The controls prove the heights are right:** at both control points the port and the shipped
  file agree (exactly `-4.613/-4.613` at 4Imol; `-2.531/-2.573` at NTHockenheim) — independent
  confirmation that the `ship_leaf()` f64 read matches the shipped data on these two tracks as
  well (Zhuhai was the first such check).
- **Why the verdict moved:** the *old* byte-8 ground was the wrong surface (0.6 % agreement), on
  which these particular holes did not exist — K10's 8 and S5's 19 were measured on it. Reading
  the file correctly exposes the shipped content's own holes, so the port got *closer to the game*
  while two sweep verdicts flipped. Which cars hit the holes depends on the racing line
  (run-to-run: 91 vs 172, 84 vs 50), which is why `NBarcelona`/`SHHockenheim` wobble too.

### The player's loop point is *off the road*, not in a mid-road hole

(−390, −196) has **0 input triangles whose bbox contains it — the nearest is 2.0 m away**, and
the game's nearest triangle centroid is **5.6 m** away at (−382.3, −188.9). So the player is
leaving the road surface by ~2 m, where *neither* build has ground, rather than falling through
a hole in the middle of the track. Whether that is a missing barrier, a runoff the scene does
not model, or the `fxdrive` line wandering off is **not yet determined** — that is the remaining
open part of mechanism 2.

## The record's height is an `f64` at byte 4 — the fallback read the wrong half (2026-12-11, session handoff)

**Root cause of the fallback's wrong heights, found while re-checking the Zhuhai grid.** A
`HAT_Dedicated` record is 16 bytes = **`f32 x` @0, `f64 y` @4, `f32 z` @12** — *not* `<fIff>` =
x, u32, height, z. `ship_leaf()` (`game/track.c`, the `memcpy(…, r + 8, 4) /* height */` line)
copies bytes 8–12, which are the **high half of that little-endian `f64`**, and stores it as the
triangle's height. The comment above the function cites `media_tool.py`'s *generator* layout
(`pack("<fIff", x, f, h, z)`) as if it were ISI's shipped layout; the two differ.

Measured against the port's own built ground at Zhuhai (49,282 footprint-matched triangles,
147,846 corners, tolerance 1 cm):

| height source | corners matching ours |
|---|---|
| **`f64` @ byte 4** | **146,967 / 147,846 = 99.4 %** |
| `f32` @ byte 8 — what the code reads | 851 / 147,846 = **0.6 %** |
| leaf `h0,h1,h2` | 73,319 / 147,846 = 49.6 % |

`x` is at byte 0 and `z` at byte 12 (using byte 8 as `z` matches **0** triangles). The leaf triples
are the **side-middle heights**: on a file the game itself wrote
(`RF1Vanilla/UserData/LOG/HAT/TOBAN_LONG.hat`, 63,456 triangles) the leaf equals the side-midpoints
of the record heights to **99.7 % within 1 cm, 100 % within 5 cm** — which also settles what
`tools/hatcheck.py`'s `load_game()` is comparing. (Both record layouts are 16 bytes but differ:
the runtime file is `f64 x, f32 y, f32 z`; `HAT_Dedicated` is `f32 x, f64 y, f32 z`.)

**Re-query with the correct field — the two grounds are the same surface:**

| | our built ground | shipped `4Zhuhai.hat` |
|---|---|---|
| y range | −8.469 … 22.068 | **−8.469 … 15.950** |
| the 8 AI-relocation points | **none** at all 8 | **0.000–0.001** at all 8 |
| lattice over the grid box (0.5 m) | covers 1163 | covers 3679 |
| both cover | 1142 cells | **1142 agree within 1 cm, median 0.0000 m, max 0.003 m** |

So the fallback differs from our ground in **coverage only**, not in shape — and every height
quoted from byte 8 in this document before today is wrong.

**What that explains:**

- **"0.752 m at Zhuhai's AI grid"** is the misread half-double; the true shipped height is
  **≈0.001 m**. The earlier *"the two agree to 8 cm"* reasoning compared the misread value against
  the AIW's planting height (0.83) — the shipped file actually agrees with **our** ground (y ≈ 0).
- **K10's seam step** (median −0.1…−0.3 m, tails −5.9/+12.8 m between our ground and the
  fallback's) is this bug, not a content difference.
- The **three tracks that regressed when the fallback was enabled** — `NBarcelona 78→252`,
  `3Enna 87→163`, `3Estoril 25→53` — are the prime suspects for the same cause.
  **Re-run at `0e22737` (2026-12-12, `--timeout 150 --jobs 1`): `NBarcelona 15`, `3Enna 2`,
  `3Estoril 17` — all three PASS** (`green=1 player-crash=0 nan-pose=0`, `ai_path=4854–6039`), far below
  the recorded peaks, so the regression no longer reproduces at this HEAD (`evidence/s5_three_tracks.txt`).
  The seam step above is the part that is still open.

**APPLIED 2026-12-12, and it stayed** — in `ship_leaf()`:

```c
double y;
memcpy(&y, r + 4, 8);                    /* HAT_Dedicated: f32 x, f64 y, f32 z */
w->in[w->in_n].p[3 * k + 1] = (float)y;
```

The experiment the section below said had never been made — the true field **with the re-homed safety-car
fix, at the gate protocol `--timeout 150`** — was made, and it is what settled the question:

| run | byte 8 | **f64** |
|---|---|---|
| gate 2 (`--mode normal --timeout 150 --jobs 1`) | Donington 0 / Barcelona 10 / Dubai 0 | **1 / 7 / 0 — 3/3 PASS** |
| the three tracks above (same protocol) | 15 / 2 / 17 | **16 / 2 / 8 — 3/3 PASS** |
| K10's fourteen (`--timeout 300`, K10's own protocol) | 0 PASS / 14 FAIL (K10, older build) | **12 PASS / 2 FAIL** |

The isolated control (byte 8 rebuilt at the **same** HEAD, `exe 07043d58…`, the three tracks that matter):

| track | byte 8 | f64 |
|---|---|---|
| `4Zhuhai` | **160 FAIL** (46.53/km, `ai_path` 3439) | **0 PASS** (`ai_path` 12289) |
| `NBarcelona` | 80 FAIL | 89 FAIL |
| `SHHockenheim` | 145 FAIL | 143 FAIL |

So **Zhuhai is a genuine fix the patch alone accounts for (160 → 0)**, and the two tracks that looked worse
against K10's numbers fail **either way** at this HEAD (80 → 89 and 145 → 143 are run-to-run noise, not a
regression). The big K10 reversals — `3Magny 798→5`, `4Magny 782→4`, `NTMagny 842→3`, `3Spa 117→3`,
`3Barcelona 160→6`, `CDubai 35→0` — are a mix of this patch and the week's other fixes; only the control row
above is attributable to the patch alone.

**Still open after this:** the *seam step* itself (median −0.1…−0.3 m, tails −5.9/+12.8 m between our ground
and `HAT_Dedicated`) is a different question from the record's height field, and the coverage difference
(our scene ground has no stands/roofs) is now the only thing standing between this and a straight
accept-the-ship-answer rule — the AIW-corridor candidate was not needed for gate 2.

**Caveat the fix does not answer:** at Zhuhai's grid the AIW plants cars at **y = 0.83** while both
grounds say **0.001**. With the buggy field the fallback happened to answer ≈0.752, i.e. within
8 cm of the planting height, so cars barely dropped; with the correct field they will drop 0.83 m —
which is what the *game* does (it reads the same file correctly), but it must be measured, not
assumed, because a drop can itself trip crash recovery. Whether a raised grid floor is missing from
the scene is an **open question**, separate from this bug.

Evidence: `evidence/handoff_shiphat_record_layout.txt`, `evidence/handoff_ground_query_corrected.txt`,
`evidence/handoff_runtime_hat_semantics.txt`, `evidence/k11_zhuhai_leaf_ordering.txt`,
`evidence/k11_zhuhai_corner_match.txt`, `evidence/k11_zhuhai_record_fields.txt`,
`evidence/k11_zhuhai_ground_query.txt`. Scripts (machine-local):
`${TMPDIR:-/tmp}/open-gtr2/zhuhai_ground_query.py`, `zhuhai_grid_probe.py`.

## The f64 field was applied and regressed gate 2 — byte 8 stayed (2026-12-11, second session; **superseded 2026-12-12 — the f64 field is back and the regression does not reproduce**, see below)

**RESOLVED 2026-12-12: the f64 field is back and the regression does not reproduce.** The regression measured
here was taken *without* the re-homed safety-car fix and at a different protocol; with both the SC fix and
`--timeout 150 --jobs 1`, gate 2 is 3/3 and the three tracks are 3/3 (table above), while Zhuhai goes
160 → 0 against a byte-8 control built at the same HEAD. The section below is kept as the record of why it
was reverted the first time.

Applied the handoff patch in `ship_leaf()` (`memcpy(&y, r + 4, 8)`) during the 0.8.1 re-homing and measured
it against the gates. **The run with true heights showed relocations from y = 44–79 on Barcelona's z = −195
straight** (`reloc: ai8 from (-470.41 67.65 -13.07)`, repeated): with true heights the shipped file answers
its **stands and roofs**, which our scene ground does not build — byte 8's y ∈ [−2.51, 2.75] had masked the
coverage difference by answering near track level everywhere. A plausibility filter (reject a shipped answer
more than 3 m above any surface of ours at the same point) could not separate the two classes: it rejected
real holes too (Donington 15 → 68 in one A/B). **Reverted to byte 8** — the configuration of the
gate-validated final artifacts (4/15/0) — and `ship_leaf()` now carries a KNOWN ISSUE comment saying all
of this.

**Honest caveat (SUPERSEDED 2026-12-15 — the run was made; the table above records it):** the clean
A/B was incomplete at the time of writing: the f64 run also lacked the re-homed safety-car fix and
still beat byte 8 on Donington (15 vs 48 at 200 s); the **f64 + SC-fix run at the gate protocol
(`--timeout 150`)** — then called "a cheap experiment before this is settled" — was subsequently
made and settled it (`1/7/0 — 3/3 PASS` above). What the earlier runs did prove: the sky cars
(y 20–474) are **not** produced by byte-8 ship answers (they cannot exceed 2.75), so a second,
unidentified launch/placement source exists — the displaced `gridplace`/`gridstage` probes are the
forensics for it.

**Coverage-vs-hole discrimination (for any future re-run; the f64 field itself already returned):**
how to tell a *hole* (ship answer ≈ our surrounding ground — accept) from a *coverage difference*
(stand/roof, metres above anything of ours — reject). Candidate not yet tried: proximity to the AIW
corridor (holes are on the line, stands beside it).

Evidence: `evidence/p3_gtr2_normal{3,4,5,6,7}.txt`; session handoff in `docs/MISSION.md`.

## AC5: the 03099 crash cluster hole-checked (2026-12-15)

Z7's `03099 NGT_Porsche_GT3` FAIL on `4Zhuhai` (85 crash-track relocations, 81 of them at the single
point (-843.51, -410.05)) was re-checked with V4's method (`evidence/s6_sweep/v4_hole_check.py`) on a
purpose-made `hatdump` (`dist/rfpc/run/hatdump_4Zhuhai/hatdump.bin`, 9.88 MB, from a `hatdump`
autotest run) against the shipped `HAT_Dedicated/4Zhuhai.hat`:

- **Shipped file: `game=0` at 7 of the 8 crash points** (and at the (-844.94, -488.85) point) —
  the game's own ground has **no triangle** there at any height → **inherited content gap CONFIRMED**
  (V4's Zhuhai hole class); Z7's "not a port defect" classification now carries the hole-check
  evidence, `evidence/ac5_zhuhai/hole_check.log`.
- Where both sides have the road surface they agree exactly (port/game both `-6.415` at (-860,-410),
  both `-6.32` at (-843,-430)) — K11's ≤3 mm cross-check holds at this cluster too.
- **New observation (recorded, not a cause here):** the port's built ground carries an extra flat
  surface at **y = 22.068** that projects over the hole region and beyond (-830,-410), (-843,-390),
  (-844,-410) all read `port=1 [22.068] game=0`) — one large flat plane the shipped `HAT_Dedicated`
  never contains (it lists only the -6.4 road). 28 m above the road it cannot serve the falling car
  ("without ground" at y≈-6), but it is a real port-vs-shipped **coverage difference**: worth
  identifying what builds it (a deck/roof/bank the shipped ground excludes, or a build artifact)
  before any claim that the port's ground is a subset/superset of the game's.
- The relocation that started at y=255.43 ((-844.94, -488.85)) is `port=0 game=0` — a plain
  inherited hole (both lack ground), fling height included.

## AO1 — both-sides verification at the known sites (2026-12-16)

Method: fresh port `hatdump` runs on `3Donington` and `4Imol` (`dist/rfpc/run/hatdump_*`,
`hatdump` autotest word) point-queried with `evidence/s6_sweep/v4_hole_check.py` (V4's S6 method,
the same tool AC5 used) against **the original's own ground data** — `HAT_Dedicated/<scene>.hat`,
which the game reads by default (strings evidence above).

| site | port built | original's HAT | verdict |
|---|---|---|---|
| Donington **(721.4, 83.4)** — the ai6 loop ×23 | **0** | **0** | **inherited gap** |
| Imola **(−258.5, −29.0)** — ai2's loop, 57 of 84 | **0** | **0** | **inherited gap** |
| Imola **(203, 79.5)** — the re-run's cluster | **0** | **0** | **inherited gap** |
| controls: Donington grid (386.6, 110.7); Imola (−258.4, −27.2) | 1 / 1 | 1 / 1 | both cover, heights agree exactly (−1.756 / −4.613) |

**The original's runtime-written file adds nothing over the shipped one:** `UserData/Log/HAT/4Imol.hat`
(written by the original's own AL1 run, 2026-12-16 15:15) vs `HAT_Dedicated/4Imol.hat` — both
gzip streams decompress to the **same 1,769,805 bytes with identical structure**, differing in
13,863 scattered single bytes = float low-bit noise of a read→double→write round-trip (same
header, same counts, no added/removed triangles). Querying either gives identical verdicts
(verified above: runtime and shipped answers match point-for-point). So `HAT_Dedicated` is a
valid stand-in for the original's runtime ground, and no original-side run is needed for the
data comparison.

**AO1 verdict (data half):** at every known site the port's *built* ground and the original's
*own shipped database* both have **zero triangles** — the holes are **inherited content gaps**,
not the port's interpretation, and **the original has no different surface mechanism at these
sites** (its HAT query returns nothing exactly like ours; the scene collision input is the same
file on both sides, and K11 recorded the Donington point as a "scene gap" — no covering input
triangle). The port's shipped-HAT fallback (`ship_hat_load`) therefore cannot help here either
(both empty) — which is why the port's CrashRecovery still loops at these points.

**Open sub-question (behavior):** what the original's *recovery* does at a site where its own
HAT is empty — the port falls through and its CrashRecovery teleports in a loop (ai6 ×23). The
original has the same machinery family (`strings -a GTR2.exe`: `App_Checkbox_CrashRecovery`,
`Crash Recovery`, `Control - Reset Car`, `[TELEPORT]`, `Off Track`, `AllowSpinRecover` — vs the
port's `CrashRecovery` setting (`settings.c:360`, default 3) and `ai_reloc_note(..., "crash-track", ...)`)
but its runtime behavior at (721.4, 83.4) has not been observed: it needs one original-side
Donington session (nav to Donington is not yet parameterized in `am_diff.sh` — the nav inherits
GTR2's last-remembered track) with `-trace=100` + video, or a GTR2Dedicated run from
`UserData/DedicatedServer.ini` (`[TRACKS]` lists `3Donington`). Record-or-fix when run.

## Remaining
- ~~The `ship_leaf()` height-field fix~~ — **done 2026-12-12**: applied, gate 2 re-verified 3/3, the three
  tracks 3/3, K10's fourteen re-run (12 PASS / 2 FAIL) and a byte-8 control at the same HEAD isolating
  Zhuhai's 160 → 0. **Still open from that item:** whether Zhuhai's 0.83 m grid drop is correct-by-content
  or a missing raised floor (the AIW plants cars at y = 0.83 while both grounds say ≈ 0.001).
- K11: root-cause the 3-track ground holes above (Zhuhai/Monza/Spa) **answered: our ground has holes the game's HAT does not - `:172` + coverage tables; the f64-return gate-protocol run was made and settled too (table above, 3/3 PASS)** — separate from the
  green-launch cause, which is now identified in `gtr2-grid-placement.md`.
- Native Windows 10/11 GUI click-through (no Windows host here).

## Monza port-only coverage points (T11, 2026-12-17) — for the AO1 gap work to inherit

`v4_hole_check.py` on the T11 Monza hatdump (`dist/rfpc/run/hatdump_4Monza/hatdump.bin`,
11,316,092 B; method + tool as in the AC5 section above) classified nine crash-flip points from
the wet/dry attrition runs: **three inherited gaps** (port=0/game=0: (-95,-172), (-451,-449),
(-1026,-416)), four covered by both engines, and **two port-only coverage points** — the same
class as AC5's Zhuhai extra surface:

- **(-657, -303)** — port=1 [-21.385], game=0 — the 4-flip cluster of `t11_dry` (ai5's
  repeated-rollover walk).
- **(113, -386)** — port=1 [-25.682], game=0.

Both are ground-level heights (not the Zhuhai y=22.068 deck), so this is a second instance of
"the port's built ground carries triangles the shipped `HAT_Dedicated` never contains". Open for
AO1: identify what build path adds them (a mesh the shipped ground excludes, or a build
artifact) and whether the extra triangles' normals/steepness contribute to the rollovers at those
points (the point-test proves coverage only, not surface quality). Evidence:
`evidence/journey/t11_runs.md` (the hole-check table).

**Far-end extension (T11/T13, 2026-12-17 13:42, review #19.2):** six more Monza points from
the attrition runs' stuck/launch sites — **5 of 6 are port-only coverage** (port=1, game=0):
(-1006,880), (-1086,775), (-842,916), (-997,478), (-680,-284); only (-863,874) is covered by
both. Monza has no TDF (`no TerrainDataFile found`), so nothing in the shipped data compensates:
the port's build **strands cars on extra surface where the shipped ground would drop them**
(the port's removals vs the original's falls at these points — no parity claim, the original's
behavior here unmeasured). Together with the two earlier points this is 7 port-only Monza
instances of the AC5 class for AO1.

**Launch consequence (T13, 2026-12-17 14:02):** the coverage mosaic is not benign — cars
leaving the racing line **vault off the edges** of the port-only patches (a nose-dive pitch at
speed → the 100–500 m ballistic launches) or tumble along the boundary (the flip walks: ai0's
seven flips trace port-only → hole → port-only exactly). Evidence and the full check order:
`evidence/journey/t13_runs.md`; 23 unique hole-checked points (13 port-only / 4 inherited
gaps / 6 solid). The before-baseline for any ground-build fix: `t11_dry` 64 relocs / 51 flips
/ player max_y 327; `m5_wet10` 42/19/424. This elevates AC5's "extra surface" open item from
a coverage note to a **launch defect** — AO1's shipped-HAT alignment is the fix direction.

## T16 — the port-only coverage root cause + the parity proof (2026-12-18)

**Root cause of the 13 Monza port-only points (T13's mosaic): `TERRAIN01/03/04.GMT`, material
`TERRAIN01NEW`.** The shipped `4Monza.hat` predates those meshes (the material's `NEW` name;
they are the scene's last HATTarget instances, `4Monza.trk` L3001–3013; sampled-centroid
coverage vs the shipped: TERRAIN01–04 = **0–1/12**, every other HATTarget mesh = 6–12/12).
Monza has no TDF anywhere in the install (nor in the local ISI-motor/agentshare trees), so the
port's no-TDF `terrain_for()` default (ter=0 for *every* material) keeps all 62 meshes while
the shipped file — the original's actual ground — never got the new meshes. Method (reusable):
map hatdump inputs to meshes by cumulative per-mesh triangle counts (validated: the counts
sum to `n_in` exactly), then point-test each mesh's sampled centroids against the shipped file
(`v4_hole_check.py`'s readers). The centroid test also *chose the cull rule*: centroid-uncov
ered culls all 13 points' covering inputs, any-vertex-covered only 7.

**Parity proof (original-side artifact):** the original's runtime `UserData/Log/HAT/4MONZA.hat`
(2026-12-17 07:24) is a read-round-trip of the shipped file (same payload size + declared
counts, sha1 differs only by float low-bit noise — AO1's Imola pattern) and returns **0 ground
at TERRAIN points** with identical heights at the controls. The original's real Monza ground
has no TERRAIN surface: the port's pre-cull build carried surface the original does not have.

**Outcome: the alignment change (the centroid cull in `ground_gather`, `HAT_VERSION` 3) passed
the three coverage checks and was REVERTED (`8eb3540`+`4ae75d3`) because the row's behavioral
gate failed — the >50 m launches persist at sites covered by BOTH engines in BOTH builds (nine
origins tabled in `evidence/journey/t16_runs.md`), so the launches are not coverage-caused;
the cull did halve the mosaic flip-walks (crash-flip 51→24) but grew the fall class (crash-track
5→102) at the removed surface. Open: the launch mechanism at both-covered sites (leads: the
port↔shipped fallback boundary of `902c685`'s id-offset hint path; the nose-dive at *any*
coverage edge; CrashRecovery interaction) and AC5's Zhuhai deck (the same class — the method
identifies its source mesh directly). Full record: `evidence/journey/t16_runs.md`.

### Correction to T13's verdict (planner guidance #23.1, 2026-12-18)

T13 named "cars vault off this mosaic's edges" as the launch cause. **T16's evidence narrows
it: the coverage mosaic contributes to the flip walks (the cull halved crash-flip 51→24) but
does NOT explain the >50 m ballistic launches** — all nine sampled launch origins (both runs)
sit where old port=1, new port=1, shipped=1, i.e. **both engines cover the ground** and the
sites launched in the pre-cull baseline too. The >50 m launch mechanism at both-covered sites
is OPEN (planner guidance #23.2: a bounded unit with pre-registered discriminators — surface
material at the origins, wall normals, suspension, placement yaw, AI inputs — measuring one
launch origin's initial conditions: speed, yaw, vertical velocity, contact normal, one cause
at a time). Do not read T13's mosaic verdict as the settled root cause of the launches.
