# Card100: dotted track paths in GTR2 results

**Scoped result:** the port's GTR2 INI results exporter now replaces the
final extension of a GDB basename without cutting dots in directory or
basename components. No game or original GTR2 run was performed, and no
claim is made about original handling of a dotted mod path.

`game/results.c:ini_game_path` previously stopped at the first dot after the
first `GameData` substring, so `GameData/Locations/Track.v2/fast.v3.gdb`
became `GAMEDATA\\LOCATIONS\\TRACK.TRK` and the equivalent `.AIW`
path. `gtr2_ini` uses this function for both `Scene` and `AIDB` in
`raceresults.txt`. The existing stock Imola capture in
`evidence/an2/raceresults_finished_20261221.md` uses an undotted path;
it establishes that output form, not a dotted-mod behavior. A read-only
scan of the writable stock test-copy Locations tree found no GDB paths
with a dotted intermediate directory; real mod-path runtime impact remains
unverified.

The formatter now identifies the basename after the last slash or backslash
and removes only its last extension. Existing uppercase/backslash output,
the first-`GameData` substring rule and adding an extension to a name with
none remain unchanged. A zero output capacity returns without writing.
Whether a particular mod actually uses a different TRK or AIW filename is
outside this transformation and was not investigated.

`tests/test_results_dotted_path.c` includes the actual exporter source and
checks `gtr2_ini`'s Scene and AIDB fields for stock Imola, a dotted
directory plus multiple basename dots with forward and backward slashes,
and the formatter for no extension, no GameData prefix, and capacities
zero, one, and shorter than the desired result. Core dumps were disabled;
a separate zero-capacity NULL-output subprocess checked that boundary.
Using host `cc -std=c99 -O0 -ffunction-sections -fdata-sections -Igame`,
linked with `-Wl,--gc-sections -lm`, the pre-fix exporter built and failed
the dotted-path and zero-capacity-canary checks (rc 1); its NULL/zero
subprocess exited via SIGSEGV (rc -11). The changed source built and both
cases passed (rc 0). Test data is synthetic and the exporter writes into
an in-memory buffer; no game results file was changed.

Incremental Windows-target `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; executable SHA-256 `5e6d686cbffb3e69a28f3691416c268cd66d49514e375a78875d952803ba331a`. No game runtime was run.
