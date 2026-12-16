# Contributing to Open-GTR2

Thank you for your interest. Open-GTR2 is a **modified version of Open-rFactor** targeting GTR 2; it is developed in
this repository and takes contributions the way below. (Upstream Open-rFactor itself takes no pull requests — its
policy is [its own CONTRIBUTING](https://github.com/retromodding90/Open-rFactor/blob/main/docs/CONTRIBUTING.md) — and
nothing here speaks for it.)

What helps, in the order it helps:

- **Report a problem** with the issue forms: a **Bug** (the version, your `log.txt`, your machine) or a
  **Difference with the real game** (evidence from the real game — a video, telemetry, a screenshot — and what the
  port does instead). Never attach a file of the game, nor anything taken from one, and never paste decompiled code
  or disassembly.
- **Report a security flaw privately**, never in an issue: [SECURITY.md](../SECURITY.md).
- **Open a pull request** — see below.

## Pull requests

Issues are welcome and so are pull requests. For anything that changes the game's **behaviour**, open an issue first
and say what evidence decides it; that saves a review from being a debate about facts. Fixes to the build, the tools,
the documentation and the tests can go straight in.

A pull request should:

1. pass every check in [Required checks](#required-checks) locally, with the output in the description;
2. keep the clean-room rule ([Clean room (non-negotiable)](#clean-room-non-negotiable));
3. follow [NOTICE](../NOTICE)'s rule on the project's name ([Licence and the project's name](#licence-and-the-projects-name));
4. say in its message **what changed and why**, and cite the evidence for a behaviour claim (a specification section,
   a recording, a log line) the way `knowledge/SOURCES.md` does.

## Clean room (non-negotiable)

- **No original game code, assets, or decompiled output** enters this repository — not from GTR 2, rFactor 1, or any
  local decompilation project. Behaviour is derived from observable evidence only: file formats, the game's own logs,
  telemetry, recordings, published specifications.
- **Game installs stay read-only.** The port reads the player's own legally obtained copy; nothing of it is
  redistributed, and no game asset is ever committed.
- **Addresses of the game's executables live in `docs/specs/exe_map.md`, never in the code.** A comment says in words
  what the game does; `tools/code_quality.py` fails the build on an address left in a comment (figures
  `exe_addresses`, `exe_map_names`).

## Licence and the project's name

- The code is **MPL-2.0** and `docs/` + `knowledge/` are **CC BY-SA 4.0** (a file may say otherwise —
  [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md)). Every file carries an `SPDX-License-Identifier` line; add one
  to a new file.
- [NOTICE](../NOTICE) has the rule on the project's name: this is **Open-GTR2**, a modified version, never a release
  of Open-rFactor, and `game/project.h`'s `PROJECT_MODIFIED` is what makes every run's log say so. A contribution
  keeps upstream's copyright lines in the files that carry them.

## Building and checking

- **Linux (zig):** `./scripts/build_pc_linux.sh --jobs N` — builds the PC target locally.
- **Windows x64:** `./scripts/build_pc_msvc_full.sh --mode normal --jobs 4 --out dist/rfpc_msvc` (pure MSVC; the zig
  cross-build and the packaging chain are in [docs/WINDOWS_RELEASE.md](WINDOWS_RELEASE.md)).
- **Releases:** `./scripts/make_release.sh` builds and packages both zips, then
  `./scripts/verify_release_artifact.sh` checks them against the commit they claim.
- **Everything in one command:** `python3 -I tools/check_all.py [--mode quick|normal|full] [--root DIR]` runs the builds, the checks that need no
  file of the game, then the physics bench and the smoke run where an rFactor 1 installation is available
  ([docs/ARCHITECTURE.md](ARCHITECTURE.md), "The checks in one command"). Each part is skipped with its reason where
  the machine cannot run it.

Before changing the game's behaviour, the physics bench (`tools/simtest/README.md`) and the smoke run
(`tools/smoke.py`) give the references to compare with: the same inputs give the same race, down to the byte, with any
number of worker threads.

## Required checks

Run these before opening a pull request; each is quick enough to run every time.

| Check | Command | Budget |
|---|---|---|
| Everything GitHub runs | `./scripts/ci_preflight.sh --mode quick` (add `--mode normal` before a release-impacting change) | ≤60 s quick |
| Docs, links, consistency | `python3 scripts/check_docs.py --mode full` | seconds |
| Proprietary/binary guard (runs on every commit too) | `./scripts/check_tracked_assets.sh` | ~1 s |
| Code readability figures | `python3 -I tools/code_quality.py --check --base origin/main` | seconds |
| Race smoke, rFactor 1 | `./scripts/smoke_rf1_wine.sh --mode quick --dist dist/rfpc --timeout 150` | ~3 min |
| Race smoke, GTR 2 | `./scripts/smoke_gtr2_wine.sh --mode normal --dist dist/rfpc --timeout 150 --jobs 1` (the gate protocol — **serial**; without `--jobs 1` the script defaults to `nproc` concurrency, a different configuration than the gate) | ~5 min |
| Menus | `./scripts/smoke_gtr2_ui_wine.sh --mode quick --dist dist/rfpc` | ~1 min |

The smokes need a Wine prefix and writable copies of the player's installations; `scripts/ci_preflight.sh` and the
smokes take `--nice`/`--ionice` and never modify an installation. `tools/doc_refs.py` needs Python ≥ 3.11 while the
build and fuzz steps need the interpreter `ziglang` is installed into — `ci_preflight.sh` picks each itself
([DEPENDENCIES.md](../DEPENDENCIES.md)).

## The checks GitHub runs

Both workflows run without any file of the game and without any secret (`.github/workflows/`):

- **Build check** (`build-check.yml`, Linux, every push and pull request): `tools/check_build.py` compiles the common
  code and the physics harness with zig cc, the Python tools compile, `tools/doc_refs.py` finds every reference to the
  manuals' headings, and `tools/code_quality.py` keeps the readability figures from going up. The fuzzers
  (`tools/netfuzz`, `tools/filefuzz`) run too. Locally: `./scripts/ci_preflight.sh --mode normal`.
- **PC build** (`build-pc.yml`, Windows, `workflow_dispatch` and on changes to what the PC build reads): `tools/ci_pc.py`
  builds `rfpc.exe` the way `platforms/pc/build_pc.ps1` does, with zig cc, Ninja and CMake at fixed versions, SDL3,
  zlib and FFmpeg checked by their SHA-256, and the Vulkan SDK's headers and `glslang.dll` at the SDK's version. Any
  warning fails it. The same on a Windows machine: `python -I tools/ci_pc.py vulkan-sdk <dir>`, then
  `python -I tools/ci_pc.py build --vulkan-sdk <dir>`.

Two drifts to know: `ci_preflight.sh` runs **more** than `build-check.yml` (it adds `check_docs` and the
proprietary/binary guard), and locally it uses the host's interpreter versions where CI pins Python 3.12 and
`ziglang==0.16.0` (the zlib/Lua downloads are SHA-256-pinned on **both** sides since 2026-12-15 — preflight
fetches them itself, from the workflow's URLs, when no build has populated them yet). **`build-pc.yml` has no local equivalent** — on a Linux host
nothing gates the PC build here; that path stays with a Windows machine (`tools/ci_pc.py`) and is tracked as
external item U3.

A run that fails is a task, not a shrug: read the step's log, fix it, and record what you found.

## Support

Open-GTR2 is free and non-commercial: nothing is sold, and supporting it unlocks nothing in the game. If you enjoy
it, [the author's support page](https://www.shovas.ca/wiki/Support) (linked from [README.md](../README.md), "Support
My Work") is where to say thank you. Upstream Open-rFactor's own
[Patreon](https://www.patreon.com/cw/RetroModding) supports **that** project and its author, not this one.
