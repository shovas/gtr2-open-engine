# Garage setup filename identity — 2026-12-31

`files_scan` previously checked the stem length but stored the entire `.svm` filename in a 96-byte slot. Total lengths 96–99 could be clipped to a different prefix used for preview or selection. It now skips any filename that cannot fit in full; total length 95 including extension remains supported and 96 or more is unsupported.

`python3 tests/test_garage_filename_fit.py` passes with production scan, picked-path and drop-delete bodies and fake storage: lengths 95/96/99/100, a truncated-prefix decoy not previewed, a following valid uppercase-extension entry, sorting, relevant-only and deletion of the valid entry. The worker reports the old source fails its decoy/boundary assertion. The garage delete, drop and save fixtures pass. UI load/delete handlers were source-traced through picked-path but not executed by this fixture. Folder identity, physical path resolution, races and live runtime remain outside its scope.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; `dist/rfpc/rfpc.exe` SHA-256 `07c875400da0c3b8f15cd8bc0c4d4d6837c651b474f034a0be7d12cf43458de1`. No game, Wine or network run occurred.
