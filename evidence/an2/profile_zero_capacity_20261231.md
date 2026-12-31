# Card98: zero-capacity profile reads

**Result:** a zero-capacity read of an existing profile key now returns found
without accessing the output pointer. The earlier implementation subtracted
one from a zero `size_t` capacity and attempted an invalid copy. Current
known call sites generally supply nonzero buffers; no player-facing crash
has been observed from this defect.

`tests/test_profile_zero_capacity.c` exercises the production
`profile_open`/`profile_get` path using a disposable profile containing
`Value="alphabet"` and `Empty=""`. The existing
`tests/opponent_filter_file_shim.c` supplies host file access; no proprietary
data or Wine is used. Separate subprocess cases test NULL and canary output
pointers at capacity zero for existing nonempty, existing empty, and missing
keys. Another case checks capacity 1 for present/missing keys, ordinary
truncation and full-value reads.

Compiled on the host using `cc -std=c99 -O0 -ffunction-sections
-fdata-sections -Igame`, `game/profile.c`, `game/common.c`, the POSIX
file shim and the new test, with `-Wl,--gc-sections`. In a fresh temporary
directory with core dumps disabled, the `HEAD` pre-fix implementation
passed normal reads but its separate zero-NULL and zero-canary subprocesses
each terminated with SIGSEGV (Python return code -11). The changed source
compiled and all three subprocess cases returned 0. A host AddressSanitizer
attempt could not link because `libasan.so.6.0.0` was unavailable; the
reported baseline is the isolated ordinary host process result, not ASan.

The real-profile Card96/97 opponent-filter test was also recompiled and
passed with the changed `profile.c`, including its temporary PLR reopen.
Its POSIX file shim does not test PC atomic replacement. No game or Wine
launch was performed.

The incremental Windows-target `./scripts/build_pc_linux.sh --mode release --jobs 4` passed; executable SHA-256 `e56cd1806dc6022ae84b797b1bec3cf803bf582778fa5357f760fb5b93dcfcd4`. No game runtime was run.
