# Vehicle reference guard corpus census

2026-12-31. Card99bp; parser source revision `12d8bd7dccde0552ea2ccf67931a27bd9bdfa168`.

Reproduce from the repository root:

```sh
python3 tools/veh_guard_census.py --gtr2-root ../isimotor/GTR2Steam/GameData/Teams --rf1-root ../isimotor/RF1Vanilla/GameData/Vehicles
python3 tests/test_veh_guard_census.py
```

The census enumerates regular files with case-insensitive `.car` / `.veh` suffixes using descriptor-relative opens with `O_NOFOLLOW`. It skips and counts symlink entries below each resolved root, aborts on enumeration, ownership/type/race inconsistencies, or the bounded memory limits, and checks device/inode/size/mtime/ctime before and after each read. Read access can update atime; this is not a snapshot or proof against every concurrent mutation. No file paths or game asset contents are emitted or copied into the repository. The approved `../isimotor` root alias is resolved before the no-follow traversal.

The host executable uses the actual `parse_kv_observed`, `read_kv_observed`, `kv_find` and supporting parser bodies extracted from `game/physics_files.c` with actual `Kv` and `KvParseObservation` definitions. Its controlled `read_file` adapter receives exact input bytes over an in-memory pipe; it models the normal nonempty read and zero-byte rejection, not platform filesystem error codes or optional JCA decoding. JCA magic is checked and causes a stop rather than pretending to decode; none was encountered. Counts are observations of parser inputs and legacy last-nonoperator, nonempty-key preconditions: they do not establish file resolution, game load, race outcome or original behavior. The synthetic test exercises case-insensitive suffixes, symlink exclusions, flag counting, and the suppression calculation.

| Root and eligible suffix | Files | Bytes | Symlink entries skipped | Reported reads failed | Empty parses |
|---|---:|---:|---:|---:|---:|
| GTR2 Teams `.car` | 145 | 283,173 | 0 | 0 | 0 |
| RF1 Vehicles `.veh` | 272 | 504,750 | 0 | 0 | 0 |

At **both** the physics cap of 768 and head cap of 256, all files in each root had zero observed line clipping, upgrade-value clipping, head-reference clipping, HDV-reference clipping, unconsumed cap tail, and embedded NUL. At each cap, GTR2 had 145 nonempty HDV and 145 nonempty HeadPhysics keys; all 145 lacked Upgrades. RF1 had 272 nonempty HDV, 272 nonempty HeadPhysics and 271 nonempty Upgrades keys; one lacked Upgrades. No selected key was empty. For the applicable HDV/upgrade cap 768 and head cap 256, the number of nonempty legacy lookup preconditions suppressed by these guards was **0/145 GTR2 and 0/272 RF1** for each reference type. A file can have a missing key; those counts do not assert a reference would have resolved.

The digest below hashes sorted relative path bytes, each prefixed by a little-endian 32-bit length, followed by the SHA-256 digest of that file's bytes. It records inventory and content identity without listing relative paths:

- GTR2: `9b0e69d2e450cf819d4748f32deab023ede99f08c03d68cdf52e974f862f07f2`
- RF1: `11f80142db5bef6e4dfe3d5e0fa21cf4c0c86c48518de51c4ddb80fcd76b6f59`

Parser and header SHA-256 respectively: `98035f7d646965f07b8ee1da7986636a19d75d098a11462cd969304ca58c3499`, `6b24a0e8f6ba26ecc6b8edf3b486bed0583f9ec3d04fb965cdac0549fec3a651`. The complete eligible inventories under these two roots were accounted for at the time of the run. Other installs, mods, archive-contained content and later changes are outside coverage. No flags were present, so the planned private inspection of up to three flagged examples was unnecessary. The result narrows the known compatibility risk for this corpus; it does not validate the new guards during actual gameplay.

An independent reviewer reproduced both aggregate inventories and manifest digests, ran the synthetic accounting test, and checked the guard-specific column mapping. The descriptor/stat safeguards are not a proof against adversarial concurrent mutation; path resolution and PC backend I/O remain untested.
