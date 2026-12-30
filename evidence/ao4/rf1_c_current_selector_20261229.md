# RF1 Variable-on override selector on current executable — preregistration

Date: 2026-12-29. Status: planned before launch. Purpose: check that the current staged executable still gives the RF1 `weather=4` override precedence to Variable Weather, after the GTR2 Rainfall and later test-only pit-control changes. This is an RF1 selector regression, not a Race completion or original GTR2 rain-physics comparison.

## Prior evidence and exact input

The older C run in `rf1_weather_regression_20261229.md` logged `~Variable Weather = 1` and session-1/5 effective mode 6, with no generated weather file, on an earlier executable. The standalone D current-AO4 check used Variable off and `weather=6`; its controller had a post-marker cross-filesystem cleanup error. The staged executable is now SHA-256 `4234ac4643610bb2e05ae3652a13e6f48c99e7c2e05578383752f9d92eee81fe`. Reuse the retained C `profile.before.PLR` (SHA-256 `f5a5e876ec5d2e05170302813468d0525be9b148150646db0aa77d512a494d7e`) and exactly these private autotest lines: `track=Toban_Long`, `veh=form06_01.veh`, `race`, `drive`, `carlog`, `wseed=7`, `opt=Variable_Weather=1`, `weather=4`. The old C controller is pinned to an older executable and must not be run as-is.

## Ordered work and resource guards

1. Prepare a new private controller/bundle outside the repo from the corrected D route, repinning the executable, C fixture and marker. Review the exact argv, fixture byte hashes, process-group cleanup and output paths before launch. Reuse the existing RF1 test copy read-only as an input; no original-install writes.
2. Check runtime lock, renderer/display, Wine prefix, `scripts/check_limits.sh`, and `open_gtr2_check_free 268435456`. The current scratch state is 32.7 GiB, above its 32 GiB soft threshold, while the shared mount has 7.9 GiB free. Prior private C/D bundles were 82/77 MiB; plan <100 MiB new external evidence plus ≤256 MiB scratch headroom. Review capacity again immediately before launch and stop if the free-space guard fails; do not delete uncertain evidence.
3. Run one private RF1 instance under `scripts/runtime_with_lock.sh` for ≤60 s. Stop at the first `weather: session 1 ... Weather mode 6` line after a `~Variable Weather = 1` line. Check absence of a generated mode-4 weather file. Capture argv, exact input/exe hashes, raw log and file listing. Ensure process group, display and lock are gone. Hash the permanent external bundle and verify the manifest.

Acceptance: both selector markers and no generated file on this executable, or the first exact failed branch with inputs and cleanup evidence. Do not infer Race-session behavior or C/D equivalence across revisions; no build, physics edit, full suite, package, VERSION, original game or push. One launch only; stop on source/fixture mismatch, lock/display/free-space failure, missing first marker by 60 s, unexpected generated file, or cleanup failure. Coordinator owns mission/ledger review; runner owns only this evidence and new external raw bundle. Continue through the ordered steps autonomously, as far as prerequisites, authorization, resource limits, and evidence allow. If blocked, record the exact reason and move to another eligible engine task.

## Executed result (2026-12-29)

## Preparation and inputs

The retained C fixture was copied byte-for-byte from `../open-gtr2-evidence/ao4_rf1_weather_regression_cd_20261229/C/profile.before.PLR`: SHA-256 `f5a5e876ec5d2e05170302813468d0525be9b148150646db0aa77d512a494d7e`, with `QUICK Weather=2`. Its `autotest.txt` SHA-256 `2e0cfa5f9d51d31b9a06ff19c4a9a3ad615c8f59a39f8c776810072b94c2c343` contains Toban_Long, form06_01.veh, `race drive carlog`, `wseed=7`, `opt=Variable_Weather=1`, and `weather=4`. The staged `dist/rfpc/rfpc.exe` was pinned at SHA-256 `4234ac4643610bb2e05ae3652a13e6f48c99e7c2e05578383752f9d92eee81fe`. This differs from the prior D and original C executable revisions, so no matched cross-revision C/D claim follows.

The fresh controller in `../open-gtr2-evidence/ao4_rf1_weather_c_current_prepared_20261229/` adapted the retained D controller for case C. Its source SHA-256 is `1bb02712d56501c6c1a79555da947f47002e2c272f97545dbe31faa8c1dd74c4`. The controller pins executable and fixture, requires the named runtime lock, `check_limits.sh --mode quick`, a 256 MiB free-space guard, available `:99`, empty RF1 window tree, existing Wine prefix/root, and no seeded weather file. It copies RF1 UserData and shader cache into a secure private scratch directory, captures argv/log/PLR/outputs, and stops the exact child process group at the first session-1 marker or 60 seconds. PREP manifest SHA-256 `09bdf135e6b4339415a13b91481a498a16a91a320c8d00e6a3943d2c8f8e6a37` passed before the launch. Coordinator reviewed and authorized this exact command:

```sh
scripts/runtime_with_lock.sh route_reassessment ao4-rf1-c-selector -- python3 -u ../open-gtr2-evidence/ao4_rf1_weather_c_current_prepared_20261229/runner.py
```

The recorded game argv uses Wine `rfpc.exe --root <RF1Vanilla> --run <private scratch run> --loglevel 2`, cwd `dist/rfpc`, `DISPLAY=:99` and the existing project Wine prefix; exact resolved paths are in external `argv.json`. No original install path was a write destination.

## Observation and limits

The one run exited the wrapper with code 0 after 18.2 seconds. Its log contains `opt: ~Variable Weather = 1 for this run` at line 62 and `weather: session 1 seed 0x00000007 ... Weather mode 6, start 10:00, scale 1.00` at line 237. The controller then terminated the child with SIGTERM (`process_rc=-15`) as planned. It found no `weather.txt` under the private run. The result JSON reports `selection_verdict=true`; this is supported by the raw log and no-file check. No Race marker was required or observed before the stop. The port wrote only `Player Livery="GRN_08.dds"` to its private output PLR; the original fixture stayed unchanged.

The top-level `SHA256SUMS` verifies all 13 listed payload files (manifest SHA-256 `17c7de9e27fe8ff26f4b95a4c405cb00e977396f4a887bd18dc378b726ef2f9e`); `PRIVATE_WORK.SHA256SUMS` verifies all 460 retained private files when checked from `private_work/` (manifest SHA-256 `fa73c5d7aae6333e5475bcc356e5da2c2ff7b1c64fb606d94b898910f50c29f5`). The bundle is 84,484,610 bytes, below its 100 MiB plan. The private scratch source was removed after retention. No RF1 game process/window or runtime lock remained. This is a **passed narrow current-build selector and override-preservation check**, leaving Race-specific C/D matrix and original rain-intensity parity unverified.
