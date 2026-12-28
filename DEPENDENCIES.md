# Dependencies

What is needed to work with this repository, and what is optional. The repo builds and packages real Windows binaries today (Linux zig cross-build + local pure-MSVC build under Wine); see `docs/WINDOWS_RELEASE.md` for the exact commands.

## Required (current)

- **Git** — repository is versioned with git.
  - After clone, enable repo hooks: `git config core.hooksPath .githooks` or run `./scripts/bootstrap.sh`.
    The `pre-push` hook is the **push policy gate**: it prints the commit count and **refuses the push
    unless `OPENGTR2_PUSH_OK=1` is in the environment**, which is set only in response to a new, fresh,
    explicit instruction to push (AGENTS.md, "Git policy"). Committing is never gated.
- **Python 3** — runs repo tooling (`scripts/check_docs.py`, packaging metadata, provenance).
  - Two interpreters may be needed on one host, and `scripts/ci_preflight.sh` selects them itself: the
    build and fuzz steps call `python -m ziglang` (so they need the interpreter `ziglang==0.16.0` was
    installed into — here `python3`), while `tools/doc_refs.py` needs **Python ≥3.11** for its regular
    expressions (CI runs 3.12). Using one interpreter for both makes `check_build`/`netfuzz`/`filefuzz`
    fail with "No module named ziglang" or 366 bogus compile failures.
- **Local reference checkout: `../Open-rFactor`** — primary code/reference base for this port. Expected to be the Open-rFactor git repo (`https://github.com/retromodding90/Open-rFactor`). Documented in `docs/OPEN_RFACTOR.md`.
- **Local shared resources: `/home/agentshare`** — local read-only reference materials (GTR2 tools/docs/decomp projects). Documented in `docs/AGENTSHARE.md`. Hard-wired local path; if your environment differs, update references/docs accordingly.
- **Local ISI-motor asset library: `../isimotor`** — symlink to external mount (`/sb4tbusb/agent-assets/isimotor`) containing ISI-family game installs, tools, and modding docs. Documented in `docs/ISIMOTOR.md`. Machine-local/not portable; read-only.
- A **legally owned GTR2 installation** (primary runtime target; RF1 install for the regression canary). Read-only: the port never modifies it. Writable test copies live under `${TMPDIR:-/tmp}/open-gtr2/game-installs/` (machine-local, never committed).
  - **How machine-local paths are written here (R1, 2026-12-12; scratch re-rooted 2026-12-15):** never with an
    account name and never as a bare absolute path — the scratch root is **`${TMPDIR:-/tmp}/open-gtr2/`**
    (`TMPDIR` empty or unset means `/tmp/open-gtr2`; it holds the evidence, the writable game copies, the clean
    extracts, the Wine prefix, the Vulkan SDK and the SDK7.1 x64 libs), the Wine binary `$HOME/wine/bin/wine`.
    Per-run temporary directories are `mktemp -d "${TMPDIR:-/tmp}/<name>.XXXXXX"`, and everything is derived
    through `scripts/lib_scratch.sh` (which creates the root `0700` and refuses a path it does not own).
    Every location is an **environment default with an override** (`--root`, `--dist`, `--out`, `WINE`,
    `VULKAN_SDK`, `VS2010_ROOT`, `SDK7_X64_LIBS`, `MSVC14_ROOT`, `OPENGTR2_SCRATCH`), so a different machine
    only sets variables. `/home/agentshare` and `../isimotor` keep their absolute form: they are the documented
    local exceptions `AGENTS.md` names and `scripts/check_docs.py --mode normal` checks for.

## PC engine builds (wired here)

Two build paths produce the Win64 `rfpc.exe`:

### Linux cross-build (zig/cmake/ninja) — `scripts/build_pc_linux.sh`
- **Python 3** with packages: `ziglang==0.16.0`, `ninja`.
- **CMake >= 3.25**.
- **Vulkan SDK headers** (minimal set; `glslang`/SPIRV-Tools DLLs are built or fetched by the build).
- Path overrides (env): `VULKAN_SDK`, `GLANG_BIN` (the SDK's `Bin`, the source of the restored `glslang.dll`), `GLANG_DEPS` (the tree holding the MinGW-w64 packages that supply `libstdc++-6`, `libgcc_s_seh-1`, `libwinpthread-1` and `libSPIRV-Tools*`). The defaults are machine-local on this host; a missing file only warns.
- **nasm** (x86 assembly in deps).

### Pure-MSVC build (MSVC under Wine, local) — `scripts/build_pc_msvc_full.sh`
- **MSVC 14.52** (Hostx64/x64 `cl/link/lib`), **VS2010 VC** and **Windows SDK 7.1** headers/libs, the SDK's x64 import libs, and **Wine**.
- Path overrides (env): `VS2010_ROOT`, `SDK7_X64_LIBS`, `MSVC14_ROOT`, `WINE`, `WINEPREFIX`, `LOGDIR`, `WINE_ROOT` (the Wine tree `ucrtbase.dll` is read from; derived from `WINE` when unset), `UCRT_SEARCH_ROOT` (where the fallback search looks) — the defaults are machine-local paths on this host; override them elsewhere.
- **Where this host keeps those trees (R1, 2026-12-13):** the defaults used to name *another account's*
  home directory on the shared lab host — both the `VS2010_ROOT` fallback and the `SDL3.dll` search.
  They now point at this account's own scratch: **`${TMPDIR:-/tmp}/open-gtr2/vs2010`** (a symlink to wherever
  the VS2010 tree really lives here) and **`${TMPDIR:-/tmp}/open-gtr2/sdl3/SDL3.dll`** (copied there). A
  different machine sets `VS2010_ROOT` and drops its own `SDL3.dll` in the same place — nothing in the
  repository names a machine or an account any more.
