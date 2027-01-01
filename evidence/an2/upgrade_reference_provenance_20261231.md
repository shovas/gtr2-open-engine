# Vehicle upgrade-reference provenance, 2026-12-31

## Finding and method

A vehicle with no `Upgrades` field and a vehicle with an unresolved configured reference both reach the physics upgrade loader with an empty argument. The menu catalogue likewise stores an empty path in both cases, but its path cache can skip the loader entirely. `UPFILE_NO_PATH` from the new opt-in loader reports the argument only; it cannot establish that a vehicle had no upgrade configuration. Read success also does not establish parse completeness.

`python3 tests/test_upgrade_reference_provenance.py` compiles actual bodies of catalogue `read_keys`, `content_field`, `add_vehicle`, menu `refresh_upgrades`, physics `parse_kv`, `kv_find`, `veh_levels_of`, and `veh_ref_find`, together with actual upgrade loader implementations. The harness replaces the existing void/integer legacy loader calls with wrappers that record their arguments and forward to the corresponding observed loader. It uses an in-memory vehicle source, disabled catalogue cache, mocked path lookup/stat and controlled `read_file` outcomes; physics `up_levels` is stubbed because effective levels are outside this discriminator. The fixture is not a real filesystem or runtime game test. The path resolver mock recognizes only `good`, `bad`, and a 63-character `x` prefix; actual `veh_ref_find` still executes its length and extension checks. The menu cache is deliberately invalidated for the table so calls can be observed; a separate empty-cache control verifies no call occurs on a repeated empty path.

| Synthetic VEH input | Menu catalogue → loader | Physics parser → loader |
|---|---|---|
| field missing | empty → `UPFILE_NO_PATH` (when refreshed) | empty → `UPFILE_NO_PATH` |
| `Upgrades=""` | empty → `UPFILE_NO_PATH` | empty → `UPFILE_NO_PATH` |
| `Upgrades=good` | resolved `.ini` → `UPFILE_READ` | resolved `.INI` → `UPFILE_READ` |
| `Upgrades=missing` | empty → `UPFILE_NO_PATH` | empty → `UPFILE_NO_PATH` |
| `Upgrades=bad` with resolved-but-failing synthetic read | resolved → `UPFILE_READ_FAILED` | resolved → `UPFILE_READ_FAILED` |
| `Upgrades=good` followed by `Upgrades=missing` | first value wins → resolved/read | last value wins → empty/no path |
| 349-character name of `x` | full name rejected by actual resolver → empty/no path | parser clips to 63 `x`; fake filesystem contains that prefix → resolves/read |
| 768 unrelated parsed fields followed by `Upgrades=good` | full catalogue pass finds it → resolved/read | `KV_MAX` reached before key → empty/no path |

The long line also exceeds the 255-byte physics line buffer. It demonstrates a synthetic **combined line/value clipping prefix-resolution hazard**, not separate isolation of either threshold or a claim that such a file exists. `.ini` versus `.INI` above records the actual caller extension arguments; fake path lookup is case-insensitive and does not certify physical case behavior. The two table statuses are captured from opt-in observed implementations invoked by test wrappers, not from existing legacy call-site status variables.

## Source and limits

- `game/content.c:read_keys` keeps the first key, including an empty value; `add_vehicle` initializes `item->upgrades` to empty and only changes it when `veh_ref_find` succeeds. `read_text` rejects reads larger than 256 KiB; the test bypasses its file-size and actual I/O path. The catalogue cache can return recorded values rather than reparse the VEH, with stamp checks and limitations described in `content.c`; the test disables it. Interned catalogue fields belong to the catalogue pool until the next scan.
- `game/physics_files.c:parse_kv` uses a 256-byte line array and a `Kv.str` of 64 bytes; `kv_find` searches last-to-first. `game/physics_internal.h` sets `KV_MAX` to 768, used by `veh_up_levels`. `text_next_line` consumes the rest of a long line after clipping it. `veh_levels_of` turns absent, empty and unresolved references into an empty `up_path` before calling `upfile_load`.
- `game/apps.c:refresh_upgrades` returns without calling `upgrades_load` when the resolved path equals cached `g_upgrades_for`, including an initial/repeated empty string. The retained `g_upgrades` and catalogue references have different owners; the test does not establish cache invalidation or behavior across a rescan.
- `game/fsutil.c:veh_ref_find` rejects names or required extensions that do not fit `want[160]`, but the physics parser may already have truncated `Kv.str`. Resolution, stat, cache state and real read errors can each fail for several reasons; this test cannot distinguish them.

## First unresolved distinction and next safe work

No current caller supplies a complete, trustworthy per-vehicle classification of **no configured upgrade field** versus **configured but unresolved**, or proves that a parsed reference was not clipped before resolution. A narrow next implementation should expose per-vehicle field presence/completeness and resolver outcome from the actual parser/resolver path, with explicit truncation and read/lookup failure states; test duplicate keys, late fields, long lines, 63-byte values, resolver failures and cache invalidation before any setup-key normalization. Do not infer original-game parsing parity, a live occurrence, absence of upgrades, or safety of class normalization from this synthetic fixture. AI upgrade code, scoring and track override order remain independently unresolved.

Independent review confirmed the extracted bodies and stated fake boundaries. The failure case models a resolved upgrade-file read failure, not `read_kv` failure or real platform I/O. Cache stamps were source-audited, not exercised; the repeated-empty-path cache control is manually constructed.

**Subsequent change:** Card99bl suppresses physics upgrade lookup for this fixture’s observed clipping; the original unguarded synthetic result above is historical. See [physics reference truncation](physics_upgrade_reference_truncation_20261231.md).
