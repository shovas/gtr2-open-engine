# AO5 pit HUD fresh-route preflight — 2026-12-29

**Outcome: stopped before runtime.** No executable was launched and no screenshots or game-state logs were generated for this candidate. This note supersedes the earlier launch-status assumption that pre-Race session clocks would stay below 40 s.

## Candidate input and fidelity boundary

The planned private route reused the retained T5 Imola/Porsche journey baseline, adding the parser-recognized `forcepit` trigger, `carlog`, and a finite 22-shot `shotat=40,42,...,82` schedule. It did not include the historical `cmd=Toggle AI Control@27`; current `autotest_pit()` owns the one-shot handover. Exact candidate input bytes and a preflight hash note are preserved in `../open-gtr2-evidence/ao5/pit_hud_fresh_route_20261229/`. No proprietary install assets are included in that bundle.

The candidate private run directory is `dist/rfpc/run/ao5_pit_hud_fresh_20261229`; it was prepared but **not launched**. Its profile was privately copied from the staged default profile and changed only `Allow HUD in cockpit` from `0` to `1`; the staged source profile hash was `32909bc1c0100734ee9d99499e576d71b07a0e4611d0ee0316b16371bc28cb64` and the private copy hash was `619124795d8cc4d8bc460d04b6d2012b39d417861e079f327e9ad17b694f7fc1`.

## Verified preflight facts

- Candidate input SHA-256: `a388c6ec26446adb084794d7249be3fff64ccd9e1506bfd6c5d5826796c321ff`.
- Staged `rfpc.exe` SHA-256: `7778e5d931e67e4599c78eedfe89e9041f5ff010f4a8d8ee55ac8a2829f30068`. Relevant source files (`main.c`, `main_drive.c`, `main_autotest.c`, `main_autotest_read.c`, `race.c`, `hud.c`) had no differences from the staged build commit. Build metadata identifies a dirty staged snapshot at `bca3cc7`; no implication of whole-tree equivalence is made.
- GTR2 `STEX.GTR` SHA-256: `3f53cbc1ba679aee657f2cef77cc0a551fec190bdab027dcba39e4ca15872b7d`.
- GTR2 `UIAssets.GTR` SHA-256: `0129e4ce1123992c54eb166d6f4a195c58a6edc8381a9faad61f875e29482c47`.
- Host renderer inventory: NVIDIA GeForce GTX 1060 6GB, driver 580.196.11; Vulkan also enumerates llvmpipe. Since no game ran, actual game renderer is **unknown**.
- No pre-existing runtime lock or game process was found; X display `:99` responded.
- Scratch review found `${TMPDIR:-/tmp}/open-gtr2` at 32.7 GiB, above the 32 GiB soft review threshold, and the shared scratch mount at 87% used with 7.9 GiB free. No safely removable owned evidence was identified. The 150 MiB anticipated run allowance plus the configured 512 MiB free-space floor passed `open_gtr2_check_free`; the resource guard was not the reason for stopping.

## Source-backed scheduling blocker

The proposed shot schedule was not safely race-only. `game/main_drive.c:94–102` owns a function-static `next` shot index, so a trigger consumed in an earlier session would not be reset for the Race. `game/main_autotest_read.c:889–891` parses `sesmins=0.5`, and `game/race.c:446–449, 491` applies that as 30 seconds to each non-Race session. Critically, `game/race_internal.h:135` sets `GREEN_DELAY` to 30 seconds and `game/race_session.c:1016–1017` ends a timed non-Race session at `GREEN_DELAY + s->seconds`. Therefore a Practice/Qualifying/Warmup session can reach clock 60 seconds, exceeding the first scheduled shot at 40 seconds. `race.c:1041–1048, 1061–1062` confirms the session-end formula and that `race_clock()` exposes the session clock. The journey route can include multiple such sessions; this is enough to invalidate the assumption without guessing which one the saved weekend selects.

This conflicts with the intended state/image join: prior T19 evidence places service/leaving/none around race-clock 42–60 seconds, precisely where the candidate schedule might instead be consumed before Race. Any resulting screenshots would not establish the intended pit HUD states, so this route was not launched.

## Reconsideration condition

Reopen only with a source- and input-backed way to make the finite screenshot schedule start in the Race: for example, a fresh private route proven to start directly in a Race while still arming `pittest`, or an explicitly reviewed source change that scopes/reset the shot index to the intended Race session (with a separate test/verification plan). Do not reuse this candidate schedule as race evidence or infer state from expected wall-clock timing. A future capture must join every screenshot to adjacent `pittest` state logs and actual `shotat:` timestamps; ambiguous joins remain gaps.

## Evidence disposition

- This is a **preflight negative**, not a runtime failure and not a HUD defect.
- No original GTR2 run, HUD code change, broad suite, package, or push occurred.
- Private candidate input and preflight hash note: `../open-gtr2-evidence/ao5/pit_hud_fresh_route_20261229/` (manifest included).
- Parent planner owns mission/ledger and queue disposition.
