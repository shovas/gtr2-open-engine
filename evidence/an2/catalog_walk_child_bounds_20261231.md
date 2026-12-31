# Catalog walker child-path bounds — 2026-12-31

The shared vehicle/track catalog walker formerly formatted child paths into `PATH_CAP` without checking truncation before recursion or visitor calls. It now skips unrepresentable complete child paths; name sorting, copied listing data and stamp handling are otherwise unchanged.

`python3 tests/test_catalog_walk_bounds.py` passes with the production walker and fake listing buffers reused across recursion. It covers exact 511-byte child paths, rejected 512-byte file and directory paths, later valid siblings, sorted traversal and copied names/stamps. The prior source fails the expected list/visit counts. `python3 tests/test_resolve_from_truncation.py` also passes. Synthetic listing fakes do not establish scan completeness, physical identity, no-follow or runtime behavior.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; `dist/rfpc/rfpc.exe` SHA-256 `582b956feb6995e8833a546e9ac3b517dc39a0584e96da4ce92a9a4591c4fb70`. No game, Wine or network run occurred.
