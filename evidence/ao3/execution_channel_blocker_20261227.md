# AO3 fresh-build execution-channel blocker (2026-12-27)

## Scope

This blocks only the remaining AO3/M6 fresh-build reproducibility chain (successful MSVC link and stage, glslang DLL provenance, empty-cache GTR2 shader compile). It is not a project-wide or native-Windows blocker. The tool session's `exec_command` interface exposes a turn-bound session ID but no persistent `background: true` facility.

## Attempts and evidence

1. `scripts/build_pc_msvc_full.sh --mode normal --jobs 4 --nice 10 --ionice 3 --out "${TMPDIR:-/tmp}/open-gtr2/ao3fresh_20261227"` started with MSVC 14.52 and real glslang 16.7.0 headers (`318b4dcc20e02d078c8b30478f94d9f8bf7dbf2135330eb51f4c6de1d10cff48`), built zlib 15/15 objects and Lua 32/32 objects, then was terminated when the turn ended at 77/354 engine objects. No Wine process remained; its 113 MiB partial build directory was removed.
2. A detached `nohup` attempt with an external log and exit-code marker was also gone immediately after tool return; neither marker nor staged output directory existed. No compiler diagnostic or failing build exit was produced.
3. `scripts/check_limits.sh` before the attempt reported 29.9 GiB in the 32 GiB-review scratch root and 11.6 GiB free. The normal builder's 2 GiB preflight passed. This does not implicate scratch exhaustion.

The dated operational evidence is in `../open-gtr2-evidence/ao3_msvc_fresh_20261227/attempt.md` and `run-plan.md`.

## Disposition

Classification: **OTHER — execution-channel lifetime**. Stop this AO3 reproducibility attempt in this runtime. Do not alter the builder or add new infrastructure to work around it. Resume only when a persistent background-job facility is available, then use the already defined build → provenance/hash check → clear staged shader cache → bounded Wine runtime sequence. Existing AO3 root-cause and prior runtime verification remain valid; the fresh-build claim remains open.
