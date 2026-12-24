# AO5 GTR2 dynamic-sky DAY-dome binding (2026-12-24, plan 20261224a §2.2)

## Change
`game/track_sky.c`: when `SKYBOXI` has no RF1 `SKY` child (`g_sky_dome_rec < 0`) but
`sky_dome_on()` is true, bind `g_sky_dome_rec` to the `DAY` dome record so dynamic sky
can draw on a GTR2 hemisphere dome. When dynamic sky is active (`g_dyn_sky`), hide static
SKYE_DOME entries (dynamic shader owns the dome).

## Validation (same paused Imola protocol, GTX 1060/580.196/Vulkan, opponents=0)
Before = `ao5rreflect_sky1` (RREFLECT skip + dry *R-dome hide, no DAY binding).
After  = `ao5daydome1`.

- dome batches: 0 -> 1 (`dome 1500 m` -> `dome 819 m`)
- log: `dynamic sky off ... 0 dome batches of SKY` -> `dynamic sky on ... 1 dome batches of SKY`
- pure road rect (550,520)-(950,680): mean 0.265 dark 0.006 -> 0.198 dark 0.006
- sky rect (200,30)-(1000,180): mean 0.141 dark 0.0 rgb (0.123,0.143,0.176) -> 0.878 dark 0.0 rgb (0.871,0.879,0.897)
- exposure: remained 2.5 (plan predicted drop toward ~1.0; not observed)

## Confound / caveat
Sky seed/regime changed between captures (before seed 0x113493A4 broken stratocumulus,
sun seen 0.78, scene light 0.74; after seed 0xB5A086B6 altostratus veil, sun seen 0.12,
scene light 0.48). The sky blowout / road darkening may be confounded by this regime change,
not only by the dome binding. Result is mechanically correct (dome bound) but not a confirmed
visual improvement. Exposure hypothesis from plan §2.1 not confirmed.

## Checks
- `./scripts/ci_preflight.sh --mode quick` green
- `./scripts/smoke_rf1_wine.sh --mode quick --dist dist/rfpc --timeout 150` PASS (toban_form06)

## Controlled A/B (fixed seed 0x113493A4, same regime/sun/light) — 2026-12-24
To remove the seed/regime confound, both runs forced seed 0x113493A4 (broken stratocumulus,
sun seen 0.78, scene light 0.74, exposure 2.5). Temp seed patch + temp binding toggle were
reverted afterward; dist rebuilt clean.

- BEFORE (no DAY-dome binding): 0 dome batches, dome 1500 m, dynamic sky off (load);
  pure road 0.2646 dark 0.006 rgb (0.267,0.264,0.267); sky 0.141 dark 0.0 rgb (0.123,0.143,0.176) (B>R).
- AFTER (DAY-dome binding): 1 dome batches, dome 819 m, dynamic sky on (load);
  pure road 0.2646 dark 0.006 rgb (0.267,0.264,0.267); sky 0.7576 dark 0.0 rgb (0.740,0.759,0.798) (blown out).

Conclusion: binding is mechanically correct but causes sky blowout with no road benefit and no
exposure change under identical conditions. Reverted in code (forward revert); evidence kept.
RREFLECT skip + dry *R-dome hide remain the validated AO5 wins.
