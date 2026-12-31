# Imola pit trigger geometry — 2026-12-31

## Result and scope

Read-only decode of the writable GTR2 test-copy Imola `.trk`, `.gtr`, and `.AIW`; no game was launched, no build was run, and no original-install bytes were accessed or changed. Both named trigger meshes decode under the repository's GTR2 2.10 GMT grammar. Their effective scene pose is identity, so the decoded vertices are world coordinates in the game's `(x,y,z)` frame. The XPITIN mesh is a two-triangle, slightly non-coplanar quad; the XPITOUT mesh is a two-triangle, effectively planar quad. The AIW branch centerline has a directed edge crossing each lower triangle. The AIW main-loop's two long closing links also have straight-chord intersections with XPITIN; this is retained as a geometry/topology caveat, not claimed as a physically driven or original-game crossing.

## Pinned inputs and extraction

The writable test-copy files were:

| File | Bytes | SHA-256 |
|---|---:|---|
| `4Imol.trk` | 99,504 | `e639801d55c39fb01a4ca0f79d2a2383f40a277d8b762030011c061a2a5d4214` |
| `4Imol.gtr` | 19,129,001 | `c50daf455b898cb164ea66d27f532a8af34adba4efbe64ccffb9b7d4cf37e171` |
| `4Imol.AIW` | 383,903 | `1d07b91f69120400c7cf9974e32db2a07a3728702e6a1c83ac4cc276aa4d50a4` |

The `.trk` is the scene selected for this location when no `.scn` exists (`game/track.c:1553–1584`). Its root-level `Instance=xpitin` and `Instance=xpitout` blocks at lines 3877–3888 each specify `Render=False`, `Change=False`, a `MeshFile` with `CollTarget=True HATTarget=False`, and `Response=VEHICLE,PITSTOP`; neither instance specifies `Pos` or `Orient`.

`4Imol.gtr` is GMOTORMAS10 type 0 with 873 records. Per `game/mas.c:269–285`, the directory begins at byte 24, records are 256 bytes, and member data begins at `24 + 873*256 = 223,512`. Case-insensitive exact member matches were unique:

| Member | Directory record | Relative data offset | Absolute archive offset | Unpacked / stored bytes |
|---|---:|---:|---:|---:|
| `XPITIN.GMT` | 868 | 18,896,376 | 19,119,888 | 2,502 / 544 |
| `XPITOUT.GMT` | 869 | 18,896,920 | 19,120,432 | 2,608 / 584 |

Each stored payload zlib-decompressed to exactly its directory's unpacked size. The decompressed bytes at GMT offset `+0x08` pass the repository's `gtr2_version_ok` transform for `GMOTOR_GMT_2.10` (`game/gmt.c:894–901`). Each has one primitive (`u32 count=1`, `u32 first_record=0x210` at `+0x16c/+0x170`). No decryption or guessed header path was needed.

## Decoder and effective pose

The decode follows the current repository reader, not an independent claim about all original-game GMT variants. `game/gmt.c:1173–1190` defines the GTR2/GTL layout: 108-byte records; vertex count/offset at record `+12/+16`; index count/offset at `+40/+44`; 32-byte vertices with xyz floats at vertex `+4/+8/+12`; and a four-byte lead before u16 indices. `parse_gtr2_plain` zero-initializes `GmtMesh`, sets only an identity basis, and reads these xyz fields directly (`game/gmt.c:1177–1190, 1209–1222`). It does not read a GMT pivot matrix for this GTR2 layout; the zero-initialized origin is `(0,0,0)`.

Scene pose is also identity: the two blocks are top-level, contain no `Pos`/`Orient`, and create a root `ScnInst` with identity local matrix (`game/track_scn.c:526–545, 991–1004`). `scn_poses` composes only explicit instance poses and ancestors (`:1415–1438`); `scn_mesh_line` clears `own` when loading each GMT (`:1241–1300`); with no pose, `req_move` returns false (`:1464–1476`) and `track_build.c:1273–1277` does not transform the vertices. Thus the coordinates below are the current loader's effective world-space trigger triangles. The port source establishes that named CollTarget trigger meshes form the planes and that vehicle feeler segments cut them (`track_scn.c:768–773`, `physics_collision.c:887–905`); it does not establish original-GTR2 runtime parity.

The parser's topology rule matters. For XPITIN, record flags are `0x00004011` and index count is 5, so the current code selects strip conversion (`ic % 3 != 0`, absent `0x20000000`); it discards the initial degenerate `(0,0,0)` and emits `(1,0,2)` and `(1,2,3)` (`game/gmt.c:1259–1278`, `:487–518`). For XPITOUT, index count is 6, so it is a triangle list: `(0,1,2)` and `(1,3,2)`. Treating XPITOUT's six values as a strip would introduce a false third face.

## World-space geometry

Coordinates and values below are decoded directly from the two vertices streams. Normals are unit cross products in emitted index winding; the signed plane equation is `n·p + d = 0`. They describe winding orientation only; this is not evidence that the runtime trigger is one-sided.

### XPITIN

Vertices in metres:

| Vertex | x | y | z |
|---:|---:|---:|---:|
| 0 | -11.018005 | -13.309923 | 391.489990 |
| 1 | -3.324043 | -14.447163 | 422.167114 |
| 2 | -11.018005 | -28.318922 | 391.490265 |
| 3 | -3.080194 | -28.256405 | 422.106201 |

Bounds: `x=[-11.018005,-3.080194]`, `y=[-28.318922,-13.309923]`, `z=[391.489990,422.167114]`.

