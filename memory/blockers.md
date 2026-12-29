# Active Blockers & Unblocking Candidates

2026-12-23. Read before declaring anything blocked, or when picking the next unblocked task.
Full playbook: `docs/BLOCKER_UNBLOCKING_PLAN.md` · Exact file/line blueprints: `docs/WORKER_UNBLOCK_BLUEPRINTS.md`.

## Session status (2026-12-23, worker recording)

- **CI `gen_physrp` break FIXED (tested, 2026-12-23):** `120546f` unified `g_gtr2_mode`,
  `physics_set_gtr2_mode`, `SLIP_MIN_SPEED=8.0` for GTR2, TC UI, netreplay propagation and CG pos
  export; `aaacb70` extracted `cornerdrive_pursuit` and unquoted heading refs. `gen_physrp --check`
  passes (734 names) and `./scripts/ci_preflight.sh --mode quick` is every step green.
- **Arm 1A after SLIP_MIN_SPEED=8.0 — PARTIAL, gap still open (tested):** cm46b/c repeatable slip
  -3.92..-3.95° (was -5.12..-5.17°, orig -2.20..-2.40°), R 9.19-9.27 m (orig 8.64-8.86), rear-force
  anchor chatter gone, but gap remains. New low-speed 24-28 km/h pair (new lowg_v27b vs orig241)
  matches R/forces (R 8.92 vs 9.10, latR/loadR -0.541 vs -0.543) but still differs 1.08° slip —
  RESOLVED as telemetry point convention (fit C: orig ~0.00 m, port-old +0.18 m; orig point ~0.17 m
  opposite side of port vel point from origin). Port pos now exported at vel point (C~0.000).
  Arm1A radius/force residual attributed to steering delivery (port 14.04 deg vs orig implied
  ~14.5-14.6 deg; tyres match) — `mb_rack_gains` x1.03 in GTR2 mode APPLIED+verified (Arm1A
  R 8.898 vs orig 8.894 m; RF1 smoke PASS). Details:
  `evidence/an2/gtr2_mode_slip_min_speed_20261223.md`, `evidence/an2/step1_residual_diag_20261223.md`.
  Do not close AM2.
- **HUD `run245` visual mode-2 — NOT a blocker (tested by planner):** `planner_review_20261223b` solved it
  visually (`1 Full -> 2 Minimal bottom-right box -> 0 Off -> 1 Full`); worker region diffs agree
  (`1==4`, `2` differs bottom-right, `3` differs all; `evidence/an2/step2_tcsc_ab_port_20261223.md`).
  Remaining is implementation (Mode-2 compact bottom-right box + deterministic corner-diff checker).
- **SC mapping RESOLVED (2026-12-23, tested):** flicks (fast/slow/ABS2) + large-slip power slide:
  original SC=1 == SC=0 everywhere (bt L-R 0.00 K, spin +1.50 vs +1.53 s); port SC1/SC2 heated
  brakes asymmetrically (+1.05/+2.05 K slow flick; +0.65/+2.75 K big-slip right side). Fix in
  `aids_pass`: GTR2 mode forces `g_run[STABILITY]=0` (display level kept). Verified post-fix port
  SC1: bt symmetric both maneuvers, spin +1.55 s. Details: `evidence/an2/step2_tcsc_ab_port_20261223.md`.
- **Arm 1A radius/slip gap — NOT blocked (tested):** `planner_review_20261223c` §2 proves
  `SLIP_MIN_SPEED=13.0` vs GTR2 `8.0` explains the `-5.15°` vs `-2.3°` slip, `R 9.3` vs `8.75 m`,
  rear-force chatter, and launch onset delay (triple convergence). Pending the `g_gtr2_mode` patch.
- **Host hygiene (tested):** orphaned `/tmp/cmp_lowg.py` infinite loop (PID 667915) killed with
  SIGTERM; `Xvfb :99` left running (shared display used by scripts). No runtime lock held.
- **True external blockers unchanged:** Category C / B14 only (native Windows cert, physical FFB
  hardware, GitHub account, two-PC WAN MP, tagging).

## Four "blockers" already busted (verified 2026-12-23)

- **M6 / AO3 MSVC toolchain "absent here" (`docs/MISSION.md`) — FALSE (tested):** BOTH
  `$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025` and `${TMPDIR:-/tmp}/open-gtr2/vs2010` +
  `sdk7-x64lib-full` + `glslangpkg` ARE present on this host. Unblock: forbid `$ZINC` glslang
  stub fallback in `scripts/build_pc_msvc_full.sh`, add `offsetof(glslang_input_t, code)==24`
  assert, pin header+DLL SHA-256 + `/showIncludes`, run cold empty-cache build under Wine → close M6.
