# AGENTS.md (Open-GTR2)

## What this repo is
- Bootstrap repo for **Open-GTR2**: a planned clean-room port of `../Open-rFactor` targeting GTR2 (ISI/SimBin 2006), not rFactor 1.
- Current state: documentation/scaffold only. No engine source/build scripts here yet.
- Read first: `README.md`, `docs/OPEN_RFACTOR.md`, `docs/AGENTSHARE.md`.

## Non-negotiable constraints
- **Clean-room only.** Do not copy original game code/assets or decompiled original-binary output into this repo (including from `/home/agentshare/gtr2.1`). Behavior must be justified by observable evidence/formats from legally owned copies.
- **Read-only game installs.** Never modify or redistribute rFactor/GTR2 installation assets.
- **Relative paths by default.** Tooling/content must be movable/shareable; avoid hard-wired absolute paths. If an absolute path is unavoidable, document it in end-user docs.
  - Known local exceptions (documented): reference repos/resources at `../Open-rFactor` and `/home/agentshare` (machine-local, not portable).

## Local references (read-only)
- `../Open-rFactor` — parent engine (GPL-3.0-or-later, see its `LICENSE`/`NOTICE`). Use as implementation reference.
- `/home/agentshare` — local GTR2/ISI material (docs, tools, decomp/research). See `docs/AGENTSHARE.md` for the map and caution notes.

## Commands / verification (current)
- No build/test commands in this repo yet.
- For Open-rFactor build/check commands (Windows/PC): see `docs/OPEN_RFACTOR.md` (source of truth: `../Open-rFactor/README.md`, `platforms/pc/build_pc.ps1`, `tools/ci_pc.py`).
- Quick sanity after edits: `git status` and review Markdown links/paths.

## When adding tooling/code (apply from day 1)
- Prefer small, deterministic, evidence-backed changes; keep port additions explicit (Open-rFactor uses `game/port.h`-style named toggles).
- Use relative paths in scripts/tools; accept explicit path args/env overrides for external locations.
- Add `--jobs=N` for parallel work (default = physical CPU cores; do not cap max). Apply `nice`/`ionice` controls (`--nice`, default 10; `--ionice`, default 3/idle) where supported.
- Add continuous logging for long-running tools (realtime progress; no more than 1 log line/sec per channel) and benchmarking (wall time, CPU, max RSS, IO/throughput as applicable).
- Keep outputs reproducible/stable; avoid timestamps/random ordering in generated artifacts except explicit logs/reports.

## End-user docs to maintain
- `CHANGES.md` — newest-first, timestamped entries (release-notes source).
- `FEATURES.md` — brief user-facing feature overview.
- `CAPABILITIES.md` — lower-level technical capabilities (possible even if not typical user flow).
- `DEPENDENCIES.md` — required/optional software, repos, folders, and setup notes.
- Update these when user-visible behavior/capabilities/deps change.

## Git policy
- Commit coherent, verified changes locally. Do not push automatically.
- **Push only when the user explicitly requests it in the current prompt.** Previous prompts do not grant future approval.
- No interactive approval required after an explicit push request; `.githooks/pre-push` is the policy gate. Hooks path is configured via `git config core.hooksPath .githooks`.
- Never commit game assets, binaries from proprietary installs, or secrets.
