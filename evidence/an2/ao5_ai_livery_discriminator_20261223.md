# AO5 grey-AI-cars discriminator (2026-12-23)

Defect: opponent (AI) cars render flat grey/unpainted while the player's car and
track render normally (planner side-by-side, `planner_review_20261223b.md` §4;
port frame `hudmulticar6/frame.png`). No rendering change this unit — discriminator
only, before any fix.

## Evidence

1. **Log budget (current HEAD, fresh run `ao5aicars1`, opponents=3):**
   `planting the field (3 opponent models in use, 0 freed)` but
   `opponent liveries 0 (0)` in every memory/budget line. Same in the older
   `hudmulticar6` log (5 opponents, liveries 0). Textures overall: `not loaded 0`
   — opponent *livery* textures are never made at all.

2. **Code path that stays off:** opponent paint is applied at draw time only when
   a ghost livery set exists (`game/spin_car.c:978`: `cd->ghost && g_ghost_on &&
   g_ghost_set && part->generic >= 0 && ...` → `livery_tex`). The set is made by
   `spin_set_ghost_livery(dir, paint)` (`game/spin.c:688`), which clears itself
   when `dir` or `paint` is empty. `paint`/`dir` come from `ai_livery` ←
   `apps_ai_paint` (`game/apps_field.c:809`), which returns 0 (both cleared)
   when `content_field(car, "DefaultLivery")` is empty.

3. **GTR2 cars have no DefaultLivery:** the catalog parses that key from the
   vehicle file text (`game/content.c:27`). GTR2 installs contain no `.veh`
   files and the `.car` files carry no livery key at all (verified on
   `03064_NGT_PORSCHE_GT3.car`: no `livery` string; `grep DefaultLivery` over
   the install's plain files: none). So for every GTR2 opponent,
   `apps_ai_paint` returns 0, the ghost set never turns on, and opponents keep
   their materials' own (generic) textures.

4. **gmtsurvey census (`ao5aicars1/gmtsurvey.txt`, opponents=3 session):** all
   car body materials reference shared generic textures
   (`PORSCHE_996GT3RS_BODY1.TGA` ×129 refs, windows/interior likewise);
   **zero** references to per-car `03064_*` textures.

5. **Per-car paint exists in the archives under stem-prefixed names:**
   `03064_tex.gtr` contains member `03064_PORSCHE_996GT3RS_BODY1.DDS`
   (verified with `strings`). So the painted texture is
   `<car stem>_<generic texture name>` inside the team's own archive — the
   RF1-style `DefaultLivery` mechanism (`livery_files`, `game/spin_livery.c:251`)
   is never consulted for GTR2 opponents because step 3 turns it off upstream.

6. **Frame pixels (`ao5aicars1/shot_00.png`, paused Imola, opponents=3):**
   centre-far (opponents ahead) grey fraction 0.92 / saturation fraction 0.06,
   vs the same rect in the opponents=0 frame (trees/sky: grey 0.60 / sat 0.11);
   centre-mid grey 0.56 (opponents=3) vs 0.27 (opponents=0). Consistent with
   grey opponents ahead, though the cars are distant in this protocol.
   No original multicar PNG exists in scratch for a pixel-exact comparison
   (run245 is single-car); the original's painted opponents are planner-verified
   visually.

## Conclusion / fix direction (next unit, not done here)

Root cause: `apps_ai_paint` requires a `DefaultLivery` field that GTR2 `.car`
files do not have, so opponent paint is disabled wholesale for GTR2 content and
opponents render with the shared generic body texture. Fix direction: when
`DefaultLivery` is empty, fall back to the car's stem prefix (e.g. `03064`)
with its folder as `dir`, letting the existing `livery_files`/`livery_pull`
machinery resolve `<stem><suffix>` candidates in the team archives (the player
path already resolves archive members this way via its imposed/body name).
Validate by: log budget `opponent liveries` > 0, census showing `03064_*`
texture refs for opponent bodies, and opponent-car saturation in the recaptured
paused Imola frame vs the opponents=0 control. Uncertainty: whether the
original keys paint by stem prefix or by the VEH `Number` field — the archive
member names (`03064_PORSCHE_996GT3RS_BODY1.DDS`) support the stem prefix.

Frames/census/log: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/ao5aicars1/`
(scratch; this note is the durable record). Renderer: NVIDIA GTX 1060,
driver 580.196, Vulkan (from the run log).
