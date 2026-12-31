# Original Time Trial list identity retry: raw argv padding stop (2026-12-30)

## One-shot scope and preparation

Card65 used one fresh guarded WineDbg launch of the writable GTR2 test copy under `scripts/runtime_with_lock.sh`; there was no retry. The PE SHA-256 was pinned to `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f` and repository HEAD to `d3083be96f8d9847f954a325b3b79b921cc080ea`. No original-install content was read or written. The new private bundle is `../open-gtr2-evidence/an2_timetrial_list_identity_retry_20261230.hoLxkl/` and contains complete private rollback bytes for 4,229 test-copy paths/3,999 files: 55 selected and 3,944 outside files, 6,394,034,521 bytes. The 4,014-entry PREPARE manifest SHA-256 is `bcf781545065b0427f5b4b4fe3c59ac312e3498f41e1bce27f3355f8ae7a826f`; it passed `sha256sum -c --quiet` before launch.

The predeclared raw `/proc/<pid>/cmdline` grammar allowed either one relative `GTR2.exe -trace=100` token or two relative `GTR2.exe` / `-trace=100` tokens, with at most 128 trailing ASCII spaces and a final NUL. Four positive and ten negative grammar cases, plus a harmless local `/proc` cwd/UID/inode fixture, passed offline. The controller also pinned the writable test-copy root and executable dev/inode, and required stable window PID/start-time/UID, strict process cwd identity, and no conflicting `GTR2.exe` map before any Time Trial input. These checks were deliberately fail closed because card63 had retained only rendered argv text, not NUL token boundaries.

## First failed guard and evidence limit

At 48.88 seconds the full backup/resource/renderer/display preflight passed; the controller staged only the writable-copy F550 PLR and `.gal` and started owned `:90`. WineDbg `info files` gave preferred `.text` `0x00401000`, runtime `.text` `0x003d1000`, delta `-0x00030000`. All eight planned list breakpoints were armed at 53.23 seconds, before any `TIME TRIALS` click.

At 55.91 seconds the fresh window process failed the raw-argv grammar. The private raw capture proves two initial NUL-separated fields, `GTR2.exe` and `-trace=100`, followed by 102 additional NUL padding bytes (122 bytes total; raw SHA-256 `14252dd11935febc1ab372940f279fb84d92bfcd31fda1c575acf4274a904746`). The grammar allowed a single trailing NUL but did not include bounded NUL padding, so this is a controller-grammar false negative. The private cwd link was captured as the writable test-copy directory string, but the guard stopped before cwd dev/inode comparison, mapped-image inspection, and the second PID/UID/window bracket. It therefore did **not** establish the full card64 game identity. The raw bytes and machine path remain only in the 0700 private bundle.

No Time Trial menu click, summary/monitor reviewer request, TIMETRIAL-tab click, selector screenshot, LOAD or DRIVE action occurred. All eight breakpoint hit counts are zero because the route stopped before its trigger; this does **not** show zero `.GTT` candidates, a null root, predicate rejection, or an empty-list cause. Do not reuse this spent bundle or repeat the same grammar unchanged. A later plan may predeclare and independently test a bounded two-field form with trailing NUL padding, while still rejecting extra nonempty arguments and requiring the fresh cwd/inode/PID/maps checks before input; this run did not test that later form.

## Cleanup and raw bundle

The controller signaled only its isolated WineDbg group; no game PID was assigned after the failed identity guard, and the game process/window exited before restoration. No broad process signal was used. It found three selected-root changes, zero outside changes, and preserved 57,046 bytes of changed output. Selected files were restored by 85.51 seconds, outside paths checked by 100.14 seconds, and exact direct-stat/no-atime readback verified all 4,229 paths and launcher outputs by 129.34 seconds. Owned Xvfb stopped; the wrapper returned code 1 and released its lock. A separate readback found no same-user GTR2 process, `:90` display, X lock or runtime lock. `RESTORE_VERDICT.json` reports `restored=true`, `paths_checked=4229`, `outside_changes_reverted=0`; no `RECOVERY_REQUIRED.json` was produced. The final `RUN_SHA256SUMS` SHA-256 is `0a9ddf6c14b2723db0f8656ddf293adf29fafec26e13d636511cb03b1c9aa3e7` and every listed file passed `sha256sum -c --quiet`.

The private bundle retains the raw argv and cwd-link captures, `addresses.json`, `gdb.transcript`, `events.txt`, `verdict.json`, `RESTORE_VERDICT.json`, output diff and complete backup/manifests. This is a safe pre-route identity-grammar stop, not a list-runtime result or a port compatibility finding.

## Sources

- Prior failed guard and restoration: [`gtr2_timetrial_list_runtime_readback_20261230.md`](gtr2_timetrial_list_runtime_readback_20261230.md).
- Reviewed identity design and its retained-data limit: [`gtr2_timetrial_relative_argv_identity_20261230.md`](gtr2_timetrial_relative_argv_identity_20261230.md).
- Private raw bundle named above; no proprietary bytes are tracked.