- Flags: `--mode quick|normal|full`, `--jobs N` (parallel compile pool), `--nice N` (default 10), `--ionice N` (default 3/idle), `--out DIR` (stages a runnable dist).
- See `knowledge/topics/msvc-probe-build.md`.

## Smoke tests (Wine, local)

- **Wine** (prefix `WINEPREFIX`, default machine-local; override via env) and a **Vulkan-capable driver** for the Wine prefix.
- **Xvfb** (headless display; the smokes start one and log under `LOGDIR`).
- **ImageMagick `import`** (menu screenshots; `scripts/smoke_gtr2_ui_wine.sh` requires it).
- Game installs (read-only) or the writable test copies above.
- All smoke scripts accept `--mode quick|normal|full`, `--root`, `--dist`, `--wine`, `--display`, `--jobs`, `--nice`, `--ionice`, `--timeout`. The game root also comes from the `ROOT` environment variable and the logs from `LOGDIR`; `--root`/`--wine` win over their defaults, and a `--wine` path that does not exist fails immediately (`wine not found: …`).

## Packaging / release

- **Python 3** (zip creation) and **sha256sum** (checksums) — used by `scripts/package_*_release.sh`, `scripts/release_provenance.sh`, `scripts/verify_release_artifact.sh`.
- A clean git tree for release packaging (a dirty tree is refused unless `--allow-dirty`).

## Fuzzers and sanitizers (local)

- **The fuzzers always build** with `zig cc` + UndefinedBehaviorSanitizer (`python3 -I tools/{netfuzz,filefuzz}/build.py`); no extra dependency beyond `ziglang` itself.
- **libFuzzer** (`--libfuzzer`, the configuration `build-check.yml` runs): needs a **clang** binary. This host has no installed `clang` (only `clangd`/`clang-check`) and no root — **but `scripts/fetch_fuzzclang.sh` fetches one rootlessly** with `dnf download` (clang + clang-libs + llvm-libs + compiler-rt, extracted to `build/clang`, SHA-256 in its `MANIFEST.txt`, canary = a libFuzzer target that must build and run): with it on `build/clang`, `ci_preflight.sh` runs **both libFuzzer steps locally** (Z2 measured: netfuzz 348k runs/61 s, filefuzz 847k/61 s). Without it, the preflight **skips those two steps** with that reason rather than failing; `zig cc -fsanitize=fuzzer` is not a substitute (it links zig's own fuzzer, which fails here on `runner_stop_input_poller`).
- **AddressSanitizer** (`--asan`): needs **gcc** plus the runtime libraries that `scripts/fetch_sanitizers.sh` fetches **without root** (`dnf download` or `yumdownloader` + `rpm2cpio`) into `build/sanitizers/` (gitignored; package SHA-256s recorded in its `MANIFEST.txt`). Run it **once per host** — it finishes in a few seconds and proves itself with a planted heap overflow that AddressSanitizer must catch. Override the location with `OPENGTR2_SANITIZERS` (a directory holding `libasan.so`/`libubsan.so`). With the runtimes present, `ci_preflight.sh --mode normal|full` runs **both fuzzers under ASan+UBSan**; without them it skips with the script's name as the reason. This is the local half of CI's AddressSanitizer coverage (docs/MISSION.md V5).
- **valgrind** (where installed) can run the standalone fuzz targets as a third option; it is not wired into the preflight.

## End users of the release zip

- **Windows 10/11 x64** with a **Vulkan-capable GPU/driver**. The MSVC build links the CRT statically (no `MSVCR*.dll`); `SDL3.dll` and the glslang/SPIRV-Tools DLLs (zig-built, dynamically loaded) ship in the zip. **`open-gtr2-win64.zip` additionally ships FFmpeg's `avcodec-61.dll`, `avformat-61.dll`, `avutil-59.dll`** (LGPL — Bink video playback; the exe imports them, so deleting them breaks that build's video); **`open-gtr2-win64-msvc.zip` ships no FFmpeg** (its player is `bink_none` — no video). Native Windows validation is pending — see `docs/WINDOWS_RELEASE.md`.
- **Install path:** the package runs from any directory, **including paths with spaces and non-ASCII characters** — verified 2026-12-11 by extracting `open-gtr2-win64-msvc.zip` to `…/extract/l5 pätch/ünïcode-测试` and running the RF1 and GTR2 quick smokes from there (both PASS: `crash-track=0` / `4`, `player-crash=0`, `green=1`). The one path that must stay relative to `rfpc.exe` is `run/cache/spirv`, the shipped shader cache — the MSVC-built exe cannot compile shaders at runtime, so moving or deleting it leaves a blank window (`CAPABILITIES.md`).

