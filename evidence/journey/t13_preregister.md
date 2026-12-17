# T13 pre-registration — the launch root (cars thrown 100–500 m on covered ground)

Recorded 2026-12-17 13:54 host, **before T13's own reproduction run** (review #19.1).
Prior evidence (already in hand, not this run): `evidence/journey/t11_runs.md` (the wet/dry
walks, the 15-point hole-check, the ai3 y=145 death), `knowledge/topics/gtr2-grid-placement.md`
(K11 mechanisms 1/2), `knowledge/topics/gtr2-ground-hat.md` (the ground exonerations + the
port-only coverage instances).

## What is being reproduced

A single bounded **dry** Monza journey run (weather=0, laps=7, `NoFocusPause=1`) whose
primary output is the **launch extraction**: every `carlog` sample with |y − local_ground| > 50
(the launches), with the car, the time, and the x/z — plus the `reloc:` walk. Baseline counts
from the existing runs to compare against: `t11_dry` 64 relocs / 51 flips / 4 removals,
player max_y 327; `m5_wet10` 42/19/5, player max_y 424.

## Judged by (in order)

1. **The immediate cause named with file:line or evidence.** Check (b)'s two live suspects:
   (i) the **wall/barrier triangles' normals** at a launch site (a vertical-ish wall face
   tilted up → the impulse `jn·n` gains a vertical component — the response code itself
   matches spec_collisions_joueur's no-launch structure, `physics_collision.c
   coll_feeler_records`), and (ii) the **feeler heights** — first pass says the spec rule IS
   implemented (`FeelersAtCGHeight` default 1, `physics_load.c:202`), so (i) leads; a
   per-car HDV override (`FeelersAtCGHeight=0` or a non-zero feeler offset) is the (ii) fallback.
2. A fix verified: the launch count (samples with y > 50) and the flip count before/after on
   the same config; or a classified record if the cause proves to be content/expected.
3. Original-side comparison only where bounded (no parity claim without observation).

## Outcomes

- Cause + fix → T13 DONE with before/after counts; or
- Cause classified (content/expected/other) → T13 DONE with the record; or
- The reproduction fails to launch cars → record that too (the existing runs' launches are
  the reference; a run without them changes the question).
