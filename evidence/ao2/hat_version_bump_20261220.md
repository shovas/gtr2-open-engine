# AO2 closeout: HAT_VERSION bump and bare-green rule drop (2026-12-20)

Per G001 §3g point 4 (planner guidance, 2026-12-20 late evening). Code only, no behaviour change intended.

## 1. HAT_VERSION 2u -> 3u (`game/hat.h:17`)

The classifier landed (`ea30f47`/`4e9b655`) with the cache key unchanged (`ground_key` hashes HAT_VERSION, `track_gdb.c`), so a machine holding a pre-fix `.hat` cache would silently keep the all-road classification while a fresh-cache gate passes.

Before/after HAT triangle counts (fresh run dir each time, so the ground is rebuilt; the count is `g_hat.count` in the `track:` line, plus the collision ground):

| track | before (HAT_VERSION 2u) | after (HAT_VERSION 3u) | same |
|---|---|---|---|
| 4Monza | ground 71992, collision ground 40797 | ground 71992, collision ground 40797 | yes |
| 3Donington | ground 39863, collision ground 29620 | ground 39863, collision ground 29620 | yes |

Before values from `${TMPDIR:-/tmp}/open-gtr2/evidence/ao4/wet_probe*.stdout` and `evidence/an2/post_quitafter_smoke.stdout`; after values from `evidence/an2/hatcount_after.stdout` (4Monza, 738/738 meshes, rebuilt in a 6325 ms load) and `evidence/an2/hatcount_after_don.stdout` (3Donington, 687/687 meshes, 6569 ms load). The bump changes the cache key only; no triangle is lost.

## 2. Bare "green" rule dropped (`track_gdb.c notdf_terrain_for`)

The substring precedence actually implemented is now, in order:
1. `kerb` / `curb` / `rumble` -> terrain 3
2. `gravel` / `sand` -> terrain 2
3. `grass` -> terrain 1
4. anything else (road/pit/concrete/asphalt/tarmac/unknown/default) -> terrain 0

The removed rule mapped "green" without road markers to grass. It rested on no evidence: "green" alone is ambiguous (ROADGREEN is road, GREENWATER is not road, grass verges are green). No `green`-named material exists in the GMTs of 4Monza, 3Donington or 4Imol (checked with strings over their .gmt files), so the drop is a no-op for the sampled content; the guesses are simply no longer made.

## 3. `legal` noted, unchanged

`legal` stays as the fallback sets it (road-ish/default 1, grass 0, gravel 0, kerb 1) until someone traces what the game does with it (G001 §3g: keep legal=1 until traced). Not changed here.
