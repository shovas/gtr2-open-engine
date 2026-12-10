# Release provenance and packaging tooling (I1–I9, J6)

## Pieces
- `scripts/release_provenance.sh --out FILE --name N --mode M --builder B --toolchain T --exe EXE
  [--allow-dirty]` — writes `BUILD_INFO.txt`: `source_commit` (full/short), `source_branch`,
  `source_describe`, `dirty` (+ `dirty_paths_sha256` when dirty), build/date UTC, `toolchain`,
  `platform`, `host`, `builder`, `exe_version`/`exe_build_commit` (parsed from the exe's embedded
  `0.8.0 (<sha>)` string), `exe_matches_head`, `exe_sha256`, `exe_bytes`.
- `scripts/package_win64_release.sh` (zig) and `scripts/package_msvc_release.sh` (MSVC) call it for
  their zip, then write `dist/<name>.SHA256SUMS.txt` (a file cannot contain its own hash; the zip's
  hash lives there).
- **Dirty guard:** both package scripts refuse a dirty tree with **exit 3** unless `--allow-dirty`
  (then `dirty=true` + hash of `git status --porcelain --untracked-files=all` and changed contents).
  Untracked files count: this repo hides untracked files by default.
- `scripts/verify_release_artifact.sh [--zip FILE] [--mode quick|normal|full] [--root DIR]
  [--allow-head-diff]` — checks: zip + `.SHA256SUMS.txt`, single top-level folder named after the
  zip, required files (exe, SDL3, BUILD_INFO, rfpc.ini, LICENSE/NOTICE/README, `run/cache/spirv`),
  no extra exes, no runtime state outside the shader cache, no game assets
  (`.GTR/.gtr/.SCN/.HDV/.VEH/.CAS/.GDB/.MAS/.PLR/.BIK/.DDS`), `dirty=false`, BUILD_INFO commit ==
  HEAD (`--allow-head-diff` audits older artifacts), exe hash == `exe_sha256`, and — when present —
  the exe's embedded commit matches BUILD_INFO. `--mode normal` also extracts; with `--root` it runs
  the GTR2 UI smoke on the clean extract.
- `scripts/make_release.sh [--mode quick|normal|full] [--skip-build] [--out-name N] [--allow-dirty]
  [--root DIR]` — one command from a clean tree to both verified zips: dirty guard → zig build →
  MSVC build (`--out dist/rfpc_msvc`) → package both → verify both → print hashes.
  `quick` = zig build only; `full` = normal + `--root` clean-extract smoke (required).

## The exe-embedded build commit (I8)
- The zig/cmake build generates `orf_version.h` via `platforms/pc/cmake/version.cmake`
  (`ORF_VERSION_TEXT "0.8.0 (<short-sha>)"` from `VERSION` + `git rev-parse --short HEAD`).
- The MSVC build (`scripts/build_pc_msvc_full.sh`) now generates the same header into its shim include
  dir before compiling, so `plat_pc.c`'s `__has_include("orf_version.h")` embeds the stamp in the MSVC
  exe too. Without it, `exe_matches_head=true` was **vacuous** (the provenance script defaults to true
  when the exe carries no commit) and the verifier skipped the exe-commit check.
- `strings <exe> | grep -E '[0-9]+\.[0-9]+\.[0-9]+ \([0-9a-f]+\)'` reads it back.

## Known behaviors
- A release must be rebuilt from the final committed HEAD: docs-only commits still move HEAD, and the
  verifier then FAILs without `--allow-head-diff`.
- MSVC build times (this host, 8 cores, from scratch): `--jobs 8` ≈ 4 m 50 s, `--jobs 1` ≈ 5 m 50 s
  (pool with per-object logs under `$TMP/objlogs/`; first failure aborts before linking).

## Source / evidence
- Scripts: `scripts/release_provenance.sh`, `package_*.sh`, `verify_release_artifact.sh`,
  `make_release.sh`, `build_pc_msvc_full.sh` (I8 header, J1 pool, J2 priority, J3 `--out`).
- Evidence: `dist/*/BUILD_INFO.txt`, `evidence/j1_jobs{1,8}.log`, `evidence/i3_msvc_build.log`.
- Commits: `970838b` (provenance + dirty guard), `6ca495c` (verifier), `7a5f248` (MSVC embed/pool),
  `87e2a86` (orchestrator).
