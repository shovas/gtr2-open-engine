# AO5 grey-AI paint fix (2026-12-23) — frame-0 gate + veh-archive fallback

## Root cause (confirmed)
- GTR2 `.car` files have no `DefaultLivery`; opponent livery budget stayed `0 (0)` and
  AI cars used shared generic body textures (discriminator `ao5aicars1`, 2026-12-23).
- Per-car paint exists as `<veh-stem-prefix>_<texture>` members inside the car folder's
  team archives (e.g. `03064_PORSCHE_996GT3RS_BODY1.DDS` in `03064_tex.gtr`), not in the
  GEN window and not as loose livery DDS files.
- The first fix attempt added a prefixed-texture lookup but gated it on
  `(frame < 0 || frame >= 100)`. Actual still textures bind through `upload_named()`
  with `frame==0` (`g_pend.frame = m->frame`), so the prefixed block never ran.

## Fix
- `game/spin_textures.c`: `tex_prefix_set(name, dir)` now records the car's numeric
  paint prefix and vehicle folder; `pull_tex_car()` resolves a prefixed name from the
  window first, then from `.gtr/.mas` archives in the car folder. `upload_stage()` and
  `upload_named()` try the prefixed name before the generic (frame gate `frame <= 0` so
  frame 0 still textures are covered); falls back to generic when no prefixed member exists.
- `game/spin_load.c` / `game/spin_internal.h`: prefix set/cleared around player bind,
  carried through deferred opponent bind (`BodyDefer.dir`), and set in `bodies_finish()`.
- `game/apps_field.c`: when `DefaultLivery` is empty, fall back to the car stem so the
  field carries a paint identity (livery-file system remains separate).

## Validation (Wine + GTR2Steam, paused Imola, opponents=3, gmtsurvey, GTX 1060/580.196/Vulkan)
- `ao5aicars1` (before): `opponent liveries 0 (0)`, no `car paint:` lines, no `03064_` refs.
- `ao5aicars9` (after, clean link): prefixed binds logged for player+opponents, e.g.
  `PORSCHE_996GT3RS_BODY1.TGA binds 03064_PORSCHE_996GT3RS_BODY1.DDS (prefixed 03064)`,
  `... binds 03072_... (prefixed 03072)`, `CHRYSLER_VIPER_BODY1.DDS binds 03001_... (prefixed 03001)`;
  `opponent textures 957 -> 1406`.
- `opponent liveries` counter remains `0 (0)` (it counts loose livery DDS loads; GTR2
  paint is archive-member based, not loose-livery based) — not a regression signal.
- Visual confirmation of AI-car colour is indirect (log + texture-count evidence); screenshot
  pixel comparison not performed in this session.

## Notes
- The prefix lookup is only attempted when a numeric `<digits>_` prefix is present and the
  generic name is not already prefixed; animated frames (>0) are not rewritten.
- `./scripts/ci_preflight.sh --mode quick` (code_quality/doc_refs/compileall/check_docs/
  tracked_assets/shellcheck) passes except the known environment-independent checks run here;
  `code_quality` long_functions back to 0 after refactor.
