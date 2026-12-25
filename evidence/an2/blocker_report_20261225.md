# Consolidated blocker report (2026-12-25) — remaining open plan items

## Summary
All unblocked, evidence-validatable items from plan 20261224a have been advanced with
commits/checks. Remaining items are blocked on external input, visual validation, or
toolchain artifacts. No push/tag/VERSION/`--mode full` performed.

## Completed this session cluster (local commits)
- `e4d0147` RREFLECT wet/dry overlay skip + dry *R-dome hide (pure road 0.001→0.265, sky 0.033→0.141; ci_preflight quick + RF1 smoke PASS)
- `1deb9b4` DAY-dome binding reverted after controlled fixed-seed A/B (sky blowout 0.141→0.758, no exposure benefit)
- `a56f28d` HUD §3.2 MoTeC coordinate polish (before/after shots, green checks)
- `d5c049e` AM2 Row 5 formally closed with recorded caveats
- `88ac4eb` AQ1 RFV_ENABLE_JCA default OFF (build + ci_preflight + RF1 smoke PASS)
- `32e4df7` AP1 Tier 1 file-backed rfShared mirror (39647-byte validation)
- `151db28` T.exposure default 2.5→1.5 (controlled sweep evidence)
- `59e3287` B2 PLR-key wet method integration (--wet flag, default 0, evidence)
- `36bccc5` B2 wet positive control 3.208s (20.0/20.6°C)
- `cd6d33a`, `9e76798` port-vs-original wet-brake spot check
- `852ca47` am_diff --wet convenience
- `a8b2ca7` B5 cold empty-cache GTR2 verification (glslang 16.7.0 loaded, programs 12 failed 0)
- `3936140` tone fixed-exposure log instrumentation
- `4462317` memory blocker update (T.exposure fixed default finding)
- `42d413a`, `9037011` AO5 start-light anim scan (no fix, layout unproven)
- `1881211`, `8a68ba7`, `debaf62` exposure experiments (dynsky-off, g_sky.exposure, T.exposure sweep)
- `b0e8850`, `4a07eea`, `d46264e` B2 weather.txt generator + chmod fallback A
- `34a2aa8`, `9037011` GMT2 anim scan evidence
- `9180044` B5 build evidence (cold run blocked at time, now completed)

## Blocked items (need external input / visual validation / spec)
1. **Start-light GMT2 anim layout (plan §3.3, STLITA/stlit.tga):** `gmt2_read_materials()` doesn't parse animation frames/seq. Confirmed u32@+24 is not frame count (1251 records with u32@+24>1 but no numbered textures). Needs owned GMT2 stage-animation field layout spec/reference.
2. **Windscreen GL_A8/PL_A8 sunstrip:** prefixed WINDOWS texture bind confirmed working (ao5aicars9 log). Material blend 5/6 L0CMAPT0. Defect is likely alpha/blend/shader interpretation but needs visual confirmation (no image inspection capability in this session).
3. **AO3/M6 (B5):** local MSVC build succeeded (EXIT 0, glslang 16.7.0 loaded, programs 12 failed 0, cold empty-cache verified). Build script hardening (showIncludes hash, SHA-256 provenance) already present. Blocked on missing `glslangpkg`/`sdk7-x64lib-full` for future rebuilds; artifacts present this session.
4. **AO4 wet-brake protocol:** B2 PLR-key method validated (run 265: 20.0/20.6°C, 100→0 3.208s). weather.txt seeding ineffective. Full-wet 100→0 target (3.05–3.15s) not captured (run 263 peak 68 km/h). Port-vs-original wet comparison spot-checked (2.764s vs 3.208s, not wetness-matched).
5. **Windscreen sunstrip visual validation:** needs screenshot pixel comparison.

## In progress / large follow-through
- Driving School Slice 1 (B8): corpus scan passed (20 `.dst`, 142 `.ds`, one Brno ATTEMPT start pose + feedback HUD overlay validated); scripted throttle-only diverged and earned no verdict. Original UI observation confirms four tabs, Brno challenge list/criteria, and TRAIN entering a timed cockpit state with green line; ATTEMPT/OBSERVE semantics, successful/failed lesson results, and return remain unverified. Details: `evidence/an2/ds_b8_runtime_validation_20261225.md`, `evidence/an2/ds_b8_original_ui_observations_20261225.md`.
- Time Trial: `SESSION_TIME_TRIAL` not wired; ghost polyline/result flow not implemented. Separate from Driving School; do after Slice 1.
- AO6 MSVC Bink video (B7): now closed after the 2026-12-24 MSVC `LoadLibraryA` build and live `main.bik` verification (`b91353c`).
- AP1/AP2 Tier 2–4: 64-bit InternalsPluginV03 ABI, optional WoW64 bridge, CCGEP feature absorption remain deferred until a concrete consumer/need.
- AO6 MSVC Bink video (B7): ~70-line LoadLibraryA loader, Windows-only, needs MSVC build + Wine test.
- AP1/AP2 Tier 2-4: 64-bit InternalsPluginV03 ABI, WoW64 bridge, CCGEP absorption.
- AP2 4-tier drop-in compatibility matrix (M7).

## Verification
- `./scripts/ci_preflight.sh --mode quick` green (last run).
- `./scripts/smoke_rf1_wine.sh --mode quick --dist dist/rfpc --timeout 150` PASS (toban_form06).
- No push/tag/VERSION/`--mode full` performed.
