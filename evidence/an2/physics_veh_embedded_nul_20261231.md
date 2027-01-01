# Physics VEH embedded NUL observation, 2026-12-31

`read_kv_observed` records a NUL in the returned `read_file` byte span after parsing resets the per-call observation. The guard skips physics upgrade-reference lookup when that condition is observed in any of the three VEH paths. The appended sentinel is excluded; the legacy string parser remains unchanged. This conservatively skips lookup for a VEH whose actual data ends in NUL, even if that terminator was intentional.

`python3 tests/test_physics_upgrade_reference_truncation.py` passes with explicit-length controlled input: a hidden override after NUL, leading and final in-span NUL, the ordinary appended sentinel, failed read followed by valid input, separate calls and the three actual physics entry paths. Leading NUL makes two paths exit before loader invocation, so the fixture checks absence of INI lookup. `tests/test_upgrade_reference_provenance.py` and `tests/test_upgrade_load_observation.py` pass. Independent diff and fixture review found no blocker. The fakes do not establish actual filesystem behavior, source-file identity, decoded content validity or original-game parity.

`./scripts/check_limits.sh` and `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; the latter built the Windows x64 target. No Wine, game, original runtime or network run was performed.