## Optional / useful local references

- **Codex CLI, Bash, `flock`, and `ps` (planner-worker automation only)** — the tracked
  `scripts/planner_worker_loop.sh` resumes two user-configured Codex sessions, serializes loop
  instances with a Git-common-dir lock, and records local role reports under the user's state dir.
  Session IDs stay in a mode-0600 file outside the repository; setup and handoff behavior are in
  `docs/PLANNER_WORKER_LOOP.md`.
- GTR2 install/corpus (e.g. `/home/agentshare/gtr2` currently empty; other GTR2 corpora may exist elsewhere on the system) — for format/behavior verification.
- `/home/agentshare/isimotor` ISI tool/doc repos (rfactortools, ISI-Documentation-Archive, etc.).
- `/home/agentshare/gtr2.1` (GTR2 decomp/rebuild research) — reference only; **not** a clean-room source to copy code from.
- **Host gcc/cc** — optional fallback for `tools/simtest/build.sh` (the physics harness): zig/clang 21.1.0's frontend crashes on `mbody.c`, and the script then retries with the host compiler.

## Environment notes

- **Resource limits — check before heavy launches:** run `scripts/check_limits.sh` (seconds; exits 1 below 10% headroom) before builds, release chains, sweeps or anything that forks/threads a lot. The per-user ceiling is `RLIMIT_NPROC`, set in `/etc/security/limits.conf` for the `agent` group: **was soft 500 / hard 1000, raised by the user to soft 1024 / hard 2048 on 2026-12-13** — but `pam_limits` applies it at the *next login session*, so a session started before the edit keeps the old values until it restarts (measured: the harness chain still ran 500/1000 after the edit, and the sweep reached **485/500**, breaking a harness spawn). Linux charges *threads* against it (a racing `rfpc.exe` ≈100 tasks with its wine helpers), so both smoke scripts now **self-raise soft → hard at startup** (`ulimit -u "$(ulimit -H -u)"` — no root needed), which covers a pre-edit session; the signatures of getting it wrong are `can't start new thread` and `fork: Resource temporarily unavailable` (incident, probe and method in `docs/AGENT_EXECUTION_DISCIPLINE.md` §13). The check prints a **safe `--jobs`** derived from the budget.
- **Temp/scratch: follow the standard `TMPDIR`, empty or unset → `/tmp`.** Never hard-wire a location into
  tooling. Per-run directories are `mktemp -d "${TMPDIR:-/tmp}/<name>.XXXXXX"`; persistent machine-local state
  (writable game copies, evidence, Wine prefixes, kept build inputs) lives in the scratch root
  **`${TMPDIR:-/tmp}/open-gtr2`**, which `scripts/lib_scratch.sh` creates `0700` and ownership-validates on
  every use (override with `OPENGTR2_SCRATCH`). Two caveats of this host: `/tmp` is a **shared 64 GB mount**
  whose contents `systemd-tmpfiles` reaps **after 10 days** — acceptance-critical evidence is copied into the
  repo or `../` in the same task — and the name `/tmp/opencode` itself already belongs to another account,
  which is why the root is project-specific rather than a generic `mktemp` name.
- **`/tmp` is shared with other users and has a fixed maximum size — treat both as hard constraints.**
  **Respect the ceiling:** `scripts/check_limits.sh` prints the mount's used/free and the state root against
  the soft 32 / hard 64 GiB policy, so run it before a heavy launch (it exits 1 when the mount is ≥90 % full
  or the state root is over the hard limit). **Clean as you go:** `open_gtr2_gc` (in `lib_scratch.sh`) removes
  this uid's abandoned per-run directories — the MSVC builds call it automatically, and the SDK7 extractor
  drops its ~1 GiB of cab intermediates on exit. **Check before writing:** `open_gtr2_check_free <bytes>
  [label]` is a pre-flight used by all three smokes, both MSVC builds and the SDK7 extractor; it refuses with
  an actionable message (need, free, capacity, what to clean) instead of dying mid-run. **Graceful ENOSPC:**
  running out of space is a normal, recoverable condition — stop, delete your own stale files, resume; never
  leave a half-written tree and never delete another account's data to make room. Because the filesystem is
  shared, **every temporary file and directory must get a secure random name from `mktemp`** (the state root
  is the single exception: fixed name, `0700`, owner-validated, because citations must resolve).
- Tooling we add should use relative paths by default so the repo is movable/shareable; any unavoidable hard-wired path must be documented (the machine-local defaults above are the known exceptions).