| Emitted triangle | Centroid (m) | Unit normal | d | Area (m²) |
|---|---|---|---:|---:|
| `(1,0,2)` | `(-8.453351,-18.692003,401.715790)` | `(-0.96995857, 0.00000445, 0.24327018)` | -105.924790 | 237.346534 |
| `(1,2,3)` | `(-5.807414,-23.674163,411.921193)` | `(-0.96782493,-0.01819724,0.25096567)` | -109.429442 | 218.417123 |

The face normals differ by about 1.2 degrees, so do not collapse this trigger to a single exact plane. The AIW branch edge **record 967→968** (`4Imol.AIW` lines 12366–12378; `WP_PTRS.next`) crosses triangle `(1,2,3)` at `t=0.64902`, approximately `(-9.8205,-27.7674,396.1484)`. Its signed distances to that triangle's winding plane change from `-3.093 m` to `+1.673 m`, i.e. the AIW-directed chord crosses toward the positive-normal half-space. The pit branch begins at record 947; record 947→967 is about 101.532 m along `next` links, so the cut is about 104.72 m from that start by polyline distance. (`WP_PTRS` uses the second value as next and the third as branch, per `game/track_aiw.c:302–324, 597–604`.) The other triangle is not hit by this waypoint edge.

There are also main-loop `next` edges 945→946 and 946→0 with chord intersections against triangle `(1,2,3)`: respectively `t=0.69444` at `(-10.3024,-27.8123,394.2867)` (signed `+244.411→-107.543 m`) and `t=0.29623` at `(-10.1921,-27.8143,394.7118)` (signed `-107.543→+255.497 m`). These links are unusually long (about 360.616 m and 371.656 m), and the straight chord is only an AIW waypoint representation; it is not a sampled road centerline or human trajectory. Preserve this possible main-loop overlap as a follow-up check instead of claiming either an actual false trigger or that XPITIN is branch-only.

### XPITOUT

Vertices in metres:

| Vertex | x | y | z |
|---:|---:|---:|---:|
| 0 | -272.092285 | -14.860305 | 429.777313 |
| 1 | -274.290344 | -14.992514 | 414.719421 |
| 2 | -271.256439 | -28.646498 | 429.744720 |
| 3 | -273.454437 | -28.778660 | 414.686829 |

Bounds: `x=[-274.290344,-271.256439]`, `y=[-28.778660,-14.860305]`, `z=[414.686829,429.777313]`.

| Emitted triangle | Centroid (m) | Unit normal | d | Area (m²) |
|---|---|---|---:|---:|
| `(0,1,2)` | `(-272.546356,-19.499772,424.747152)` | `(-0.98764144,-0.06022201,0.14469862)` | -331.812717 | 105.092133 |
| `(1,3,2)` | `(-273.000407,-24.139224,419.716990)` | `(-0.98764176,-0.06022660,0.14469451)` | -331.811173 | 105.091744 |

The normals and offsets agree to floating-point precision at this scale. AIW branch edge **record 1020→1021** (`4Imol.AIW` lines 13002–13014) crosses triangle `(1,3,2)` at `t=0.87570`, approximately `(-273.1174,-27.5276,417.5080)`. Signed distances change from `-4.466 m` to `+0.634 m`, so this AIW-directed chord also crosses toward the positive-normal half-space. The cut lies about 378.5 m along the branch from record 947 (373.991 m to record 1020 plus the fractional segment). The nearby fallback/team-0 stall is around x=-241 m, but the selected player stall is not established by this static content decode.

## Acceptance and limits

Both members, parser grammar, effective default pose, per-face bounds/centroids/normals, and branch-edge intersection/crossing signs are reproducible from the hashes and source offsets above. The main-loop XPITIN chord intersections are a material caveat: the AIW polyline can localize candidates but cannot prove road-surface contact, a player trajectory, or how the original GTR2 filters event dispatch. No service, stall selection, live steering response, or original parity is claimed. A later controlled port run should preserve world pose/input and pit-state around each crossing, while any original-game comparison needs separate authorization and evidence.

## Erratum: waypoint indexing and linked edges (2026-12-31)

The XPITIN/XPITOUT mesh vertices, triangle cuts and signed plane distances above remain valid, but the AIW edge labels, distances from branch start and two alleged main-loop `next` links were wrong. `game/track_aiw.c:397–400` begins a waypoint at `wp_pos`; `:597–604` stores `WP_PTRS` and commits that same waypoint through `wp_commit()` (`:223–306`). A fresh parser-indexed read of the unchanged writable `4Imol.AIW` pairs each `wp_pos` with its following `WP_PTRS`. Thus indices 965, 968 and 969 have positions `(8.4846,-27.8011,395.3038)`, `(-6.6294,-27.7718,396.1304)` and `(-11.5462,-27.7650,396.1581)`, respectively. The quoted XPITIN cut `(-9.8205,-27.7674,396.1484)` is on the linked **968→969** edge at `t=0.64902`; recomputed branch polyline distance from 947 is **109.80 m**. From 965 it is **18.33 m**. The quoted XPITOUT cut `(-273.1174,-27.5276,417.5080)` is on linked **1021→1022** at `t=0.87570`, about **383.57 m** from 947. The prior `967→968`, `1020→1021`, `104.72 m` and `378.5 m` labels/numbers must not be used.

The cited `+244.411→-107.543 m` XPITIN signed-distance chord is actual 946→947, whose `WP_PTRS.next` values are **0** and **948**, respectively; 946→947 is not a linked edge. The next alleged chord is likewise a position-order artifact. The real main-loop closing links 945→946 and 946→0 have XPITIN plane signs `+238.330→+244.411` and `+244.411→+250.493 m`, with no plane crossing. Withdraw the claimed two main-loop intersections and the corresponding 360/371 m lengths. This correction does not prove that no other main-loop geometry intersects XPITIN; it removes only those two false claims. The triangle geometry and the need for a physical player-entry discriminator remain.
