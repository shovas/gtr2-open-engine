# AO5 road/sky visual fix (2026-12-24) — RREFLECT overlays + GTR2 rain domes

## Context
Planner 20261224a identified (visual inspection + 4Imol.trk/.gtr forensics): the pure
asphalt road rect (550,520)-(950,680) was ~RGB 0.001 in all prior captures, while the
worker's old "road-centre" rect (440,620)-(840,900) overlapped the cockpit/dashboard and
measured dashboard brightness, not road.

## Fix A (validated)
`game/track_scn.c`: in GTR2 mode skip instance blocks whose name starts with `RREFLECT`
(`RREFLECT01..47` wet-reflection overlays, ~1 cm above road, blend 5/6, `RREFLECT00.DDS`
absent at runtime -> rendered opaque black over asphalt). 34/34 GTR2 .trk files contain
RREFLECT; 0 RF1 tracks.

## Fix B (validated)
`game/track.c` / `game/track_sky.c` / `game/track_internal.h`: recognize GTR2 rain domes
`SUNRISER/DAYR/SUNSETR/NIGHTR` as dome entries (dome slots 4-7, same sun-position base as
0-3) and hide them when dry (`weather_rain() <= 0.01`). Previously they were never
registered, so `NIGHTR` drew over the daytime sky.

## Measurement (same paused Imola protocol, GTX 1060/580.196/Vulkan, opponents=0)
- baseline `ao5slopefix1` (before): pure road mean 0.0013 dark_frac 1.0 rgb (0.001,0.001,0.003); sky 0.069 dark_frac 0.237 rgb (0.082,0.067,0.058)
- RREFLECT skip only `ao5rreflect1`: pure road 0.179 dark_frac 0.006 rgb (0.179,0.179,0.184); sky 0.033 dark_frac 1.0 rgb (0.035,0.033,0.032)
- RREFLECT + rain-dome hide `ao5rreflect_sky1`: pure road 0.265 dark_frac 0.006 rgb (0.267,0.264,0.267); sky 0.141 dark_frac 0.0 rgb (0.123,0.143,0.176) (B>R)

## Notes / not claimed
- Old "road-centre" rect was dashboard-contaminated; old road-brightness numbers are not
  comparable as road measurements. Pure-road is now visible (~0.265 mean) but this is not
  claimed equal to original.
- Dynamic sky (`~Dynamic Sky`) still reports "0 dome batches of SKY" / off on GTR2 in this
  capture (plan's part-2 DAY-dome binding not applied). Static domes now show correctly.
- Auto-exposure still logged as 2.5 in this capture; kerb blowout not re-measured.
- Shadow-acne on newly visible road not visually inspected (numeric dark_frac 0.006 only).
- RF1 quick smoke PASS (`toban_form06`, 2026-12-24). `ci_preflight --mode quick` green.
