# Vehicle reference name bounds — 2026-12-31

`veh_ref_find` formerly clipped its reference into 160 bytes and could omit a required extension that exactly fit. It now rejects names or name-plus-extension that cannot fit before resolving, and accepts an exact 159-byte payload plus NUL. Existing dotted-name and parent traversal rules are retained. The new overflow path clears nonzero-capacity output like a normal miss; the pre-existing invalid/empty-input early return remains unchanged.

`python3 tests/test_veh_reference_name_bounds.py` passes with production lookup body and fake resolver/stat seams for 159/160-byte names, exact/overflow extension, dotted boundary, prefix decoy, cached/stat results, parent fallback, aliases and zero capacity. The worker reports the old source fails the overflow/no-resolution assertion. Resolver and case-insensitive lookup regressions also pass. Vehicle-directory truncation, physical identity, missing-versus-error classification, live content and runtime remain outside scope.

The combined Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed with Card99ay present; `dist/rfpc/rfpc.exe` SHA-256 `51c998d22d231ce58f40c23429fc30c526768fce2c82b210f7fd10d4c0170fcc`. No game, Wine or network run occurred.
