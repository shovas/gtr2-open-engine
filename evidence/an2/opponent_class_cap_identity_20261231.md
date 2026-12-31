# Opponent class-cap identity — 2026-12-31

`draw_caps` formerly clipped GDB class names to 47 bytes, allowing a cap for a longer class to affect a different short prefix. It now copies complete names into caller-owned snapshots for the synchronous draw and frees them afterward. `OppCap.cls` is a borrowed pointer for that draw; changing it from an inline array changes the header's layout. Only rebuilt in-tree callers were checked; unknown external ABI compatibility is not established.

`python3 tests/test_opponent_cap_identity.py` passes using the actual season parser, extracted production cap/draw caller and actual opponent draw with fake I/O, catalog, talent and randomness. It covers long-vs-short prefix identity, ordinary caps, first-16/value ordering, deterministic draws, a GDB tree reload during a callback and snapshot cleanup. Related automatic-opponent, class-table and filter fixtures pass. The test does not establish real content, concurrent tree access, original parity or runtime behavior.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; `dist/rfpc/rfpc.exe` SHA-256 `fb7891b59641899884955ebb3eebe57e0d31a1a7bc5468e9923cc37caccc724f`. No game, Wine or network run occurred.
