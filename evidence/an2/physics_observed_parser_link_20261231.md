# Observed physics parser re-simulation names (2026-12-31)

The coordinator's Card99cp incremental Windows-target release link failed: `lld-link` reported duplicate `parse_kv_observed` and `read_kv_observed` symbols, each defined in `physics_files.c.obj` and `physrp.c.obj`; Ninja stopped. This was observed in the tool transcript; no separate raw linker log was retained. The corrective Windows-target release build subsequently linked successfully.

`game/physrp.c` includes `physrp_names.h` before including `physics_files.c`. The observed parser functions have external declarations in `physics_internal.h` and external definitions in `physics_files.c`; the existing re-simulation macro namespace mapped the legacy `parse_kv` and `read_kv` but omitted both observed variants. Added their corresponding `rp_` mappings in the generated header. `tools/gen_physrp.py` already detects both symbols; its pre-change generated diff contained exactly these two additions and no other generated-file changes.

Focused host checks passed after the change:

- `python3 -I tools/gen_physrp.py --check` — header and keys up to date, 745 names.
- `python3 tests/test_physics_upgrade_reference_truncation.py`.
- `python3 tests/test_headphysics_reference_bounds.py`.
- `python3 tests/test_veh_reference_name_bounds.py`.

These checks verify generated-name consistency and the listed parser/reference host fixtures. Independent review confirmed both translation units use the intended names, and the coordinator ran `./scripts/build_pc_linux.sh --mode release --jobs 4` successfully through the Windows executable link. No game, Wine or network run was performed; runtime behavior and compatibility remain unverified.
