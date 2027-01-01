# Driving School reported write failures, 2026-12-31

`ds_prog_save` now records formatting/stream and flush errors, closes the opened output stream once, and does not rename or newly remove the fixed temporary pathname after a reported write or flush error, including when close also fails. Legacy close-only and rename-failure cleanup, loading, grade logic and identical-result no-retry are unchanged.

`python3 tests/test_ds_progress_failure_model.py` passes against production bodies using GNU libc cookie streams and in-memory controlled I/O. It checks write/flush/close combinations, exactly one output close, rename/remove counts, old target bytes, output-open failure, rename and close-only failures, equal-result no-retry, grade/time controls and a forked synthetic reread. Injected read-open and midstream read failure still demonstrate incomplete-snapshot publication when output succeeds. Independent diff and fixture review found no blocking issue. These are controlled host outcomes, not PC/Wine file-system measurements or durable restart tests.

`./scripts/check_limits.sh` and `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; the latter built the Windows x64 target. No Wine, game, original runtime or network run was performed.

This is not generally safe persistence: failed or partial reads, malformed or capped input, the shared legacy file's unknown ownership, fixed temp pathname races, lack of retry, and crash durability remain unresolved. Opening the fixed temp can still truncate an existing pathname; an output failure can leave a partial temp. The broader Card99br remains blocked.
