# GTR2 career and PLR vehicle filters

## Source path and observed boundary

The port reads a quoted `SinglePlayerFilter` from `rFactor.cch` in `game/career.c:779` into `career.sp_filter[1024]` (`game/career.h:148`). `game/apps.c:658–663` copies it to `g_sp_filter[1024]` and calls `filter_to_plr`; `game/apps_field.c:146–153` writes CURNT/PRACT/QUICK Allowed Vehicles and saves the profile. `game/profile.c:381–386` synchronously writes the text. The generic parser is `game/common.c:str_unquote`, also used by career season/file fields and `game/rfm.c`; its short-value quoting/trim behavior matters beyond this profile.

One pre-fix copied GTR2 Race run changed three complete 560-byte PLR filters to identical 254-byte prefixes, ending mid-token, while the retained source CCH and source PLR remained complete. The old `str_unquote` first copied source to `char tmp[256]` including the opening quote, explaining the exact 254-byte payload. This is an observed port data-loss boundary with a source-backed cause, not evidence about original GTR2 normalization. See [`Card76`](../../evidence/an2/player_pit_request_input_20261231.md).

## Fix and scope

Commit `67c1af5` scans source trim and quote bounds, copies only up to destination capacity using `memmove`, and preserves cap-zero, null source and overlapping alias behavior. `tests/test_str_unquote.c` failed the baseline at 254 bytes and passed the changed 560-byte and short-value cases. One Windows-target cross-build and one bounded GTR2 port Race then preserved the full CCH filter byte-for-byte in all three PLR keys, with source/private CCH and PLR hashes unchanged. See [`Card77`](../../evidence/an2/long_filter_roundtrip_20261231.md).

Remaining unknowns: breadth across other profiles and other long quoted parser call sites; car-selection consequences of the old truncated filter; original game's save normalization. The Card77 direct Race did not send player input or test cockpit HUD visibility.

## Opponent selection ticks (2026-12-31)

A separate 256-byte copy in `game/apps_field.c:class_listed` truncated the filter used to set opponent class ticks, even after the quoted-string parser fix. A crossing token could also match its truncated prefix. The corrected span scan preserves the whole-token case-insensitive delimiter semantics. A 562-byte synthetic filter failed pre-fix and passed through production tick, reconstruction and profile save/reopen after the fix, using a POSIX file seam; the existing long-string parser test and Windows-target incremental build passed. The retained 560-byte filter includes late stock class tokens, but active-rFm membership and in-game UI are unverified. See [Card96](../../evidence/an2/opponent_filter_ticks_20261231.md).

`classes_to_filter` also formerly stopped when an unchecked class name exceeded the remaining capacity, even if a later selected class fit. A 1010-byte synthetic selection reproduced that omission through profile save/reopen; the fix checks only selected names and keeps selected-overflow behavior. The Windows-target build passed; real-content frequency and UI are unverified. See [Card97](../../evidence/an2/opponent_filter_capacity_20261231.md).

The shared `profile_get` reader previously underflowed `cap-1` on an existing key with zero capacity; an early return now reports presence without touching output. Isolated pre-fix NULL/canary calls crashed and fixed calls passed, as did normal capacities and opponent-filter profile regressions. No player-facing occurrence was observed. See [Card98](../../evidence/an2/profile_zero_capacity_20261231.md).

The shared `write_file` helper no longer explicitly deletes the destination before replacement or retries a failed replacement by writing directly to the target. Fault injection and a production profile/writer POSIX integration test preserve old bytes on injected rename failure and succeed on retry. Fixed temporary naming remains nonexclusive; platform replacement failure and crash durability are unverified. See [Card102](../../evidence/an2/write_file_failure_20261231.md).

The shared writer now uses random exclusive-create sibling temps to avoid the old fixed temp collision. PC reserves a descriptor before `CREATE_NEW`; injected host collision/interleaving and profile integration tests and the Windows-target build pass. PC runtime, crash durability, target-update ordering and adversarial path swaps remain unverified; target paths above 302 bytes are rejected. See [Card103](../../evidence/an2/writer_exclusive_temp_20261231.md).
