# GTR2 career and PLR vehicle filters

## Source path and observed boundary

The port reads a quoted `SinglePlayerFilter` from `rFactor.cch` in `game/career.c:779` into `career.sp_filter[1024]` (`game/career.h:148`). `game/apps.c:658–663` copies it to `g_sp_filter[1024]` and calls `filter_to_plr`; `game/apps_field.c:146–153` writes CURNT/PRACT/QUICK Allowed Vehicles and saves the profile. `game/profile.c:381–386` synchronously writes the text. The generic parser is `game/common.c:str_unquote`, also used by career season/file fields and `game/rfm.c`; its short-value quoting/trim behavior matters beyond this profile.

One pre-fix copied GTR2 Race run changed three complete 560-byte PLR filters to identical 254-byte prefixes, ending mid-token, while the retained source CCH and source PLR remained complete. The old `str_unquote` first copied source to `char tmp[256]` including the opening quote, explaining the exact 254-byte payload. This is an observed port data-loss boundary with a source-backed cause, not evidence about original GTR2 normalization. See [`Card76`](../../evidence/an2/player_pit_request_input_20261231.md).

## Fix and scope

Commit `67c1af5` scans source trim and quote bounds, copies only up to destination capacity using `memmove`, and preserves cap-zero, null source and overlapping alias behavior. `tests/test_str_unquote.c` failed the baseline at 254 bytes and passed the changed 560-byte and short-value cases. One Windows-target cross-build and one bounded GTR2 port Race then preserved the full CCH filter byte-for-byte in all three PLR keys, with source/private CCH and PLR hashes unchanged. See [`Card77`](../../evidence/an2/long_filter_roundtrip_20261231.md).

Remaining unknowns: breadth across other profiles and other long quoted parser call sites; car-selection consequences of the old truncated filter; original game's save normalization. The Card77 direct Race did not send player input or test cockpit HUD visibility.
