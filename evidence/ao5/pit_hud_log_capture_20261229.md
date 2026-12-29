# AO5 pit HUD log-triggered capture — 2026-12-29

## Result

**The one authorized port run stopped at the 240-second cap before reaching the Race.** The watcher captured no game frames; no player `pittest` state lines were emitted, so this run provides no state-3/state-4/none HUD outcome. It is a route-duration/preflight failure, not a HUD defect or a successful visual check. No second game launch was made.

## Preflight and watcher

The candidate was a fresh private journey route derived from the retained Imola/Porsche test baseline. Its exact bytes were copied into the external raw bundle; SHA-256 is `9f1f54be61fd1f1e76ee57512acdfa38c1c219d5ea9e531f63eb02a5dac0648d`. It included `journey`, the parser-recognized `forcepit`, `sesmins=0.5`, one race lap, six opponents and `carlog`; it deliberately had no `shotat` schedule. The copied PLR changed only `Allow HUD in cockpit` from 0 to 1 (private-copy SHA-256 `619124795d8cc4d8bc460d04b6d2012b39d417861e079f327e9ad17b694f7fc1`). The run folder and capture output path were fresh, and the watcher startup marker was observed before the launcher ran.

Offline parser replay of retained `${TMPDIR:-/tmp}/open-gtr2/evidence/journey/t15e_playerpit/log.txt` found 117 `approach` and 3 `none` lines, with no retained `service` or `leaving` lines. The watcher also accepted a format-shaped service → leaving → none sample; these synthetic lines validate parsing only and are not project runtime evidence. The missing retained service/leaving samples remain explicit.

`game/main.c:102–141` writes each non-held log line with a newline and closes the append file, so a polling tail can observe complete records promptly. A single preflight capture using ImageMagick `import -window root -silent` on the responsive `:99` display completed in 158.3 ms. The 295-byte PNG is a blank pre-run X root sample, not a game screenshot; its SHA-256 is recorded in the external manifest.

Preflight recorded the staged executable hash `7778e5d931e67e4599c78eedfe89e9041f5ff010f4a8d8ee55ac8a2829f30068`; the relevant source files matched the staged build. The actual game log selected NVIDIA GeForce GTX 1060, Vulkan 1.4.312, driver 580.196.11. `STEX.GTR` and `UIAssets.GTR` hashes matched the prior registered GTR2 inputs (`3f53cbc1ba679aee657f2cef77cc0a551fec190bdab027dcba39e4ca15872b7d` and `0129e4ce1123992c54eb166d6f4a195c58a6edc8381a9faad61f875e29482c47`). Scratch was reviewed at 32.7 GiB against the 32 GiB soft threshold; no safe owned deletion was found. Shared scratch had 7.9 GiB free at 87% used. The 200 MiB capture budget plus the 512 MiB floor passed the free-space guard. No pre-existing runtime lock or `rfpc.exe` process existed.

## One-run outcome

The launch used the shared runtime lock, `DISPLAY=:99`, the existing Wine prefix, the staged `rfpc.exe`, and a 240 s `timeout`. The process returned timeout status 124. The journey log confirms only these session starts before stop:

```text
journey: driving session kind 1
journey: session 1 -> 2
journey: driving session kind 2
journey: session 2 -> 5
journey: driving session kind 5
```

There was no `journey: ... kind 7`, no `journey: the race's pit tests armed`, and zero `pittest t=...` lines. Consequently the watcher correctly had no state event to capture. The shell stopped the still-waiting watcher after the capped game timeout (watcher status 143); this is cleanup, not evidence that the capture command itself failed. The wrapper confirmed no runtime lock or `rfpc.exe` remained. Raw app log, stdout, watcher transcript, exact input, watcher source, build metadata and the preflight X root sample are retained under `../open-gtr2-evidence/ao5/pit_hud_log_capture_20261229/` with a SHA-256 manifest.

## Interpretation and next condition

This confirms the log-triggered mechanism was never exercised on a Race state. The source-owned `forcepit` arming occurs only when the journey reaches session kind 7; absence of pittest lines is consistent with the route not reaching that branch. Do not infer PITMENU visibility or service behavior from the sample image, host renderer inventory, synthetic parser lines, or earlier session states.

Reconsider only with a newly preregistered session route that demonstrably reaches Race within the 240 s cap (e.g. a bounded shortened-session input, after verifying its race-weekend semantics) or a separately justified/authorized larger cap. Preserve the one-run result and do not repeat the unchanged input/cap. No original GTR2 run, HUD source change, broad suite, package, VERSION change or push occurred. Parent planner owns mission/ledger updates.
