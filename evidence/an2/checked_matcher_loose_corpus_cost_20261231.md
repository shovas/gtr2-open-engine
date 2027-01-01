# Checked matcher loose-corpus cost (2026-12-31)

The guarded comparison used complete first `Classes` values from two loose-file roots. For the retained 74-term GTR2 profile filter, one of 145 raw GTR2 candidates changed from legacy no-match to checked match; this does not establish that candidate's identity, catalogue admission, actual opponent-pool membership, original behavior or a game-visible change. The RF1 wildcard is a synthetic sensitivity control, not an RF1 session.

Reproduce:

```sh
python3 tests/test_checked_matcher_corpus_cost.py
python3 tools/checked_matcher_corpus_cost.py --gtr2-root ../isimotor/GTR2Steam/GameData/Teams --rf1-root ../isimotor/RF1Vanilla/GameData/Vehicles
```

The controller extracts actual `content.c:read_keys` and `apps_field.c:has_no_ai` into a temporary host program that includes the actual `game/rfm.c` implementations. It reads the previously recorded profile filter into memory, appends the normal pool expression suffix ` !NO_AI`, and uses `* !NO_AI` for the separate RF1 control; the output hashes cover the appended expressions. All candidates and the source filter stay in memory/pipes; no asset paths, class values, filter text or per-file results are written. Aggregates are evaluated before output, so exceptions return a sanitized stop without partial corpus data.

The existing guarded collector resolves the known root alias, skips/counts symlinks under roots, opens regular files without following final links, checks device/inode/size/mtime/ctime around reads, checks JCA magic and rejects unstable reads; the wrapper stops on NUL, unclosed first Classes quote, empty or >256 KiB files, >8 MiB/root input, mismatched source hash, checked errors or 30 s/64 MiB benchmark limits. Read access may update atime; this is not a race-proof snapshot or VFS/cache/admission emulation. The successful run's hashes match the previously recorded 99bp/99cb inventories. Other installs, archives, mods and future changes remain outside scope. Synthetic controls cover first/missing/duplicate Classes, 48/49 terms, NO_AI, checked allocation error/canary, symlink skip, malformed quoted Classes, NUL and JCA stop; no actual game content is used in those controls.

A preliminary guarded run before final reporting/source-stability checks produced the same inventory and verdict counts: GTR2 144 legacy/checked matches and one legacy-no/checked-yes, zero NO_AI exclusions or checked errors; RF1 251 legacy/checked matches, 21 NO_AI exclusions, zero checked errors. GTR2 raw per-batch legacy seconds were 0.054633, 0.052296, 0.052010, 0.055339, 0.060987 and checked were 0.045529, 0.045174, 0.045070, 0.044183, 0.050357. RF1 legacy were 0.005898, 0.006093, 0.006430, 0.006260, 0.006980 and checked were 0.004419, 0.003239, 0.003219, 0.004661, 0.003702. The preliminary benchmark process took 0.563477 s, reported peak RSS 11,684 KiB; traversal was 0.049872 s. Compiler scratch preflight reported 7.6 GiB free. A single corrective guarded run below binds results to the final reporting tool and checks source hashes before/after execution.

In both runs, `PARSE_SECONDS` includes adapter selftest, input transfer and parsing; traversal is separate. Each timed `BATCH` performs 100 complete passes over one root and includes the same full-property NO_AI check in both modes. Each root is warmed before timing. Batch mode order alternates, and summary ratios are checked/legacy **ratios of medians**; short timings and host scheduling noise limit precision. The 64 MiB limit is address space in the benchmark child; its reported max RSS can include inherited process high-water state. This is a host microbenchmark, not a live runtime, a complete pool rebuild or a Windows performance claim.

The controller SHA-256 read immediately after the final run was `181b7999c5c005078692549d4f8f105c9f9ddb1669704e97d10754e11d0d2f62`; it was not checked before and after by the controller. The source hash check shown below covers only the four named files, not every included header or helper.

Final guarded run:

