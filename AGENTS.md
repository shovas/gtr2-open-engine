# AGENTS.md (Open-GTR2)

## What this repo is
- Clean-room **Open-GTR2** project: a port of `../Open-rFactor` targeting GTR2 (ISI/SimBin 2006), not rFactor 1. Engine source, build/package scripts, and Wine-validated artifacts exist; this is no longer a doc-only scaffold.
- Current state: the Open-rFactor **0.8.1 rebase is complete**; RF1/GTR2 race and drive smokes pass on both builds; GTR2 menus/profile flow load and the click-through reaches a race; both release packages build, verify from HEAD and were **pushed through `f435fdd`** (release mission closed at `23394cd`: gates 1/2/3/5/6 re-evidenced there, gate 4 recorded external, un-redacted backups deleted; **workstream W then completed the roster** - all 34 tracks and all 145 cars raced, zero defects - later **force-pushed as the scrubbed line** (2026-12-14, objective-approved); commits accumulate between explicit push requests). **CI is green locally** (`./scripts/ci_preflight.sh --mode normal`, every step `build-check.yml` runs; the two libFuzzer steps need clang — `scripts/fetch_fuzzclang.sh` provides it rootless (Z2)). Completed: workstreams Q1–Q6, R1–R7+R9+R10 (the account name is out of the tree *and* its history), S1–S8 (incl. S6's 34-track sweep), T1–T5, V1–V8, **W1–W15**. **Now open: workstreams X–AD** — the next-steps plan in `docs/MISSION.md` (X findings, Y GTR2 fidelity/content, Z verification parity, AA multiplayer, AB records currency, AC tooling, AD round-2 findings). **Closed or deferred by user decision — do not attempt:** **Q7** (GitHub is a git remote only); **R8** — NOTE (user, 2026-12-13): GitHub will not be available in the foreseeable future; do not attempt anything that needs a GitHub account (no Actions, no repository settings, no `gh`; pushing needs its own **fresh** explicit request under the Git policy below); **U1–U3** — NOTE (user, 2026-12-13): no Windows environment will be provided for testing for now; **tagging** — shelved by user decision 2026-12-14 (no tag, no `VERSION` bump).
- Read first: `README.md`, `docs/OPEN_RFACTOR.md`, `docs/AGENTSHARE.md`, `docs/ISIMOTOR.md`, then `knowledge/INDEX.md` for topic lookup.
- Before beginning work, read and follow `docs/AGENT_EXECUTION_DISCIPLINE.md`. Its requirements apply continuously throughout planning, investigation, implementation, testing, and strategic reassessment.
- **Current mission/plan (source of truth): [`docs/MISSION.md`](docs/MISSION.md)** — the active objective, the acceptance gates, the evidenced state, and the detailed task plan in **workstreams X–AD** (X investigation-findings remediation, Y GTR2 fidelity & content gaps, Z verification parity & depth, AA multiplayer verification, AB records & documentation currency, AC tooling improvements, AD second-round findings). Workstreams **A–W are complete**; their history is in `docs/MISSION_ARCHIVE.md`. Read `docs/MISSION.md` at session start, work its tasks in priority/dependency order, keep status and evidence current, and never mark the mission complete until every **acceptance** gate is met or **explicitly** recorded as an external/manual blocker. For a standing objective, `docs/MISSION.md` is the plan to continue from: update it first when the plan changes, then execute it task by task.

## Non-negotiable constraints
- **Clean-room only.** Do not copy original game code/assets or decompiled original-binary output into this repo (including from `/home/agentshare/gtr2.1`). Behavior must be justified by observable evidence/formats from legally owned copies.
- **Read-only game installs.** Never modify or redistribute rFactor/GTR2 installation assets.
- **Relative paths by default — never a machine-absolute path in a tracked file.** Tooling/content must be movable/shareable; express machine-local paths as **`${TMPDIR:-/tmp}/xxx`** for scratch/temp (the standard `TMPDIR`, empty or unset → `/tmp`) and **`$HOME/xxx`** (or `<account>` for other homes) for anything that genuinely lives in a home: hardcoded paths leak into history (multiple scrubs, R10 + 2026-12-14); an unavoidable absolute path goes in end-user docs only (discipline §14).
  - Known local exceptions (documented): reference repos/resources at `../Open-rFactor`, `/home/agentshare`, and `../isimotor` (symlink to external mount; machine-local, not portable).

## Local references (read-only)
- `../Open-rFactor` — parent engine (GPL-3.0-or-later, see its `LICENSE`/`NOTICE`). Use as implementation reference.
- `/home/agentshare` — local GTR2/ISI material (docs, tools, decomp/research). See `docs/AGENTSHARE.md`.
- `../isimotor` — local ISI-motor asset library (game installs/tools/docs; external mount symlink). See `docs/ISIMOTOR.md`.
- **Most pertinent game folders:** `../isimotor/GTR2Steam` (primary GTR2 target) and `../isimotor/RF1Vanilla` (rFactor 1 reference). Writable test copies already exist under `${TMPDIR:-/tmp}/open-gtr2/game-installs/`; keep originals read-only and never commit game assets.

## Commands / verification (current)
- Bootstrap local hooks: `./scripts/bootstrap.sh`
- Doc checks: `python3 scripts/check_docs.py --mode quick|normal|full` (default `normal`; applies `nice`/`ionice` defaults, reports elapsed/max RSS).
- For Open-rFactor build/check commands (Windows/PC): see `docs/OPEN_RFACTOR.md` (source of truth: `../Open-rFactor/README.md`, `platforms/pc/build_pc.ps1`, `tools/ci_pc.py`).
- CI preflight (the steps GitHub runs): `./scripts/ci_preflight.sh --mode quick|normal|full` (default `quick` ≤60 s; run `normal` before a release-impacting change). Needs `python3` **with `ziglang`** for the build/fuzz steps and **Python ≥3.11** for `doc_refs.py` (CI uses 3.12) — on a host where those are different interpreters the script picks each one itself.
- Sanity suite (the Phase-1+2 capability checks as one command): `./scripts/sanity.sh --mode quick|normal|full` (default `normal`; quick = git/docs/guard/backups/remote/fuzzclang canary + build + RF1 serial + GTR2 2-car slot + UI + `check_all quick` — a minutes-long capability suite, the documented exception to the ≤60 s quick rule; `normal` adds `ci_preflight normal`; `full` adds `make_release` + both-zip verifies + MSVC + `check_all normal`).
- MSVC build: `./scripts/build_pc_msvc_full.sh --mode normal --jobs 4 --out dist/rfpc_msvc` (stages a runnable dist; per-object logs under `${TMPDIR:-/tmp}/msvc-full.*/objlogs/`, a random `mktemp -d` work dir).
- Wine smokes: `./scripts/smoke_rf1_wine.sh --mode quick --dist dist/rfpc --timeout 150` and the GTR2 equivalent; **the GTR2 gate is `--mode normal --timeout 150 --jobs 1`** (`CRASH_LOOP=25` is calibrated for it). One case at a time stays the documented protocol; concurrent runs used to freeze one case (the shared X display + default focus pause, task S8) and are now safe since **V6** — one X display and one wine prefix **per slot** (both smoke scripts; the roster tooling moved prefixes per-slot in `bcd2c62` and RF1 followed on 2026-12-15, validated 3/3 twice at the gate protocol).
- Package/verify: `./scripts/package_msvc_release.sh` or `./scripts/package_win64_release.sh`; then `sha256sum -c dist/*.SHA256SUMS.txt`.
- Quick sanity after edits: `git status`, `python3 scripts/check_docs.py --mode quick`, and `scripts/check_tracked_assets.sh` (the proprietary/binary guard — it also runs on every commit via `.githooks/pre-commit` and in `ci_preflight.sh`).

## When adding tooling/code (apply from day 1)
- Prefer small, deterministic, evidence-backed changes; keep port additions explicit (Open-rFactor uses `game/port.h`-style named toggles).
- Use relative paths in scripts/tools; accept explicit path args/env overrides for external locations.
- Add `--jobs=N` for parallel work (default = physical CPU cores; do not cap max). Apply `nice`/`ionice` controls (`--nice`, default 10; `--ionice`, default 3/idle) where supported.
- Add continuous logging for long-running tools (realtime progress; ≤1 line/sec/channel) and benchmarking (wall time, CPU, max RSS, IO/throughput as applicable).
- Keep outputs reproducible/stable; avoid timestamps/random ordering in generated artifacts except explicit logs/reports.

## Project documentation (maintain; accuracy is part of completion)
- `CHANGES.md`: newest-first timestamped (`YYYY-MM-DD HH:MM:SS ±HHMM`) release-note-ready additions/improvements/fixes/removals/breaking changes; user-visible outcomes, not dev activity. Preserve history; correct inaccuracies explicitly. Omit doc housekeeping unless meaningful to users.
- `FEATURES.md`: brief implemented user-facing features/value, ordered by user relevance; no implementation detail/exhaustive capability lists.
- `CAPABILITIES.md`: detailed actual technical operations/behaviors, including scope, limitations, prerequisites.
- `DEPENDENCIES.md`: required/optional external software/libs/tools/projects/services/files/dirs; acquisition/install/config and relevant versions/compatibility; omit standard components unless relevant.
- After meaningful functionality/requirement/behavior change, review/update only impacted docs. Distinguish implemented/experimental/partial/unsupported/planned; never imply unverified support. Keep terms/claims/versions/limits consistent.

## Reference knowledge
Maintain persistent project memory in `knowledge/` for fresh sessions and other agents:
- `INDEX.md`: master discovery index by topics, terminology, keywords, aliases, concepts, use cases and links to details/sources.
- `SUMMARY.md`: key knowledge, findings, principles, capabilities and limitations.
- `SOURCES.md`: source paths, descriptions, subjects, authority, applicable versions and indexing status.
- `topics/`: subject findings, technical details, relationships, cross-references and exact source locations.
- `CHANGELOG.md`: significant additions, corrections and updates.

At every substantive task's start, consult `knowledge/INDEX.md`; identify direct, synonymous, indirect and adjacent relevant topics; read relevant summaries/topic docs, then original sources for authoritative details, implementation, verification or deeper understanding. Never rely solely on memory or summaries when originals are available. Use targeted search and partial reads; do not load whole collections unnecessarily.

Index each subject's contents, terminology/synonyms, related concepts, usefulness and applicable tasks/problems; exact source paths plus sections/pages/symbols/functions/offsets; findings, principles, specifications, implications, cross-references, limitations, contradictions, uncertainties and open questions. Distinguish source facts from interpretation, hypotheses and experimental results. Preserve retrieval context without duplicating sources.

Whenever discovering, examining, understanding or applying sources, update affected indexes/docs, capture findings, links and new applications, correct stale claims and identify unindexed material. Periodically detect additions/changes/moves/removals via deterministic scripts, manifests, timestamps or hashes; reindex only affected material. Report actual examination depth; never falsely mark complete.

Use hierarchical progressive disclosure: target AGENTS.md <=8 KiB (soft limit, warn only), master indexes <=16 KiB (soft limit, warn only); split details by subject, retrieve selectively, avoid large automatic imports, duplication and verbosity. Separate volatile knowledge from stable instructions for prompt caching. Optimize discoverability, retrieval precision, context and maintainability, not total documentation size. Avoid repeated discovery and speculative reasoning.

## Problem solving / tooling defaults
- Own problems end-to-end (investigate -> implement -> verify). Prefer correct, measurable, simple/robust solutions; verify with tests/measurements/evidence.
- Throttle routine progress logs to <=1/sec (errors/state changes immediate). Parallelize independent work.
- **Waiting for long-running work:** start it with `background: true`, confirm **once** from its first log lines that it launched correctly, then **end the turn — the `<background-result>` completion notification is what resumes you with the output**; never `sleep` or poll to wait, and never split a dependent chain across turns. The wait traps actually hit here (bare `wait` hanging on Xvfb, SIGPIPE from filtering pipes, `pgrep -f` self-match, tools that print only at the end) are documented in `docs/AGENT_EXECUTION_DISCIPLINE.md` §13.
- Expose `--jobs=N` where useful (default physical CPU cores; no arbitrary max). Default `nice` 10 and `ionice` class 3 (idle); expose `--nice=N`/`--ionice=N` overrides where applicable. Report unsupported platform cases.
- **Scratch root and its limits (2026-12-15: temp/scratch moved back to `/tmp`):** everything machine-local lives under **`${TMPDIR:-/tmp}/open-gtr2`** — `TMPDIR` empty or unset means `/tmp/open-gtr2`. Derive it through `scripts/lib_scratch.sh` (`open_gtr2_scratch` for state; `open_gtr2_tmpdir`/`mktemp -d "${TMPDIR:-/tmp}/<name>.XXXXXX"` for per-run work); never hard-wire `/tmp` or `$HOME/tmp` into tooling. **The limits apply to that root:** soft 32 GB → begin reviewing it for what can be safely deleted and what should be moved to a more permanent directory (very small files to the repo, other assets to the project's `../` directory); hard 64 GB → STOP everything and review it immediately, same policy. Two host facts: `/tmp` is a **shared 64 GB mount** (a repeat of the 192 GB incident would hurt the other accounts, not just us) and `systemd-tmpfiles` **deletes anything in it older than 10 days** — with no root here to exempt paths, acceptance-critical evidence must be copied into the repo or `../` in the same task that produces it.
- Benchmark material tools (elapsed time; for material jobs peak memory + storage I/O) without disproportionate overhead.
- Recurring automation/tests must support `--mode quick|normal|full` (default normal; documented exception: `ci_preflight.sh` defaults to `quick` ≤60 s): quick ≤60s (prefer ≤10s) targeted smoke/changed-path checks; normal ≤5min broader regression/integration; full comprehensive only on explicit user request (never hooks/commits/pre-push/fallback). Report coverage/duration/results; never auto-escalate.
- Optimize by evidence: architecture -> algorithms -> data structures/layout -> implementation -> micro-optimizations; measure before/after, keep only proven net wins.
- Prefer project-relative paths/configurable args/env vars; no hardcoded machine-specific absolute paths in reusable tooling. Document required external/fixed paths and overrides.

## Git policy
- Commit after each user prompt that changes files (when Git exists). Do not create an empty commit when a prompt changes no files.
- History is for auditing/recovery: do not defer a commit over possible mistakes; fix with a follow-up commit or `git revert`.
- **Committing is always allowed** — commit after every user prompt that changes files, in logical slices.
- **Never push automatically — force pushes included (the same gate).** A push needs a **new, fresh, explicit instruction in the current prompt**. Nothing else counts: not a previous prompt, not "the work is finished", not a release or packaging step, not a green check, not an implied intent, not a standing permission. **A prompt that does not mention pushing does not authorise a push**, and approval never carries over from one prompt to the next.
- `.githooks/pre-push` enforces this mechanically: it prints the commit count and **refuses the push unless `OPENGTR2_PUSH_OK=1` is in the environment** — set only in response to that explicit request, immediately before `OPENGTR2_PUSH_OK=1 git push`. No interactive approval is needed once the request exists. Hooks path: `git config core.hooksPath .githooks`.
- After a push, report the number of commits pushed.
- Rewrite history only when the user explicitly asks.
- Never commit game assets, binaries from proprietary installs, or secrets.
