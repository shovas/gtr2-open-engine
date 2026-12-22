# T18 pre-registration — the both-covered launch mechanism

Recorded 2026-12-18 00:49 host, **before any T18 measurement** (analysis earlier review note).
Context: `evidence/journey/t16_runs.md` (the coverage alignment passed its three coverage
checks and was reverted because the >50 m launches persist), `evidence/journey/t13_runs.md`
(the mosaic verdict — now corrected: it explains the flip walks, not the launches), the
nine-origin both-covered table in t16_runs.md.

## What is being explained

Cars vault >50 m (100–1044 m observed) at Monza sites where **old port=1, new port=1,
shipped=1** — both engines cover the ground, and the sites launched in the pre-cull baseline
too. The launches are **conditions-dependent** (same sites, magnitudes 843 → 1044 across
byte-identical configs at 10 vs 23.8 fps), so every measurement must record its run
conditions (fps, sim duration, build).

## Discriminators (pre-registered; one cause at a time)

1. **Surface material at the origins** — the terrain/ter index + material of the triangles at
   the launch origin (the hatdump tag byte `ter`, the mesh's material name); do the origins
   share a material the racing line does not?
2. **Wall/barrier normals** — the collision geometry near the origin: a vertical-ish wall
   face tilted up gives the impulse `jn·n` a vertical component (T13's suspect (i), never
   measured at the T16 origins — T13 measured the GROUND triangles only). Method: point the
   port's wall/collision dump at the origin's ±5 m box, list the faces + normals.
3. **Suspension state at takeoff** — the per-car suspension travel/parts-pulled in the frames
   before y takes off (the carlog/`suspension:` notes; T13 saw 218/218 clean *globally*, not
   at the origins).
4. **Placement yaw** — the car's heading vs the surface's slope/tangent at the origin (a
   placement-yaw mismatch would load one side; the grid-placement yaw topic's ~0.3° item is a
   cousin). Needs the orientation (the shared map's ori fields, or the AIW/grid yaw).
5. **AI inputs** — the steering/throttle/brake of the launching car in the frames before
   takeoff (the `aitoggle:` lines carry sw/thr/brk; the shared map has the per-car inputs) —
   e.g. a full-lock steer at speed tipping the car.

## The measurement (earlier review note)

At **one launch origin** (candidate: the start-straight site (268–322, −333..−365) — present
in both runs, both-covered, hit by three cars), capture the launching car's **initial
conditions at takeoff**: speed, yaw, vertical velocity, contact normal — plus the five
discriminators above. Source: a fresh journey run on **pinned conditions** (record the fps,
the build, the config) with the shared-map telemetry (`tools/telemread.exe` at 20 Hz — the
per-vehicle block carries orientation, local velocity, accelerations and the wheel/contact
fields), aligned against the carlog's y-crossing (the launch instant).

## Judged by (in order)

1. The immediate cause named with file:line or evidence — one discriminator must separate the
   launching frames from matched non-launching frames at the same site.
2. A fix verified: the launch count (carlog samples |y − local_ground| > 50) before/after on
   the SAME pinned conditions; or a classified record (content/expected/chaotic) if no
   discriminator separates.
3. Original-side comparison only where bounded (no parity claim without observation — the
   original's Monza attrition is unmeasured).

## Outcomes

- Cause + fix → T18 DONE with before/after counts on pinned conditions; or
- Classified (e.g. a chaotic vault inherent to the physics at these sites) → T18 DONE with
  the record and the gate recommendation (the launch metric is conditions-dependent — a
  future gate should pin fps/display or compare within one run).
