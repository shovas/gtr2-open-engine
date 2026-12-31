# Garage preview path bounds — 2026-12-31

`files_scan` formerly used an unchecked 400-byte intermediate directory and unchecked preview joins. It now validates the complete Settings/folder path before listing, checks each preview path before including it, and clears the file selection on invalid scan. This does not change folder creation, translation, VFS identity or race handling.

`python3 tests/test_garage_preview_bounds.py` passes with production scan body and fake filesystem seams for 399/400 and 511/512-byte boundaries, recorded directory/file paths, empty/missing controls, 94-byte folder and uninterrupted valid→invalid→valid selection. The worker reports the old source fails the truncated-directory assertion. Garage folder and filename fixtures also pass. The fakes record paths rather than simulating real OS decoy contents; live UI and physical identity remain unverified.

The combined Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed with Card99az present; `dist/rfpc/rfpc.exe` SHA-256 `51c998d22d231ce58f40c23429fc30c526768fce2c82b210f7fd10d4c0170fcc`. No game, Wine or network run occurred.
