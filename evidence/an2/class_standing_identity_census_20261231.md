# Class standing identity census (2026-12-31)

The two inspected installed loose-file roots have **no collisions between the first 15 bytes of distinct selected membership tokens**. This is not evidence that those tokens are original GTR2 standing categories, that mod/archive content is collision-free, or that port and original class standings agree. A separate synthetic fixture shows that the port's production standings/monitor path groups two distinct long labels sharing 15 bytes.

Reproduce, without asset copies or path/token output:

```sh
timeout 30s /usr/bin/time -f 'elapsed_seconds=%e peak_rss_kib=%M' python3 tools/class_standing_census.py --gtr2-root ../isimotor/GTR2Steam/GameData/Teams --rf1-root ../isimotor/RF1Vanilla/GameData/Vehicles
python3 tests/test_class_standing_census.py
python3 tests/test_class_standing_identity.py
```

The first command completed in 0.15 s with reported peak RSS 23,296 KiB; its temporary compiler output was removed. The input totals were below 1 MiB; no corpus payload was written to scratch or this repository. The helper uses the **actual** `content.c:read_keys` and `apps_field.c:first_class` bodies, through a temporary little-endian host adapter with C locale. The adapter extracts complete first `Classes` values and applies the port's first non-flag token rule; Python compares C-locale byte-folded complete tokens with their first 15 bytes. This is an offline structural model, not actual VFS, cache, asset acceptance, session loading or classification. The synthetic census verifies duplicate-key first-wins, flags, collisions, a skipped symlink, and encoded-input stop.

The Card99bp descriptor-relative enumerator resolves each supplied root, skips and counts symlinks below it, opens regular files without following final symlinks, compares stat identity before/after reading, and stops rather than reporting a partial inventory on read errors, JCA markers, missing roots, unstable files, >256 KiB files, empty files, or >8 MiB per-root input. The SHA-256 manifests hash sorted relative path bytes and each file's content digest; no paths, tokens or asset contents are recorded here. The same digests as Card99bp indicate matching inventories and bytes in these runs; they do not establish race-proof traversal, no atime update, or coverage of archives and other installs.

| Read-only root and suffix | Files | Bytes | Symlinks skipped | Read failures on completed run | Nonempty distinct tokens | Empty tokens | 15-byte collision groups | Relative-path/content manifest SHA-256 |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| GTR2 Teams `.car` | 145 | 283,173 | 0 | 0 | 3 | 0 | 0 | `9b0e69d2e450cf819d4748f32deab023ede99f08c03d68cdf52e974f862f07f2` |
| RF1 Vehicles `.veh` | 272 | 504,750 | 0 | 0 | 9 | 0 | 0 | `11f80142db5bef6e4dfe3d5e0fa21cf4c0c86c48518de51c4ddb80fcd76b6f59` |

The fixture builds actual `race_standings` and `apps_lists.c:monitor_row` with fake player/AI class sources: two distinct synthetic strings sharing 15 bytes arrive as equal `RaceStanding.cls` values and the second gets displayed class position 2. Distinct short labels produce position 1 and equal labels differing only in case produce position 2. This establishes port behavior only; the fixture does not run real Bot creation or a game session.

| Boundary | Source observation and limit |
|---|---|
| Player | `game/apps_field.c:apps_driver` selects a membership token; `game/race_results.c:race_standings` passes `RaceStanding.cls[16]` (`game/race.h`) as its destination. |
| AI | `apps_ai_info` populates `Bot.cls[16]` (`game/ai_internal.h`, `game/ai_field.c`); `ai_driver` supplies it to standings. The test uses a fake `ai_driver` and does not validate bot creation. |
| Standing/grid/result | `apps_lists.c:monitor_row` compares full stored `RaceStanding.cls`; `race_results.c:session_close` compares it for class position and grid. Display text uses its own shorter buffer. |
| Season | `race_season_cars` compares the standing class and copies it into `SeasonCar.cls[32]`; `season.c:season_points` compares those values for class points. The wider destination cannot recover bytes already lost. |
| Shared map | `rfmap.c` copies AI class through `ai_driver` to `rfVehicleInfo.vehicleClass[32]`; `rf_shared.h` asserts `rfVehicleInfo` and `rfShared` binary sizes. This external mapping is an ABI and must not be widened casually. |
| Replay/network | The inspected `race_replay.c:rp_entry` asks for a local 16-byte class buffer while forming a replay entry; `net_frame.c` asks for an 8-byte class buffer while constructing a join. These observations do not prove that those fields serialize the class, nor a complete absence of raw-struct or other consumers. Targeted searches found allocations/clears of `RaceStanding` and `Bot`, but do not establish a complete serialization or ABI audit. |

Do not widen shared fields on this evidence alone. The next useful discriminator is a controlled, independently observed original player/AI class-standing label for a known pair of long `Classes` membership tokens, or an authoritative original data/format contract tying membership tokens to the standings category. If such evidence arrives, audit complete producer-to-consumer ownership and explicit replay/network/shared-map formats before designing a representation change. The stock-root zero-collision result does not rule out a mod issue.

**Review and resource limitation:** Independent source/fixture audit found no blocking model error, and the coordinator reran the two synthetic fixtures. The corpus counts and manifests above are from the worker run; no independent corpus rerun was performed. The reported maximum RSS is not peak compiler scratch usage, which was not measured before temporary cleanup. Compliance with the 64 MiB scratch budget is therefore unverified, not a measured violation. No unchanged rerun was performed to manufacture that evidence.
