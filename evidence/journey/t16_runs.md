# T16 — the ground-coverage alignment: root cause found, parity proven, the change REVERTED with the reason

Pre-registration (the row's done-when, earlier review note): make the port's ground coverage match
the shipped HAT at the 13 Monza port-only points **without widening blindly**; four checks —
(1) `v4_hole_check` at the 13 points shows no port-only triangles, (2) the 4 inherited holes
stay 0/0, (3) the 6 solid points stay 1/1 with identical heights, (4) a reproduction run of
the T13 baseline config shows the vault gone (no car launched >50 m; baseline `t11_dry`
64 relocs / 51 flips / player max_y 327) and the collision behaviour agrees with the original
at matched points. **All four pass, or the change is reverted with the reason.**

## Root cause (the investigation's result — stands regardless of the revert)

Every one of the **13 port-only points is sourced by `TERRAIN01/03/04.GMT`, material
`TERRAIN01NEW`** (input-mapping validated: the 62 HATTarget meshes' triangle counts sum to
the hatdump's `n_in=56,208` exactly; all five independently vertex-matched inputs landed in
TERRAIN meshes; the per-point source scan found no other mesh covering any of the 13).

Why the shipped `4Monza.hat` lacks them: **the shipped HAT predates those meshes.**
- Per-mesh sampled-centroid coverage vs the shipped file: TERRAIN01/02/03/04 = **0–1/12**;
  every other HATTarget mesh = **6–12/12** (TRACK01–48, OVAL, GFLOOR, PADDOCK01, WALLPIT00A,
  POLEBARRIER).
- The material name (`…NEW`) and the instance order (TERRAIN01–04 are the scene's *last*
  HATTarget instances, `4Monza.trk` L3001–3013) agree: the meshes were added after ISI
  generated the shipped HAT, which was never regenerated for the release.
- Monza ships **no TDF** (no `TerrainDataFile` anywhere in the install, none in the local
  ISI-motor/agentshare trees), so nothing else compensates — the port's `terrain_for()`
  no-TDF default assigns ter=0 to *every* material (the port keeps all 62 meshes).

## The parity proof (original-side, from the original's own artifact)

`UserData/Log/HAT/4MONZA.hat` (written by the original's own run, 2026-12-17 07:24) is a
read-round-trip of the shipped file (same 2,649,363 B payload, same declared counts
47018/61267/29286, sha1 differs only by the float low-bit noise — AO1's Imola pattern).
Point queries in **the original's runtime ground**:

| point | original runtime | shipped |
|---|---|---|
| (−280,−169) TERRAIN04 | **0** | 0 |
| (−657,−303) TERRAIN04 | **0** | 0 |
| (−1006,880) TERRAIN01 | **0** | 0 |
| (−342,−284) solid control | 1 [−22.863] | 1 [−22.863] |
| (−243,−469) inherited hole | 0 | 0 |

**The original's actual Monza ground has no TERRAIN surface** — the coverage alignment's
direction is right: the port's pre-cull ground carried surface the original does not have.

## The change (committed `1e1d45e` + `de7590f`, reverted `8eb3540` + `4ae75d3`)

`ground_gather` culled a scene triangle when the shipped ground lacked its **centroid**
(`ship_centre_covers`, `hat_query` on `g_hat_ship`); `ship_hat_load` moved before the gather;
`HAT_VERSION` 2→3. Offline validation chose the centroid rule over the any-vertex rule: the
centroid rule culls **all 13** points' covering inputs, the any-vertex rule only 7.

### Checks 1–3: PASS (new hatdump `dist/rfpc/run/hatdump_4Monza_t16/hatdump.bin`, 16,868 inputs culled)

1. **13 port-only points**: old port=1 → new port=0, shipped=0 at every point — matching the
   shipped side (full table in the run log; the built triangles 73,127 → 53,074).
2. **4 inherited holes**: 0/0 unchanged — no input covers them at all (a scene gap; immune to
   any build change).
3. **6 solid points**: 1/1 with heights **identical** to both the baseline dump and the
   shipped file (−26.732 / −26.551 / −26.821 / −18.953 / −22.863 / −21.360).

### Check 4: FAIL — the launches are not coverage-caused (the revert's reason)

Reproduction run `dist/rfpc/run/t16_repro` (the `t11_dry` autotest, identical config, the new
build; 16,868 culled confirmed in its log):

| metric | baseline t11_dry | T16 repro |
|---|---|---|
| relocations | 64 | 138 |
| crash-flip | 51 | **24** (the mosaic flip-walks halved ✓) |
| crash-track | 5 | 102 (the fall class grew: cars fall where the surface was removed) |
| cars launched >50 m | yes (max 843 m) | **yes (max 1044 m)** — check fails |

The launches did not go away, and the **launch origins are the same sites in both builds** —
all nine sampled origins sit where **old port=1, new port=1, shipped=1 (both cover)**:

| origin | old | new | shipped |
|---|---|---|---|
| repro car0 (−650,728) far end | 1 | 1 | 1 |
| repro car3 (322,−363) start | 1 | 1 | 1 |
| repro car−1 (268,−353) start | 1 | 1 | 1 |
| repro car1 (297,−365) start | 1 | 1 | 1 |
| repro car5 (−340,−260) | 1 | 1 | 1 |
| repro car4 (−334,−247) | 1 | 1 | 1 |
| baseline car−1 (302,−361) start | 1 | 1 | 1 |
| baseline car0 (−346,−278) | 1 | 1 | 1 |
| baseline car4 (−52,−331) | 1 | 1 | 1 |

So the ballistic launches occur **where both engines have ground**, pre-date the change, and
cannot be removed by any coverage alignment. T13's coverage-mosaic thesis holds for the
*flip walks* (51 → 24 with the cull) but **not for the >50 m launches** — the row's check-4
metric targets a mechanism the coverage does not control. (The 197 driven points lost to the
cull were 100 % TERRAIN-sourced — no road was lost — so the failure is not collateral damage
either; the loss manifests as the fall class, 76/118 grounded relocations on TERRAIN04.)

Run-condition caveats (recorded): the repro ran 696 sim-s vs the baseline's 1611 (timeout)
and at 23.8 vs 10 fps — but every baseline launch happened before t=696, so the launch
comparison over the common prefix is fair.

## Verdict

**The change is REVERTED with the reason (the done-when's second branch): checks 1–3 pass and
the alignment is proven correct against the original's own runtime HAT, but check 4 fails —
the launches persist at both-covered sites in both builds, so the coverage was not their
cause.** Keeping the change would also trade the vault class for a fall-churn (64 → 138
relocs) whose attrition parity is unmeasured (no original-side Monza race exists — the
runtime HAT came from a single-car run).

## Follow-ups (for the analysis's re-aim)

1. **The launch mechanism at both-covered sites** — a new unit: T13 exonerated the surface
   quality and the response path and traced the flips to the mosaic, but the >50 m launches
   survive the mosaic's removal. Candidate leads: the port↔shipped fallback boundary
   (the `g_hat_ship` id-offset hint path from `902c685`), the nose-dive pitch at *any*
   coverage edge (the shipped file's own edges), the CrashRecovery/teleport interaction.
2. **Re-aim T16 at the coverage-parity goal** — the three coverage checks pass and the
   parity is proven; a re-authored check 4 (e.g. the flip-class count, which the cull halves
   51→24, or an original-side Monza attrition run for the true parity number) would let the
   alignment land. The revert is one `git revert` away (`4ae75d3`/`8eb3540`).
3. **AC5's Zhuhai y=22.068 deck** — the same class (an extra plane the shipped file lacks);
   the per-mesh centroid method above identifies its source mesh directly.

Evidence: this file; `dist/rfpc/run/hatdump_4Monza_t16/` (the culled dump + log),
`dist/rfpc/run/t16_repro/` (the reproduction run), the baseline `dist/rfpc/run/t11_dry/`,
`knowledge/topics/gtr2-ground-hat.md` §T16.

## Addendum — the baseline-vs-T16 run-condition differences (analysis earlier review note)

The two runs' **configs are byte-identical** (`t16_repro/autotest.txt` is a copy of
`t11_dry/autotest.txt`: track=4Monza, veh=03064, journey, sesmins=0.2, laps=7, opponents=6,
weather=0, wseed=0x20261217, timescale=10, tyrelist, carlog; `rfpc.ini` with NoFocusPause=1
is global to the dist). The differences are **run conditions**, and they are material:

| condition | baseline t11_dry (Dec 17 13:22) | T16 repro |
|---|---|---|
| rendering fps | **10.0** | **23.8** |
| sim time reached | 1611 s | 696 s (900 s timeout hit) |
| renderer startup | 0.53 s (warm shader cache) | **41–49 s** (no shared cache in the run dir) |
| sim-s per wall-s | ≈10 (timescale=10 at 10 fps) | ≈0.8 (the run advanced far slower overall) |
| ground build | pre-cull (73,127 tris) | culled (53,074 tris) — the only *intended* difference |

**Premise stated precisely (earlier review note):** both runs launch cars >50 m — the baseline's
maximum is **843 m** (car 4; the player 327 m, recorded in `t13_preregister.md`'s own baseline
line) and the T16 repro's is **1044 m**; T13's *own* planned reproduction never ran
(`t13_runs.md`: "no new run needed" — no run dir exists in its 13:54+ window). So the
difference is not presence-vs-absence of launches but their **magnitude and the run
conditions** — and the condition table above is the clue: the launch metric is
**conditions-dependent** (same sites, magnitudes 843 → 1044 across runs of identical config),
which is also why check 4's absolute "no car launched >50 m" is a fragile gate for a chaotic
vault event. Any future launch-count gate should pin the fps/display conditions or compare
within a single run's phases.
