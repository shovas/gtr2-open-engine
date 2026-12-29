# AO5 direct-Race pit HUD capture — preregistration, 2026-12-29

## Scope and evidence status

This is a new port-only test route, distinct from the previous player-facing `journey` route. It is intended only to expose the port's HUD during a source-driven player pit lifecycle; it does not test original GTR2 behavior or player-menu parity. No HUD source change is planned. This preregistration precedes the single authorized run; results are to be appended below from the run log and watcher manifest.

## Exact private route and reasons

The exact `autotest.txt` bytes are preserved in `../open-gtr2-evidence/ao5/pit_hud_direct_race_20261229/input_autotest.txt` and hashed there. The content is:

```text
track=4Imol
veh=03064_NGT_PORSCHE_GT3.car
opponents=0
race
drive
pittest
```

`opponents=0` intentionally isolates the player's pit HUD and avoids unrelated AI traffic; the pittest is player-specific and does not need other cars. `race` selects a Race session directly, `drive` starts the player drive, and `pittest` arms the test. The retained journey route's pre-Race 60 s sessions and 240 s timeout are avoided; no `journey`, `forcepit`, or `shotat` is included.

## Source contract

- `game/main_autotest_read.c:69–75, 108–112` parses the literal `race`, `drive`, and `pittest` tokens into `g_auto.race`, `g_auto.drive`, and `g_auto.pittest`.
- `game/main.c:1772–1789` advances the loaded weekend to the Race when `g_auto.race` is set and calls `race_start_drive()` when `g_auto.drive` is set; `main.c:1824` sets test stage 2 after load.
- `game/main_autotest.c:444–496` gates the pittest on active stage 2, Race, and green; it holds the brake and runs the player pitstop path, logging state lines through `race_test_pit_line()`.
- `game/race_pits.c:729–740` emits `pittest t=... state=none|requested|approach|service|leaving ...`; `game/race.c:1448–49` maps requested/approach/service/leaving to HUD states 1/2/3/4; `game/hud.c:2233–44` draws PITMENU for states ≥2 and PITBOARD for state 1.
- `game/main.c:102–141` writes each non-held log line and closes the append file; this supports the external watcher consuming complete newline-delimited records.

## Capture and stop plan

Reuse the externally stored, previously parser-replayed watcher. It will start before the game, refuse a stale log/output path, and capture on the first `approach` (pre-service), `service`, `leaving`, and first `none` after leaving line. At most four full-screen PNGs will be produced, within the card's ≤7 limit. Each record preserves the exact source line, line-seen wall timestamp, capture start/end, capture latency, and screenshot SHA-256. Do not infer state from clock alone. Stop at the first watcher failure, ambiguous state sequence, missing Race/green/pittest trigger, or 240 s wall cap.

Acceptance is a reached Race plus state-log-aligned frames for player service, leaving, and subsequent none, with independent visual review of PITMENU presence/exit. If the direct route fails, record its first missing transition and do not try a second variant this turn. Retained original-parity caveat remains: this is port-only state/capture evidence.

## Preflight snapshot

- Executable SHA-256: `7778e5d931e67e4599c78eedfe89e9041f5ff010f4a8d8ee55ac8a2829f30068`.
- Private PLR is a copied default with only `Allow HUD in cockpit` changed from 0 to 1; private-copy SHA-256 `619124795d8cc4d8bc460d04b6d2012b39d417861e079f327e9ad17b694f7fc1` (source profile hash `32909bc1c0100734ee9d99499e576d71b07a0e4611d0ee0316b16371bc28cb64`). HUD remains 1 and Minimal HUD remains 1.
- Relevant staged source files match the staged build commit; the binary is not claimed to represent all current HEAD.
- `STEX.GTR` SHA-256: `3f53cbc1ba679aee657f2cef77cc0a551fec190bdab027dcba39e4ca15872b7d`; `UIAssets.GTR` SHA-256: `0129e4ce1123992c54eb166d6f4a195c58a6edc8381a9faad61f875e29482c47`.
- Actual game renderer from this run's log: NVIDIA GeForce GTX 1060, discrete Vulkan 1.4.312, driver 580.196.11.
- `:99` responsive; no runtime lock or `rfpc.exe`; private run log and external capture directory fresh. `open_gtr2_check_free` for the ≤200 MiB output budget passed. The scratch root remains 32.7 GiB against the 32 GiB soft review threshold; no safely deletable owned evidence was identified. Shared scratch mount was 87% used with 7.9 GiB free.
- No original GTR2 run, broader suite, HUD code edit, package, VERSION change or push.

## Run result

The one launch started with a fresh log and watcher before the game; the runtime lock was acquired. It ended with `runtime_rc=124` at the 240 s cap. The direct path reached Race and the player pit test: the game log has 14 `service` samples from clock 36.7 through 49.7 s, then 106 `leaving` samples from 50.7 through 155.6 s. There are no `none`, `requested`, or `approach` `pittest` samples in this run. The capture watcher obtained one frame for service and one for leaving; their event JSON records bind the image to the exact source line and timestamps. No image exists for state none, and the stop criterion prevents a second variant.

Independent visual review of the two captured frames confirms the native PITMENU sheet is visible in both. The service frame contains the `PIT 3` label; the leaving frame contains `PIT 4`. Capture completion latency from line observation was 1.373 s for service and 1.454 s for leaving, both within the expected phase windows. This resolves PITMENU visibility for these two logged states in the port; the exit-to-none behavior remains unverified. It does not establish parity against original GTR2.

`runtime_rc=124` is the run timeout, not a crash. The watcher was stopped by the wrapper after the game timeout (`watcher_rc=143`), and its runtime lock, game process, and watcher were cleaned. No game capture was made after the capped run ended. Raw input, PLR, build metadata, game log, launcher stdout, watcher, event records, images and SHA-256 manifest are retained under `../open-gtr2-evidence/ao5/pit_hud_direct_race_20261229/`. Parent planner owns mission and ledger updates.