- **AQ1 GPLv2 `game/jca_tables_gpl2.c` in MPL-2.0 engine — ELIMINABLE (tested):** Full scan of
  all **3,985 files in `GTR2Steam`** found **0 JCA-encrypted files (`0xFFFFB10F`)** (JCA is
  Race 07 / GTR Evo, not retail GTR2; single call site `game/fsutil.c:318`). Unblock: default
  `RFV_ENABLE_JCA=OFF` → 100% pure MPL-2.0 `rfpc.exe` with zero retail GTR2 impact (optional
  separate `jca_decrypt.dll` or opt-in flag for Race 07 / encrypted mods).
- **Original GTR2 wet weather forcing (AO4 / wet brake) — input provenance unresolved:** Run 217
  has 21.2/30.3 °C telemetry but no retained seed, file hash or read trace; do not attribute
  the temperature shift to the seed. The 2026-12-29 PE trace found internal-selector-0
  generation/write during `Game::Init` and a separate session-restart load path, but no mapping
  to result metadata `FRACE Weather=0` or run-specific file read. Next discriminator: one
  no-edit, path-filtered Race Weekend file-access observation from the current queue in
  `docs/MISSION.md`; no weather seed or fuel comparison before it.
- **Driving School (`MISS`, Row 13) — PLAIN ASCII FORMAT (tested):** Both `*.dst` and
  `<Track>/*.ds` (e.g. `Anderstorp/A1_Level 1.ds`) are plain ASCII key-value files containing
  track/car/setup/weather/thresholds AND the full instructor ghost path (`Pos`/`Perp`/`Ori`/
  `Time`/`Gear`/`Speed`/`Pedals`). Unblock: Slice 1 clean-room `.dst`/`.ds` parser + ghost
  polyline renderer; Slice 2 inspect `.DSI` via AL1 only for optional extras.

## Active technical & operational unblocks (priority order)

1. **CI broken (`a3bab4a`) + cornering Aids-OFF gap (`cm46/47`) + SC probes (`474a553`):**
   - `python3 tools/gen_physrp.py --check` FAILS (`game/physrp_names.h:32` hand-edited out of
     order). Unify `g_gtr2_aids` → `g_gtr2_mode`, set GTR2 default `MinSpeed=8.0f` in
     `game/physics_files.c:1104,1150` (RF1 stays `13.0f`), fix `game/race.c:1539` (`top=2`) &
     `game/settings.c:89` (`k_aid3`), propagate to `game/netreplay.c`, run
     `python3 -I tools/gen_physrp.py` + `./scripts/ci_preflight.sh --mode quick`. (tested)
   - Controllable SC test (ONLY after `MinSpeed=8.0f` if needed): wide straight `75–85 km/h` →
     **`throttle=0.0` (coast)** → `steer +0.6` (`0.35 s`) → snap `-0.8` (`0.8 s`) so `stability_k`
     terms add (`|e|≈0.18–0.25 >> 0.08 rad`) without power-spin. (inferred from code)