```text
METADATA {"gtr2": {"bytes": 283173, "files": 145, "filter_bytes": 567, "filter_sha256": "2319b1a02fa892011fbc2c15cf8996426b03dc1f244c309a481db1cc28745e0d", "reads_failed": 0, "relative_paths_and_contents_sha256": "9b0e69d2e450cf819d4748f32deab023ede99f08c03d68cdf52e974f862f07f2", "symlinks_skipped": 0}, "rf1": {"bytes": 504750, "files": 272, "filter_bytes": 8, "filter_sha256": "0d8a473843bf8274f48742afb565b2b2aed79ce90f075f1e6b156364567819d0", "reads_failed": 0, "relative_paths_and_contents_sha256": "11f80142db5bef6e4dfe3d5e0fa21cf4c0c86c48518de51c4ddb80fcd76b6f59", "symlinks_skipped": 0}}
TRAVERSAL_SECONDS 0.047624
SOURCE_SHA256 {"game/apps_field.c": "e349208cf865d841b7574ec4e7f94ebf02a2167b38b6328204c9df23f98b5adc", "game/content.c": "acc71b05039695cef4c0034548534c3e63c97d2f859af55cd307ce935cd8a1ca", "game/rfm.c": "0af68c8e2a6ce9084476c0bfd9a63bf1f190c30759ca3e93b85f7be4669eeef3", "tools/checked_matcher_corpus_cost.c": "5025112674d9c35c1b9ddc48eb538f54da130f77795df8410ad2fb9fcc7577cd"}
SELFTEST first_missing_duplicate=pass 48_49=pass no_ai=pass malformed=pass checked_error=pass
DIST root=0 files=145 len_0=0 len_1_63=65 len_64_255=80 len_256plus=0 len_max=164 terms_0=0 terms_1_16=131 terms_17_48=14 terms_49plus=0 terms_max=18
DIST root=1 files=272 len_0=0 len_1_63=272 len_64_255=0 len_256plus=0 len_max=45 terms_0=0 terms_1_16=272 terms_17_48=0 terms_49plus=0 terms_max=6
PARSE_SECONDS 0.001501
VERDICT root=0 excluded_noai=0 legacy0_checked0=0 legacy0_checked1=1 legacy1_checked0=0 legacy1_checked1=144 checked_errors=0
BATCH root=0 batch=0 mode=legacy seconds=0.065129 repeats=100
BATCH root=0 batch=0 mode=checked seconds=0.052705 repeats=100
BATCH root=0 batch=1 mode=checked seconds=0.053771 repeats=100
BATCH root=0 batch=1 mode=legacy seconds=0.056607 repeats=100
BATCH root=0 batch=2 mode=legacy seconds=0.064292 repeats=100
BATCH root=0 batch=2 mode=checked seconds=0.050368 repeats=100
BATCH root=0 batch=3 mode=checked seconds=0.052140 repeats=100
BATCH root=0 batch=3 mode=legacy seconds=0.063719 repeats=100
BATCH root=0 batch=4 mode=legacy seconds=0.060213 repeats=100
BATCH root=0 batch=4 mode=checked seconds=0.046426 repeats=100
VERDICT root=1 excluded_noai=21 legacy0_checked0=0 legacy0_checked1=0 legacy1_checked0=0 legacy1_checked1=251 checked_errors=0
BATCH root=1 batch=0 mode=legacy seconds=0.006754 repeats=100
BATCH root=1 batch=0 mode=checked seconds=0.003144 repeats=100
BATCH root=1 batch=1 mode=checked seconds=0.003238 repeats=100
BATCH root=1 batch=1 mode=legacy seconds=0.005600 repeats=100
BATCH root=1 batch=2 mode=legacy seconds=0.005553 repeats=100
BATCH root=1 batch=2 mode=checked seconds=0.003161 repeats=100
BATCH root=1 batch=3 mode=checked seconds=0.003077 repeats=100
BATCH root=1 batch=3 mode=legacy seconds=0.005502 repeats=100
BATCH root=1 batch=4 mode=legacy seconds=0.007314 repeats=100
BATCH root=1 batch=4 mode=checked seconds=0.003363 repeats=100
MAXRSS_KIB 12236
BENCH_WALL_SECONDS 0.618591
SUMMARY root=0 legacy_median=0.063719 legacy_range=0.056607..0.065129 checked_median=0.052140 checked_range=0.046426..0.053771 ratio=0.8183
SUMMARY root=1 legacy_median=0.005600 legacy_range=0.005502..0.007314 checked_median=0.003161 checked_range=0.003077..0.003363 ratio=0.5645
```

Independent read-only review confirmed accounting, published timing summaries and aggregate-only output. The coordinator reran the synthetic adapter controls; neither independently reran the corpus. Source hashes cover only the four named C files, not the full build environment.
