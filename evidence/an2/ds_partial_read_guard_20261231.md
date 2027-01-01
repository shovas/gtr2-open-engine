# Driving School partial-read guard, 2026-12-31

An opened progress stream reporting `ferror` now marks the process-global loaded cache unsafe for saving. Later `ds_prog_save` calls return before constructing or opening the temporary output. The flag remains sticky for that cache; in-memory grades can still change and appear updated without being saved.

`python3 tests/test_ds_progress_failure_model.py` passes production bodies against controlled GNU libc cookie streams. The injected A/C partial read error followed by B and repeated changed results preserves exact old A/C bytes with no output open, rename or removal. Valid input still publishes; grade/time and Card99bs output-failure controls pass. The fork control explicitly clears inherited statics to simulate a fresh cache; it is not a real exec, persistent-disk or crash test. Independent diff/fixture review found no blocking issue.

An input `fopen` failure still behaves like absence and the fixture still reproduces an old-file overwrite in that case. Read-close-only failure, malformed or clipped lines, the entry limit, fixed temporary ownership, no-retry behavior, profile isolation, runtime UI notification, crash durability and original-game parity remain unresolved. The cache is process-global and does not reset on lesson exit or profile switch. No Wine, game, original runtime or network test was performed.

`./scripts/check_limits.sh` and `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; the latter built the Windows x64 target.
