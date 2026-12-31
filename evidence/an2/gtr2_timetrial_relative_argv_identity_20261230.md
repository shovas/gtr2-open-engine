# Time Trial relative-argv identity repair (2026-12-30)

## Scope and conclusion

Offline controller-design result for mission card64. I inspected retained card63 process/argv records, its private runner, and the documented successful WineDbg GDB-proxy precedent. I used only a harmless local `/proc` fixture and synthetic records. No GTR2/debugger launch, install mutation, build, or engine edit occurred.

Do not drop the card63 path guard or require an absolute argv. Retained game argv is the relative token sequence `GTR2.exe -trace=100`, but card63 captured neither the game process cwd nor mapped-image path. Accept that argv only when the exact fresh GTR2 window PID is bracketed by stable process start-time and UID reads and `/proc/<pid>/cwd` resolves to the pinned writable test-copy root, matching canonical path and device/inode. If `/proc/<pid>/maps` exposes a GTR2.exe mapping, require its resolved path and device/inode to match the pinned test-copy executable; conflicting or deleted mapping is a hard reject. If no matching mapping is exposed, record `unobserved`; do not claim image-map proof. Relative argv, title, or basename alone never passes.

## Evidence inspected

- Tracked card63 result: `evidence/an2/gtr2_timetrial_list_runtime_readback_20261230.md`.
- Retained card63 private records/controller: `../open-gtr2-evidence/an2_timetrial_list_runtime_readback_20261230.hDKlVj/{argv.json,pre_stop_process.json,PREPARE.json,runner.py}`.
- Prior successful WineDbg precedent: `knowledge/topics/gtr2-binary-reverse.md`, “WineDbg GDB-proxy canary” and “WineDbg GTR2 window-procedure mouse-message trace”; runtime ownership policy: `docs/AGENT_EXECUTION_DISCIPLINE.md` §13.

Card63 `pre_stop_process.json` records the game `comm=GTR2.exe`, same-user UID, PID/start-time token, and relative argv `GTR2.exe -trace=100`. Its separate controller `argv.json` gives the controller cwd as the writable test-copy root; that is **not** the game process cwd. The game record has no cwd/maps field. Its runner `wait_menu_debug()` found the window PID and checked start token, proc owner and comm, then falsely rejected argv for lacking a directory token. This is a harness false-negative, not evidence about the list. The debugger and game records had distinct session/group identity, and the game PPid was not the debugger. Do not infer debugger ancestry from PPid/PGID/SID or use it as the sole ownership proof.

## Concrete predicate and controller change

Replace `wait_menu_debug()`'s `if 'GTR2Steam' not in game_cmdline` test with one helper, e.g. `verify_window_game_identity(wid, expected_root, prepare_pins)`. Call it immediately after finding the GTR2 X window and before focus changes or any TIME TRIALS input.

1. Get the window PID and require a positive PID owned by the run's owned display. Read `/proc/<pid>/stat` start-time, `/proc/<pid>/status` UID tuple, `comm`, and NUL-separated `cmdline`. Require `comm` exactly `GTR2.exe` and argv exactly `['GTR2.exe','-trace=100']`; do not substring-match.
2. Strictly resolve `/proc/<pid>/cwd`. Require the canonical path to equal the root pinned by PREPARE and `(st_dev, st_ino)` to equal the test-copy root identity captured/pinned by the controller. PREPARE should pin root and `GTR2.exe` dev/inode in addition to its existing content hash. Fail on unreadable/deleted cwd, mismatch, changed root identity, or ambiguity. Never read original-install content.
3. If readable `/proc/<pid>/maps` contains a GTR2.exe file mapping, decode maps path escaping, reject `(deleted)` or unresolved entries, and require every matching mapping to resolve to the pinned test-copy executable with matching device/inode. A conflict is a hard reject. If no matching mapping is exposed, record `unobserved`; distinguish maps read error from no match.
4. Bracket the snapshot with second start-time and UID reads and a second window-PID read for the same existing window. Require PID, token, UID tuple and window PID unchanged. This catches reuse/races. Save a sanitized private identity result and reasons, not raw machine paths/process transcripts in tracked evidence.

**Pass:** window PID equals process PID; start-time/UID bracket stable; exact relative argv; cwd path and root dev/inode match; no conflicting map evidence. A matching map corroborates; unavailable mapping remains unknown. This is a bounded same-user launch identity, not general protection against a malicious same-UID process. Also, cwd is current, not historical exec cwd. If a future observation shows GTR2 changes cwd before the guard, stop and require stronger mapped-image or debugger-target-PID evidence rather than silently accepting cwd.

## Early/cleanup guards

Run the predicate immediately when the window is discovered, before the first UI action. Failure means no click and no list inference. Recheck PID/start-time/UID/comm/argv/cwd and optional-map identity immediately before signaling at cleanup. Retain card63's reviewed exact Wine timeout/game cleanup chain; do not guess a debugger parent/group, use `pkill`, or broaden to same-name processes. If identity or cleanup ownership becomes ambiguous, do not signal; preserve rollback, write the durable `RECOVERY_REQUIRED` marker and permit no later launch pending recovery. Keep all other card63 reviewer, lock, process/display, renderer, resource, full-backup, output cap, restore and one-launch/no-retry gates unchanged. Card64 itself authorizes no runtime retry.

## Offline checks

An ephemeral Python check launched only a harmless `sleep` process with a temporary fixture cwd. The observed `/proc` cwd strictly resolved to that root; start-time was unchanged around the read and cwd device/inode matched the fixture root. A synthetic-record predicate matrix used the retained relative argv shape: correct pinned cwd passed; matching optional map passed; wrong cwd, window/PID mismatch, changed start-time, wrong UID, absolute/changed argv and mismatching map path/inode each rejected. All eight assertions passed. This validates parser/rule mechanics only; it does not supply missing live GTR2 cwd/map values.

## Next-run discriminator and stop

Before menu action, private capture must show stable PID/start-time/UID bracket, exact relative argv, cwd canonical path and dev/inode matching pinned test-copy root, and a classified maps result (matching mapping, no exposed mapping, or read error). Any PID/window race, UID/comm/argv mismatch, cwd unavailable/mismatch, conflicting map, or inability to pin root/executable identity is a pre-route stop. Zero later breakpoints after this stop cannot be interpreted as zero candidates. Keep the existing one-launch/no-retry and full rollback contract. If live cwd is not captured, card64 remains incomplete; controller cwd from card63 is not a substitute.
