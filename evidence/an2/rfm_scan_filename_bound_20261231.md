# rFm filename bound — 2026-12-31

The rFm scanner copied filenames into 64-byte file and stem fields, then indexed stem using the original filename length. It now skips `.rfm` filenames of 64 bytes or more before allocating or reading a record, preventing truncated file identities and the out-of-bounds stem index. Such long filenames remain unsupported; the limit is applied to files, not directory names.

`python3 tests/test_rfm_scan_filename_bound.py` passes with extracted production scanner/comparator and fake storage for 63/64/67/68/255-byte filenames, shared-prefix long names, ordinary files, read failure, sorting, and valid children in 64- and 255-byte directories. A separate bounds-sanitized trap-only isolated 68-byte case passes with the fix and the worker reports it traps on the pre-change source. No visible corruption or live failure was established; fake listings do not establish corpus coverage, actual file identity or runtime behavior.

The combined Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed with Card99aj present; `dist/rfpc/rfpc.exe` SHA-256 `3319bda84e0c6a0d0d7bf791879885bb8724177d364ddb45deb6903d9059788c`. No game, Wine or network run occurred.
