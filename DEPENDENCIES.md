# Dependencies

What is needed to work with this repository, and what is optional. This repo is currently a documentation/bootstrap scaffold (no build scripts yet).

## Required (current)

- **Git** — repository is versioned with git.
  - After clone, enable repo hooks: `git config core.hooksPath .githooks` (codifies git push policy gate) or run `./scripts/bootstrap.sh`.
- **Python 3** — runs repo tooling (`scripts/check_docs.py`).
- **Local reference checkout: `../Open-rFactor`** — primary code/reference base for this port. Expected to be the Open-rFactor git repo (`https://github.com/retromodding90/Open-rFactor`). Documented in `docs/OPEN_RFACTOR.md`.
- **Local shared resources: `/home/agentshare`** — local read-only reference materials (GTR2 tools/docs/decomp projects). Documented in `docs/AGENTSHARE.md`. Hard-wired local path; if your environment differs, update references/docs accordingly.
- **Local ISI-motor asset library: `../isimotor`** — symlink to external mount (`/sb4tbusb/agent-assets/isimotor`) containing ISI-family game installs, tools, and modding docs. Documented in `docs/ISIMOTOR.md`. Machine-local/not portable; read-only.

## Required for future PC engine builds (inherited from Open-rFactor; not yet wired here)

These apply when Open-GTR2 adopts Open-rFactor's PC build:

- **Windows 10/11 x64** (Open-rFactor PC build target).
- **Python 3** with packages: `ziglang==0.16.0`, `ninja`.
- **CMake >= 3.25**.
- **Vulkan SDK** (headers + `glslang.dll`); `VULKAN_SDK` env var (Open-rFactor default: `C:\VulkanSDK\1.4.363.1`).
- **Git for Windows** (`sh`) for FFmpeg configure during first build.
- A **legally owned GTR2 installation** (future runtime target). Open-rFactor requires a user-owned rFactor 1 install and reads it without modifying it; Open-GTR2 will follow the same read-only model.

## For the pure-MSVC probe build (local, optional)

- **MSVC 14.52** (Hostx64/x64 `cl/link/lib`), **VS2010 VC** and **Windows SDK 7.1** headers/libs, the SDK's x64 import libs, and **Wine**. Used by `scripts/build_pc_msvc_full.sh`; paths are overridable with `VS2010_ROOT`, `SDK7_X64_LIBS`, `MSVC14_ROOT`, `WINE`, `WINEPREFIX`. See `knowledge/topics/msvc-probe-build.md`.

## Optional / useful local references

- GTR2 install/corpus (e.g. `/home/agentshare/gtr2` currently empty; other GTR2 corpora may exist elsewhere on the system) — for format/behavior verification.
- `/home/agentshare/isimotor` ISI tool/doc repos (rfactortools, ISI-Documentation-Archive, etc.).
- `/home/agentshare/gtr2.1` (GTR2 decomp/rebuild research) — reference only; **not** a clean-room source to copy code from.

## Environment notes

- Prefer `$HOME/tmp/opencode` for temp/scratch (pre-created, approved). Do not hard-wire `/tmp` assumptions into tooling.
- Tooling we add should use relative paths by default so the repo is movable/shareable; any unavoidable hard-wired path must be documented.
