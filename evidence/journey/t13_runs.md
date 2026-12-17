# T13 — the launch root: cars vault off the port's ground mosaic in the off-track regions

Pre-registration: `t13_preregister.md`. Question (review #18.1/#19.1): what throws cars
100–500 m into the air on ground both engines cover?

## Checks, in order (all from existing evidence + the Monza hatdump — no new run needed)

**(a) The ground's surface quality: EXONERATED.**
- All five sampled launch points sit on flat triangles: `normal_y` -1.0000..-0.9993, corner
  heights flat to 0.1 m (practice launch (385,-342): 14 triangles within 6 m, total height
  jump **0.027 m**, all `flag=0`). No steep faces, no flagged triangles at the sites.
- The site's ground is not a hole either (covered by both engines at the sampled sites).

**(b) The response path: matches spec_collisions_joueur.**
- `physics_collision.c coll_feeler_records`: `jn = -vn/kk` (the plastic impulse cancels the
  approach velocity with the effective mass), `pv = jn·n − μ·jn·w` — the direction is the face
  normal + friction: **no vertical component unless the normal has one**, i.e. the structure
  the spec's "What prevents the game from launching a car" describes (rebound bound
  `min(sp, COLL_SLIDE_MAX)/-vn` present; contacts share the strongest elsewhere).
- The feeler heights follow the spec by default: `FeelersAtCGHeight` default 1
  (`physics_load.c:202`) — "the corner and side feelers at the height of the CG".
- The suspension never strained in any run: 218/218 `suspension:` notes say `0 parts pulled`.
- Car-car overlap is impossible at the flip sites: the bot↔carlog mapping resolved from the
  reloc coordinates (**aiN = carlog car N**), and ai0 was **alone (nearest car 162–1216 m)
  crawling at 1.3 m/s** during all seven of its flips.

**(c) THE CAUSE — the coverage mosaic (evidence).**
ai0's seven-flip walk traces exactly along the boundary of the port's ground coverage:

| point on the walk | port | game |
|---|---|---|
| (-240,-462), (-241,-465) | **1** | 0 (port-only) |
| **(-243,-469)** | **0** | **0 (a hole under the port too!)** |
| (-280,-169), (-293,-186), (-283,-170), (-280,-132) | **1** | 0 (port-only) |
| (-342,-284) | 1 | 1 (solid) |

Across all three hole-check rounds (23 unique points): **13 port-only coverage, 4 inherited
gaps (a hole in the port's ground too), 6 solid.** The off-track regions are a **mosaic**:
patches of port-built ground the shipped `HAT_Dedicated` never contains, with holes between
them (the shipped file has NO ground there at all — Monza has no TDF to compensate).

**Mechanism:** a car that leaves the racing line drives onto this artificial terrain; at a
coverage edge or a hole the front wheels drop while the car still has speed → the nose-dive
pitch **vaults the car** (the 100–500 m ballistic launches: the wet ai3 thrown to y=145 at
(-842,916), the practice player to y=183–424) or tumbles it along the edge (the flip walks).
Downstream, everything T11/T14 measured follows: landing damage (`cr` to 34,727), engine
deaths (T14's `rpm=0`), cars stuck off-track → removals (T11's DNFs).

## Verdict

**Immediate cause named with evidence: the port's ground build produces coverage the shipped
`4Monza.hat` does not have (13 of 23 sampled points) interleaved with holes, in the off-track
regions — cars vault off this mosaic's edges.** This is the same port-vs-shipped coverage
difference AC5 found at Zhuhai (the "extra surface" open item), now with a behavioral
consequence: **launches** rather than only a coverage note.

- **Classified record + fix direction (the done-when):** align the port's ground build with
  the shipped HAT in these regions (identify what builds the extra patches — the AC5 question:
  a deck/roof/bank the shipped ground excludes, or a build artifact) — that is AO1's gap work;
  the flip/launch counts above are the before-baseline for any fix (`t11_dry`: 64 relocs /
  51 flips / player max_y 327; `m5_wet10`: 42/19/424).
- No parity claim: the original's cars falling through the shipped void at these points is
  inferred from the shipped file, not observed.