2. **HUD Slice 1B blind captures (`hudoverlay3`/`hudmulticar6`):**
   - `run245` already visually solved (`1 Full → 2 Minimal bottom-right box → 0 Off → 1 Full`;
     Assist #5 = Shield/`Invulnerability`). Set `Allow HUD in cockpit="1"` (or nose/chase view)
     for captures; add deterministic corner-diff Python checker (Mode 1/2 vs Mode 0 on static frame)
     so worker never blocks on image inspection. (tested)
3. **AO5 Imola visual defects + AL2 GPU matrix:**
   - Sky discriminator RUN (2026-12-23, tested): `~Sky After The Scene=0` cuts near-black sky
     pixels (dark frac 23%->3%) but sky stays ~3.7x darker than original (0.101 vs 0.379) —
     contributor only; log hints LOGOMAP.MAS absent / 0 dome batches. Black road, grey AI cars,
     windscreen elements still open. Details: `evidence/an2/hud_verify_ao5_20261223.md`.
     Road discriminator DONE (2026-12-23, tested): road texture faintly sampled ~4x dark
     (lum hist 57% <16 vs orig 0%), textures load/content healthy (ROAD.DDS mean 0.284), census
     shows w68=-1 on all road stages vs walls 4-6. Mip test DONE: forcing -1->1 (level0) left
     road unchanged (0.064 vs 0.065) — ruled out. L0NoLighting test: road 0.065->0.123, sky dark
     23%->0% — level0 vertex lighting is ~half the darkening. Ruled out since: vCol=white (no
     change), tonemap off (darker), N.L=1 (no change), material tint (GMT2 defaults white).
     SUNV=1 test: road .065->.113 — fragment sun-shadow term ~0 mixes DX7 materials to
     ambient-only. ROOT CAUSE FOUND+FIXED (2026-12-23): cascade-pass slope-scaled rasterizer
     depth bias is negated on back-facing polygons; road lots are back-facing from the sun, so
     stored road depth sat nearer and PCF read shadow. Fix: DepthBias(0,0,0) in
     vkg_sun_cascade_begin (plane-compare+eps+normal offset carry the bias). Validated:
     road-centre .065->.103/.105 (2 runs; SUNV-forced ceiling .113), top dark .23->0,
     ci_preflight quick green. **ROAD/SKY MEASUREMENT CORRECTED + FIXED (2026-12-24, planner_review_20261224a):**
     old "road-centre" rect (440,620-840,900) overlapped cockpit/dashboard; pure road is
     (550,520)-(950,680) and was mean 0.001/dark 1.0 in all prior captures. Cause A: GTR2
     RREFLECT01..47 wet-reflection overlays (blend 5/6, RREFLECT00.DDS absent) rendered opaque
     black over asphalt — fixed by skipping RREFLECT* instances in GTR2 mode (track_scn.c).
     Cause B: GTR2 rain domes SUNRISER/DAYR/SUNSETR/NIGHTR were not registered as domes, so
     NIGHTR drew over day sky — fixed by registering/hiding *R domes when dry (track_sky.c/
     track_internal.h/track.c). Validated (ao5rreflect_sky1): pure road 0.265 dark 0.006 (was
     0.001), sky 0.141 dark 0.0 B>R (was 0.033 dark 1.0). RF1 smoke PASS, ci_preflight quick green.
     Remaining AO5: old dashboard-contaminated brightness comparisons are not road-comparable;
     pure-road now visible but not claimed equal to original; dynamic-sky DAY-dome binding tested
     (plan 20261224a §2.2) and reverted: mechanically binds (0->1 dome batches) but controlled
     fixed-seed A/B shows sky blowout 0.141->0.758 with road unchanged 0.265 and exposure still 2.5
     (evidence/an2/ao5_day_dome_binding_20261224.md). Exposure 2.5 was a fixed fallback (no auto-exposure;
     `T.exposure` in vk_tone.c), not scene-driven: dynsky-off and `g_sky.exposure` forced 1.0 left
     render unchanged, while `T.exposure` 2.5->1.5/1.0 brightened road 0.2646->0.3337 and sky
     0.1410->0.1642 (controlled fixed-seed sweeps). Default changed 2.5->1.5 (`151db28`, conservative;
     global-visual risk remains). Static domes show correctly; shadow-acne on newly visible road not
     visually inspected; remaining sky/exposure tuning,
     grey AI cars (MECHANISM FIXED 2026-12-23, visual confirmation indirect):
     GTR2 .car files have no DefaultLivery and per-car paint is <stem>_<texture> in team
     archives (not loose livery DDS). Fix: upload_named/upload_stage resolve numeric-stem
     prefixed textures from the car folder archives (frame<=0 gate; was frame<0||>=100 so
     frame-0 still textures missed), falling back to generic; opponent bind carries car dir.
     Validated (ao5aicars9): prefixed binds logged for player+3 opponents (03064/03072/03001),
     opponent textures 957->1406. `opponent liveries` counter stays 0 (counts loose DDS loads)
     — expected for GTR2. Evidence: `evidence/an2/ao5_ai_paint_prefix_fix_20261223.md`),
     windscreen artifacts. Details:
     `evidence/an2/ao5_road_discriminator_20261223.md`.
     4-point triage (`planner_review_20261223b.md` §4); run on NVIDIA Vulkan (GTX 1060 here). (tested)
4. **AO6 MSVC video (`bink_none`):** `game/bink.c` uses only FFmpeg's C API (`avformat-61.dll`,
   `avcodec-61.dll`, `avutil-59.dll` already built by Zig). Unblock: runtime `LoadLibraryA` +
   `GetProcAddress` loader (zero `.lib` needed, graceful fallback) or `lib.exe /def:` import libs.
   (tested: `bink.c` + `cmake/ffmpeg.cmake`)
5. **AP1/AP2 32-bit plugins (`BLK`, Row 21) & native Linux telemetry:**
   - 4-tier strategy: (1) optional file-backed `plat_telem_map` (`Z:/dev/shm/...`) for native Linux
     readers alongside `$rFactorShared$`; (2) 64-bit native `InternalsPluginV03` ABI (`Plugins64/`);
     (3) optional out-of-process 32-bit WoW64 bridge `rf_plugin_host32.exe` for callback-only legacy
     plugins; (4) absorb CCGEP player features natively, mark x86 memory hooks out-of-scope.
6. **Irreducible external (keep untouched):** Native Windows GUI certification (`Gate 4`/`U1–U3`),
   physical FFB wheel hardware, GitHub account (`R8`), two-PC WAN MP, tagging.
