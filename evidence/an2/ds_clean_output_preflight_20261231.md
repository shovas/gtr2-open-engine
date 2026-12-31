# Driving School clean-output preflight (Card 71)

Status: **offline preflight passed; no game was launched.** This validates collision/fail-closed handling and retains focus-normalization regressions. It is not evidence of the Driving School journey or of player-visible behavior.

## Pins and scope

- Repository HEAD at preflight: `14a200817e61fb58892711f0e3d18b90c8b9b40c` (clean; no tracked or untracked changes at start).
- Executable/build/menu/profile/route pins and the exact post-build documentation/evidence allowlist are inherited unchanged from the reviewed Card 70 bundle. The bundle’s `pins.txt` is part of its private manifest.
- Scope was limited to constructing and testing a new private controller bundle, an offline output-collision census, screenshot failure attribution, and this evidence note. No source, executable, build, installed game data, runtime, or mission/ledger files were changed.
- Private bundle: `../open-gtr2-evidence/an2_ds_clean_output_20261231.mYggqR` (owner-only mode 0700, 1.2 MiB). It was constructed from an explicit static allowlist: `act.sh`, `run_port.sh`, `run_locked.sh`, `shot.sh`, `held_click.sh`, `focus_guard.sh`, `focus_id_check.py`, `offline_focus_preflight.py`, `pins.txt`, and the mock-only `offline_focus_cases/` fixtures/results. It does not contain any prior run’s root-level screenshots, game logs, process/window captures, or cleanup outputs. New offline outputs reside only in nested fixture directories.

## Runtime output inventory and guard

`runtime_output_inventory.tsv` enumerates 50 root destinations and their writer/write mode. It covers the four named screenshots and three crops, screenshot directory and `screens.txt`; the three focus guard raw/stderr/return/check groups; event and pre-Escape window-tree records; Xvfb/preflight/display/work path; copied profile and DrivingSchool state (including absent-state sentinels); autotest/readiness/PID/identity/stdout/game log; held-input events; OCR outputs; post-process record; cleanup, cleanup issue, stop reason, run hash manifest, and wrapper cleanup record. Modes include exclusive-create, append, truncate/overwrite, conditional create/copy, and cleanup-time output.

`run_locked.sh` now performs one census after verifying the private PREPARE manifest and before acquiring `runtime_with_lock`; it fails closed on any collision. It passes the affirmative census result to `run_port.sh`, which rejects a missing or non-clean token before starting Xvfb, Wine, or any input. This avoids a duplicate census and prevents the wrapper from creating a cleanup output after a failed preflight. An independently rerun census on the bundle root reported `clean: runtime output destinations absent count=50`.

The census also treats dangling symlinks as collisions. The offline test injected each of the 50 listed paths individually and observed rc=1 with the matching path/writer/mode; no fixture reached a game-start or input marker. A dangling symlink at a focus raw-output path was likewise rejected. A separate empty fixture was accepted without creating game/input markers.

## Screenshot and focus failure checks

All four controller screenshot call sites have stage-specific fail handling: terminal before focus/input; school monitor after Escape and before LEAVE TRACK; confirmation after LEAVE TRACK and before Yes; main menu after Yes. The controller EXIT fallback identifies the current stage on unexpected nonzero exits.

The offline forced terminal screenshot collision ran the actual `shot.sh` against a pre-existing fixture. It returned rc=2, retained the precise `terminal screenshot failed before focus or input` stop reason and cleanup record, and produced neither game-start nor input marker. No screenshot was overwritten.

The retained focus suite was rerun unchanged: decimal focus output `18874375` matches expected hex `0x1200007`; each of the three guards accepts that numeric-equivalent focus and rejects wrong, empty, multi-line, hexadecimal-output, nonnumeric, and whitespace output, as well as xdotool failure and malformed expected target. Rejected cases issue no simulated input. This remains an offline controller check, not proof that a live game window has that focus.

## Verification, resources, and limits

- `bash -n` passed for the modified `run_locked.sh` and `run_port.sh`.
- `offline_clean_output_preflight.py`: PASS (50 path injections, dangling symlink, clean fixture, forced screenshot error, and stage/order checks).
- `offline_focus_preflight.py`: PASS (three focus checkpoints and all retained negative cases).
- Private bundle size was 1.2 MiB; the shared scratch filesystem reported 7.1 GiB free at the resource readback. This task wrote no game/run data to scratch and did not acquire the runtime lock or start a display/game process.
- PREPARE file SHA-256 manifest was verified after generation: `fe5e9aedf6729b20dddaba9ac639a87d90fc7693a9d343bd14a9630bef0545b3` (292 entries). The manifest and raw bundle stay external to the repository.

## Acceptance and remaining boundary

Card 71’s offline acceptance is met: the fresh private bundle has an explicit inventory and prelaunch census; every listed collision and the dangling-symlink case fail before game/input; clean input is accepted; forced screenshot failure has precise stage attribution and cleanup; and focus checks remain passing. No game launch was authorized or performed in this card. Any runtime use still requires the coordinator’s separate review/GO and fresh resource, pin, renderer, lock, and display checks.
