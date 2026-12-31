# Fixed setup vehicle class key, 2026-12-31

## Finding and scope

`game/ai_field.c:ai_veh_classes` previously matched the first seven bytes of a key and searched for any later `=` on that line. Thus a synthetic `ClassesExtra=Decoy` before `Classes=Actual` could supply the wrong class. This helper feeds AI fixed setup selection and the hosted-player fixed-setup lookup in `game/net_race.c:host_fixed`. Actual corpus prevalence and original parser behavior are unknown.

The fix requires the whole case-insensitive `Classes` key, optional horizontal whitespace, then `=` on the same line. It retains first-match and existing value parsing. Reusing a general parser could change normalization and was not necessary. The original garage specification describes a class key involving upgrade classes; this fix does not implement or validate that behavior. Existing value whitespace/comment behavior, output truncation and zero-capacity handling remain outside this change.

## Evidence

- `python3 tests/test_fixed_setup_class_key.py`: pass. The production-body host fixture covers prefix and malformed-key decoys, mixed case, spaces, quotes, first match, missing/unreadable input, and the AI setup consumer argument. The implementation agent observed the baseline fail the prefix-decoy assertion. Hosted-player dispatch is source-audited, not run.
- `python3 tests/test_ai_learn_serialization_bounds.py`: pass (related AI regression).
- `./scripts/check_limits.sh`: pass, shared scratch 8.1 GiB free and project scratch 29.0 GiB at preflight.
- `./scripts/build_pc_linux.sh --mode release --jobs 4`: pass; Windows 64-bit target linked.
- Independent source review confirmed the exact-key scope and the shared hosted-player call. No Wine, game, original runtime, or network test was performed.
