# Garage folder identity consumers — 2026-12-31

A saturated 95-byte folder slot may be a truncated longer directory name. Following the Card99at save-path guard, preview scanning, picked-path consumers, copy targets and set-default now also reject such slots. Saturated scanning clears a previous file selection. This conservative rule rejects genuine exactly 95-byte names as well as possible prefixes; 94-byte controls remain accepted.

`python3 tests/test_garage_folder_identity.py` passes with production scan, picked-path, load/delete/copy/default bodies and fake file/GAL operations: no list/preview/read/remove/copy/default mutation for ambiguous source or target, normal 94-byte controls and valid→saturated→valid selection reset. The worker reports the baseline fails the saturated scan assertion. Independent review caught the initially missing selection reset, which was corrected and retested. Filename, delete, drop, save and received-setup fixtures also pass. Earlier `settings_folders` truncation to a shorter value, unchecked directory joins, physical identity, no-follow, races and live UI remain outside this result.

The Windows-target release build `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; `dist/rfpc/rfpc.exe` SHA-256 `68e0a84e044d720a76ec6b3d8b79cc8972d3ab1bcbd82a6a8efee2c6a6b8d95e`. No game, Wine or network run occurred.
