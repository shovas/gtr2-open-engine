# Physics vehicle upgrade reference truncation, 2026-12-31

Card99bk showed a synthetic VEH reference clipped by the physics parser could resolve a different filename prefix. `parse_kv_observed` and `read_kv_observed` now report line clipping, an oversized parsed `Upgrades` value, and an unconsumed tail at the entry cap. The three physics vehicle-reading paths carry those observations with their own parsed data and skip upgrade-reference resolution when any is observed. Existing `parse_kv`/`read_kv` entry points and the `Kv` layout are preserved.

This is conservative: any clipped VEH line, or any clipped `Upgrades` value even in an overridden or different-section entry, skips upgrade lookup and may therefore omit valid upgrades. A missing reference and a skipped ambiguous reference still flow to the existing empty-upgrade behavior. Embedded NUL tails, physical filesystem identity, parser validity, upgrade scoring and original-game parity are not established by these flags. They are not a completeness certificate.

## Validation

- `python3 tests/test_physics_upgrade_reference_truncation.py`: pass, actual parser/caller bodies under controlled I/O and resolver fakes. Covers all three physics entry paths, 62/63/64-byte values, 255/256-byte lines, a long line retaining a short value, unrelated and hidden-key clipping, exact cap/tail, selected last duplicate, missing field, read-failure-to-success reset, and legacy parser comparison including section/operator cases.
- `python3 tests/test_upgrade_reference_provenance.py` and `python3 tests/test_upgrade_load_observation.py`: pass. The earlier provenance fixture now asserts suppression of the previously demonstrated prefix lookup; its historical observation remains recorded.
- Independent source review found no blocking issue; its two requested fixture additions were added and passed. Real filesystem resolution and error handling are not tested.
- `./scripts/check_limits.sh` and `./scripts/build_pc_linux.sh --mode release --jobs 4`: pass; Windows x64 target built. No Wine, game, original runtime or network test was performed.

**Subsequent change:** Card99bm observes NULs within the returned byte span and suppresses lookup for those inputs; it does not establish parser validity or physical identity. See [embedded NUL observation](physics_veh_embedded_nul_20261231.md).
