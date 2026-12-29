# AM3 weather-file runtime trace attempt (2026-12-29)

## Result

**Bounded negative / stop condition reached.** One original-GTR2 launch under the
existing writable test copy reached the OCR-confirmed main menu. The observed
Race Weekend row became highlighted, but the single preplanned click / Return /
click sequence did not advance from the main menu. Per the card's stop rule, no
second route or alternate input cycle was attempted.

The path-filtered trace has **zero `weather.txt` path events** during this
launch/menu interval. This is not evidence that a Race Weekend session skips
the weather file: no session transition occurred. No result metadata was
produced, and `telemread.exe` was not started. Therefore the run does not map
`FRACE Weather=0` to the binary's internal selector and does not identify a
session weather reader.

## Method and bounded checks

- Date/time: 2026-12-29, local launch at 00:44; the verified main menu was
  reported at 00:44:58. The launch was stopped at 00:47:38 after the menu route
  failed. The tool-side Wine child ended with `rc=143` after cleanup; this is
  not classified as a game crash.
- Started exactly one original game launch through
  `scripts/runtime_with_lock.sh` and `scripts/original_gtr2_launch.sh
  --timeout 1020 --wait-exit`. The process-name guard passed and the runtime
  lock was initially clear. The test copy already had DXVK beside the game,
  windowed `Config.ini` values, writable UserData, and an existing Minidump
  directory. No PLR or weather input was edited by the harness.
- Before launch, `strace -P` was checked with a synthetic file: the preserved
  canary trace shows `openat`, a positive `read(...)=7` on an fd annotated with
  the canonical path, a subsequent EOF, and close. The actual trace used
  `-f -ttt -yy -s 0` and `-P` filters for the install
  `UserData/Log/weather.txt` and the Wine Documents GTR2 weather-log candidate.
  It selected `open/openat`, `read/pread64`, `mmap`, `write/pwrite64`, close,
  and rename calls. Raw trace stayed directly under the external evidence
  directory, not scratch.
- **Reproduction detail:** the exact original shell argv was not saved in the
  raw bundle, so the following is a normalized command template, not a claim
  that every wrapper argument is byte-for-byte historical. It records the
  observed trace options, syscall set, launch script and the two canonical
  filter targets. `<wine-user>` is a placeholder, not an account name.

  ```sh
  bundle='../open-gtr2-evidence/am3_fuel_weather_read_trace_20261229'
  install_weather="${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/UserData/Log/weather.txt"
  documents_weather="${TMPDIR:-/tmp}/open-gtr2/wineprefix-gtr2/drive_c/users/<wine-user>/Documents/GTR2/UserData/Log/weather.txt"
  strace -f -ttt -yy -s 0 \
    -e trace=open,openat,read,pread64,mmap,write,pwrite64,close,rename \
    -P "$install_weather" -P "$documents_weather" \
    -o "$bundle/weather.trace" \
    scripts/original_gtr2_launch.sh --timeout 1020 --wait-exit
  ```

  In the run, that launch was held by `scripts/runtime_with_lock.sh`; the
  relevant wrapper call shape is `scripts/runtime_with_lock.sh OWNER PURPOSE
  -- <trace command above>`. The wrapper owner/purpose values and resolved
  Wine user were not preserved as command-line evidence. The actual target
  meanings were the writable-copy install log and the matching GTR2 Documents
  log, not arbitrary files with the same basename.
- The initial screenshot text contains `SINGLE PLAYER` and `RACE WEEKEND`.
  After moving/clicking the Race Weekend row, pressing Return, and clicking the
  row once more, the later screenshot still shows the main menu with Race
  Weekend highlighted. That is the exact observed navigation boundary.
- No candidate weather path appeared in the 49,931-byte, 618-line filtered
  trace. The trace filter was proven to retain fd-based reads in the canary;
  however, the application never entered a session where the planned reader
  would be exercised.

## State integrity and evidence

Before/after SHA-256 values matched for the writable test copy's `Config.ini`,
`UserData/Shovas/Shovas.PLR`, and `UserData/Log/weather.txt`:

| File | SHA-256 |
|---|---|
| `Config.ini` | `2015419efb73f41e323e62739678b50de1826dcae518479aba305b9041844494` |
| `Shovas.PLR` | `7d89f6da805b0b602c605a79db15d0af1c7cd2cb9448edd44aee5d9ab30fae2a` |
| install `weather.txt` | `914ee19a3b7f6045dab307e52709580e5ba330b70554e9385d6b12a96538f4a9` |

The pre/post saved `FRACE Weather` value was `0`; it is a PLR setting, not
session result metadata. No live temperature sample exists. After cleanup,
the runtime lock was clear and no `GTR2.exe` process remained.

Raw evidence and checksum manifest:
`../open-gtr2-evidence/am3_fuel_weather_read_trace_20261229/` (`SHA256SUMS`).
The bundle includes the filtered trace, `strace` path-filter canary, before
snapshots, launcher output, main-menu screenshots/OCR, and pre/post state.

## Blocker and reconsideration condition

The remaining prerequisite is a **materially different, independently
evidenced way to enter an original Race Weekend session while the path-filtered
trace is attached**, without changing PLR/weather contents. Do not repeat this
click/Return/click sequence or infer a no-read result from this menu-only
trace. Reopen the runtime discriminator only when such a route is available;
then make one session attempt and pair any file read with the first live
ambient/track sample. Do not run a fuel differential or seed weather as a
substitute.
