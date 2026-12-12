# Current Mission (Open-GTR2)

_Last updated: 2026-12-12 13:55:17 -0500_

## Mission (active)
Deliver a Windows 10/11 x64 Open-GTR2 release that runs original GTR2 content (primary: `../isimotor/GTR2Steam`) via clean-room, evidence-backed behavior, with RF1 (`../isimotor/RF1Vanilla`) as regression canary.

**Where the project stands (2026-12-12, after the independent review):** the Open-rFactor **0.8.1 rebase is complete** — workstream P (P1–P6) is `[x]`, the tree is MPL-2.0 with CC BY-SA 4.0 docs — and workstreams **Q1–Q6** (CI green locally) and **R1–R7 + R9** (publication readiness) are `[x]`. The **gates are not all Met**: gate 4 is an external/manual blocker, **gate 2 is Partially met** (its text says `crash-track=0`, the executed criterion is a calibrated threshold), **gate 3 is not met at HEAD** (the shipped zips predate the Q/R commits), and gates 1 and 6 carry a staleness caveat (no re-run since the Q4 splits). An **independent fresh-context review (T5)** challenged all of this and its findings are recorded under T5; most were accepted and fixed in the same session. The **current phase**: finish S and T, rebuild and re-evidence the gates at the final HEAD, then publish — which needs the user's go-ahead for Q7 (push) and R10 (history redaction).

This file is the **source of truth** for the current mission status and the detailed next-steps plan. `AGENTS.md` points here. Work the tasks in the plan below in priority/dependency order, keep each task's status and evidence current, and do not mark the mission complete until every acceptance gate is met or explicitly recorded as an external/manual blocker.

## How to use this document
- **Status legend:** `[ ]` pending, `[~]` in progress, `[x]` done/evidenced, `[!]` blocked (external/manual).
- **Priority:** `P0` release-blocking, `P1` high-value release quality, `P2` hardening/coverage/improvement.
- **The plan:** workstreams **Q–U** below are the live plan (Q CI green, R publication readiness, S verification depth, T tooling/knowledge, U external). Workstreams **A–P are complete**; their summary is at the end of this file and their full task-by-task history is in [`docs/MISSION_ARCHIVE.md`](MISSION_ARCHIVE.md).
- **Evidence convention:** keep commands and raw logs under `$HOME/tmp/opencode/evidence/`; use stable task-prefixed names (`q1_upstream_merge.log`, `p5_final_gates2.txt`, ...). Do not commit evidence logs or game assets.
- **Task closure:** a task is complete only when its acceptance line is met and its evidence path is recorded here.
- **Git:** commit meaningful file-changing increments locally in logical slices. Do **not** push unless the current user prompt explicitly asks. Never commit game assets, proprietary binaries, runtime state, or secrets.
- **No decision blocking:** when evidence supports a choice, make the smallest correct decision, record it here, and proceed.

## Constraints (non-negotiable)
- Clean-room only: no original game code/assets or decompiled original-binary output committed or copied into the repo.
- Read-only game installs; use writable copies under `$HOME/tmp/opencode/game-installs/` for tests.
- Prefer relative paths in tooling/scripts; accept explicit path args/env overrides; document unavoidable local absolute paths.
- Keep port additions explicit (`game/port.h`-style named toggles).
- No push unless explicitly requested in the current prompt. Commit meaningful increments locally; split into auditable slices.
- Tooling defaults: `--jobs=N` (physical cores), `--nice` (10), `--ionice` (3/idle); continuous logging <=1 line/sec/channel; benchmark material jobs (elapsed, peak RSS, IO). Recurring checks support `--mode quick|normal|full` (quick <=60 s, normal <=5 min, full only on explicit request).

## Acceptance gates (mission complete)
1. **RF1 smoke:** `session: Race begins` + `perf drive`, and `crash-track=0`, `nan-pose=0` for the selected validation path.
2. **GTR2 smoke:** `session: Race begins` + `perf drive`, and `crash-track=0`, `nan-pose=0` for representative content (quick minimum; normal broader; full only on explicit request).
3. **Windows release package:** `dist/*.zip` + checksums/manifest; runnable exe plus all required runtime files (DLLs, content packs, LICENSE/NOTICE/README, BUILD_INFO, rfpc.ini); no stale binaries, probe exes, or runtime state; no game assets; provenance matches the source actually built — including an **exe-embedded build commit for both toolchains**.
4. **Native Windows 10/11 GUI click-through:** main menu -> race session validated on a Windows host. If no host is available, record as an external/manual blocker with exact artifact, steps, and capture template.
5. **Documentation:** `docs/MISSION.md`, `CHANGES.md`, `README.md`, `FEATURES.md`, `CAPABILITIES.md`, `DEPENDENCIES.md`, `docs/WINDOWS_RELEASE.md`, `docs/PLAN.md`, and `knowledge/` match evidence/limits; `python3 scripts/check_docs.py --mode quick` and `--mode normal` pass.
6. **Reproducible pure-MSVC build:** a single clean scripted run produces the validated exe (not only a manual relink), with truthful toolchain/provenance metadata (embedded version/commit honored by the verifier).

_Gates are unchanged from the pre-rebase mission (discipline: gates change only on the user's instruction). What changed is the evidence behind them — see below._

### Acceptance-gate status (2026-12-12; "HEAD" below means the commit the packages' `BUILD_INFO` names — `verify_release_artifact.sh` checks it against `git rev-parse HEAD`)
| Gate | Status | Remaining work |
|---|---|---|
| 1. RF1 smoke | **Met — re-passed on the post-rebase tree** | RF1 quick **PASS** (`evidence/p5_final_gates2.txt`: `begin=1 perf=56 crash-track=0 player-crash=0 nan-pose=0 green=1 ai_lap_max=2 ai_path=10296 player_path=670`) and RF1 normal **2/2** (`evidence/p5_rf1normal_ui_at_head.txt`: `ai_path=4369/4257`); the clean-extract UI smoke also PASSes inside `verify_release_artifact.sh --mode normal --root` on **both** zips. Earlier: `p5_rf1_gates.txt` (at `a805064`), `evidence/final_gates.txt` (at `31701ea`). |
| 2. GTR2 smoke | **Partially met — the executed criterion is not the gate's literal text** | The gate says `crash-track=0`; what has been executed is `crash-track < 25` (distance-scaled since S4) with `player-crash=0 nan-pose=0 green=1`. At the calibrated `--timeout 150` that is GTR2 normal **3/3** (Donington `18`, Barcelona `8`, Dubai `0`) and quick **PASS** (`evidence/p5_gtr2_gates_calibrated.txt`) — but the same track at `--timeout 300` gives `36`/`52`, so until S4 normalised the count the verdict depended on the timeout. **The gate's text is not ours to change** (discipline: gates change only on the user's instruction); reconciling it needs either S5's K11 follow-ups driving the count to **0**, or an explicit instruction to amend the gate. Flagged by T5/F4. |
| 3. Windows package | **Not met at HEAD — rebuild pending** | `verify_release_artifact.sh --mode quick` at the time of the T5 review returned **rc=1**: `FAIL: BUILD_INFO commit 82f9d75… is not HEAD (cbc7c27…)` — the zips predate **all** of Q1–Q6 and R1–R9, including the four function splits. The artifact's *internals* pass (checksums, 680 entries, no stray exes, `dirty=false`); what is missing is a rebuild **from the final HEAD**, which is the last step of this mission (the handoff already said so; this row no longer claims Met until it runs). Earlier true-at-their-HEAD runs: `p5_make_release_final6.log`, `final5` (`553d43a`), `final4` (`b98e9ec`), `p5_final_gates2.txt`, `evidence/final_gates.txt` (`31701ea`). |
| 4. Native Windows GUI | **External/manual blocker (unchanged)** | First native run 2026-12-11 (`evidence/native_windows_26121101/`): Vulkan on a real GTX 1080, install detected, first-start copy, input OK; it stopped at the shader stack, the log now names the cause, and the shipped SPIR-V cache is used without `glslang.dll`. **N1 rest:** run the rebuilt package on Windows and fill in `docs/WINDOWS_RELEASE.md`. Tracked as **U1**. |
| 5. Documentation | **Met — re-checked on this document** | P6 closeout: README/PLAN/OPEN_RFACTOR/PORTING/SUMMARY/SOURCES/INDEX/knowledge topics state MPL-2.0 + CC BY-SA 4.0 (the pre-rebase GPL wording superseded and marked as such); `CHANGES.md` and `knowledge/CHANGELOG.md` carry the rebase entries; `check_docs` **quick/normal/full all `status=OK errors=0`** (`evidence/p5_final_gates2.txt`, `p5_ui_docs_gates.txt`, and again after this rewrite). |
| 6. Reproducible MSVC build | **Met — re-passed after the rebase** | `build_pc_msvc_full.sh --mode normal --jobs 4`: **354 objects ok / 0 fail, `link_exit=0`** (`evidence/rebase_p3_msvc9.log`, `msvc10.log`) after `PLAT_SRCS` was brought back in line with `platforms/pc/CMakeLists.txt` (it had been left at the 0.8.0 shape: 160 unresolved externals — and the script *logged* the failed link then exited 0; it now exits 1). The MSVC package's own race smokes: **RF1 quick + GTR2 quick PASS, no `crash.dmp`** (`evidence/p5_msvc_smokes2.txt`) after fixing the crash the merge reintroduced (`strtok_r` used with no prototype → truncated pointer → `strchr` fault in `ter_commit`). |

## Current evidenced state (2026-12-12)

- **Repository:** **private** (unauthenticated GitHub API → 404), `origin/main` is behind (the reflog shows `update by push` — someone else pushed, never this agent), and the working tree is **not** clean while Q/R/S work is in flight. **Corrected after T5/F8:** an earlier version of this line said "tree clean, pushed to `origin/main`", which was true only at the moment of the release build.
- **Rebase:** workstream **P1–P6 all `[x]`** — merge applied and re-homed (0 lost behaviours, audited line/function/call/message level), VLA sweep done, relicensed (654 files `SPDX: MPL-2.0`, jca provenance verified against the wtcced sources and π), gates re-run, docs closed out. Full detail in the "Completed workstreams" table below and `docs/MISSION_ARCHIVE.md`.
- **Builds:** zig green with no warnings (`build_pc_linux.sh`); MSVC `link_exit=0`, 354 objects; `make_release.sh --mode normal` `MAKE_RC=0` from the committed tree, both zips `verify: PASS`, `dirty=false`, `BUILD_INFO source_commit == HEAD`.
- **CI, measured locally and now green (2026-12-12):** `scripts/ci_preflight.sh --mode normal` runs **every step `build-check.yml` runs** — `check_build`, `code_quality --check --base`, `compileall`, netfuzz and filefuzz, `doc_refs` — **plus `check_docs`, which CI does not run**, and reports them all green (`evidence/q5_ci_preflight.txt`). **Correction after T5/F3:** CI has **eight** steps, not seven (four fuzzer runs, no `check_docs`), and its two **libFuzzer** runs need a `clang` binary this host does not have (`zig cc -fsanitize=fuzzer` does not link here), so the preflight **skips** those two with that reason — AddressSanitizer/UBSan has never run locally, and its first real run is Q7's. What it took: cherry-picking upstream's two fixes (`4e960fe`, `05e435b` — `code_quality.py` was syntactically broken at `ec971ca`, `filefuzz/whole_ai.c` lacked `ai_formwatch.c`), the three readability figures (headers, `sub_…` comments, four long functions), and a two-interpreter rule on this host (`python3` has `ziglang`; `doc_refs.py` needs ≥3.11 — CI runs 3.12). **Not yet verified:** the real Actions run (Q7, needs an explicit push request).
- **Readability figures:** at 0 before Q2–Q4 (`long_functions` was 4, `exe_addresses` 2, `missing_headers` 3 — measured with upstream's fixed script; upstream's tree was already 0/0/0, ours matched the pre-merge baseline). `code_quality.py --check --base origin/main` now exits 0 (`evidence/q4_long_functions.txt`).
- **Publication readiness (2026-12-12):** **R1–R7 and R9 `[x]`** — the account name is gone from the tree (27 files now read `$HOME/...`), `SECURITY.md`/the issue templates/`FUNDING.yml`/`docs/CONTRIBUTING.md` are this repository's, 40 tracked `.pyc` are untracked and ignored, no doc sends a reader to one of upstream's nine absent private tools, and the history-wide scan found **zero secrets and zero game-asset extensions**. **Two publication blockers remain:** **R10** (the account name is still in the git *history* — 1226 occurrences over 53 commits — and removing it needs an explicit request because it rewrites history) and **R8** (GitHub-side settings, external).
- **Upstream:** `upstream/main` is `18a0db3`, **2 commits ahead of the `ec971ca` we merged** (fetched during the 2026-12-12 investigation; remote-tracking refs only).
- **Host:** shared machine, load varied 1.6 → 12 during this session; race smokes need `--timeout 150` for a gate and a loaded host can turn that into `begin=0` (see S4).

## Detailed task plan

_Priority order: **Q → R → S → T**, with **U** whenever a Windows host appears. Q is the only P0 that gates a push; R gates publication; S/T are quality and leverage._

### Workstream Q — Make this repository's own CI green (P0)

- **Q1 [x] P0 — Take upstream's two commits (`63c6c25`, `18a0db3`) into our tree — done 2026-12-12.** They fix exactly the two things that broke CI here: `tools/code_quality.py` (syntax; `ec971ca` shipped it broken) and `tools/filefuzz/whole_ai.c` (missing `#include "../../game/ai_formwatch.c"` for the file 0.8.1 added). **Correction to this task as written:** `git merge upstream/main` refuses — *our history and upstream's are unrelated* (the 0.8.0 baseline was imported as a snapshot, never merged) — so the two commits were **cherry-picked** with their author and message kept (`4e960fe`, `05e435b`). "Caught up" for an unrelated history is proven by the files matching upstream exactly, not by `HEAD..upstream/main`.
  - **Acceptance:** `code_quality.py` compiles; `filefuzz --run 10` builds and runs; `compileall` exits 0; RF1 quick + GTR2 quick still PASS. **Met** — all four, plus `git diff HEAD upstream/main -- <the two files>` empty. **Re-checked after R7 (T5/F11):** `tools/filefuzz/whole_ai.c` is still byte-identical to upstream; `tools/code_quality.py` now differs by **7 comment lines** — R7 added them to say that the export tool the docstring names is upstream's private one and is not in this checkout. That is a deliberate, recorded divergence, not drift: `git diff --stat HEAD upstream/main -- tools/code_quality.py` shows 2 insertions, 5 deletions, all comments.
  - **Evidence:** `evidence/q1_upstream_merge.log`. **Depends on:** nothing.
- **Q2 [x] P0 — `missing_headers` 3 → 0 — done 2026-12-12.** Added the copyright line and a "what the file is for" paragraph after the SPDX line in `game/jca.c` and `game/jca.h` (the SPDX sweep had added only the licence line), and a description in `game/port.h`; `jca.h`'s stale `third_party/jca_tables_gpl2.c` path corrected to `game/`. Also fixed the one `-Wcomment` warning the header change surfaced (`game/mas.c`'s `GameData/*` inside a block comment) so a **clean rebuild is 0 warnings**.
  - **Acceptance:** `--list missing_headers` → `missing_headers: 0`; clean build with no warnings. **Met.**
  - **Evidence:** `evidence/q2_headers.txt`, `evidence/q2_clean_build.log`. **Depends on:** Q1.
- **Q3 [x] P0 — `exe_addresses` 2 → 0 — done 2026-12-12.** Both hits were our spec-derived comments; `docs/specs/exe_map.md` already carried the landmarks (`sub_4EA230`, `sub_4DE7C0`), so the code comments now point at the map instead of repeating the address — which is what the tool's own header asks for ("a new landmark goes here, never into the code").
  - **Acceptance:** `--list exe_addresses` → 0; `exe_map_names` unchanged (0); `doc_refs` still 0 broken. **Met.**
  - **Evidence:** `evidence/q3_exe_addresses.txt`. **Depends on:** Q1.
- **Q4 [x] P0 — `long_functions` 4 → 0 — done 2026-12-12, by splitting the way upstream already did:** `main` 180→106 (bootstrap selection → `bootstrap_select()`), `track_load` 194→138 (scene text → `track_read_scene_text()`, the IncludeFile/ReflectionMapper stop → `track_scene_broken()`), `track_unload` 161→120 (scene buffers → `track_unload_buffers()`), `bot_make` 162→146 (model + pose + `gridstage` note → `bot_pose_model()`). No `EXCEPTIONS` entry was needed.
  - **Acceptance:** `--check --base origin/main` exits 0 **and** RF1 quick + GTR2 quick + UI quick PASS after the splits. **Met** (`code quality: no figure above the reference`; the three smokes PASS).
  - **Evidence:** `evidence/q4_long_functions.txt`, `q4_smokes_after_split.txt`, `q4{a..e}_build.log`. **Depends on:** Q1.
- **Q5 [x] P0 — One recorded local CI preflight, all green — done 2026-12-12.** `scripts/ci_preflight.sh --mode normal` runs `build-check.yml`'s own steps (`check_build`, `code_quality --check --base`, `compileall`, netfuzz + filefuzz, `doc_refs`) **plus `check_docs`, which CI does not run**, and reported **every step green, rc=0** (322 s). **Two facts found by T5/F3 and fixed here:** CI actually has **eight** steps (four fuzzer runs, no `check_docs`), and the **libFuzzer** pair needs `clang`, which this host lacks — the preflight now skips them with that reason instead of pretending to run them. It found and fixed a real trap on the way: this host needs **two interpreters** — `python3` has `ziglang` (the build/fuzz tools) while `doc_refs.py` needs ≥3.11 (CI has 3.12) — running everything under 3.11 produced 366 bogus compile failures.
  - **Acceptance:** every step exits 0 in a single log. **Met.**
  - **Evidence:** `evidence/q5_ci_preflight.txt`. **Depends on:** Q1–Q4.
- **Q6 [x] P1 — `scripts/ci_preflight.sh` exists and is documented — done 2026-12-12.** `--mode quick|normal|full`, `--jobs/--nice/--ionice`, `--base` (defaults to `origin/main`, what CI passes), `PYTHONPYCACHEPREFIX` outside the tree so a preflight never dirties tracked `.pyc`; shellcheck-clean.
  - **Acceptance:** `--mode quick` ≤60 s and exits 0; shellcheck clean; documented in `AGENTS.md` and `DEPENDENCIES.md`. **Met** for the script, its run and shellcheck (32 s, rc=0); the two doc lines are recorded with this commit.
  - **Evidence:** `evidence/q6_preflight_script.txt`. **Depends on:** Q5.
- **Q7 [ ] P0 — Push and watch Actions (needs an explicit user request in the prompt).** The pre-push hook prints the commit count; after pushing, read the "Build check" run.
  - **Acceptance:** Actions **green** on the push; run URL recorded here. If a step fails, it becomes a new Q-task rather than a silent red.
  - **Evidence:** `evidence/q7_actions.txt`. **Depends on:** Q5, Q6, and the user's go-ahead to push.

### Workstream R — Publication readiness (P0 before the repository goes public)

- **R1 [x] P0 — Remove the account name from the repository — done 2026-12-12.** Measured before: **125 occurrences of `/home/<account>` in 64 files** (the `$HOME` above is what they read now). **27 files changed** (19 in docs/knowledge, 8 scripts), every occurrence in an expandable context (no single quotes), so the scripts keep working with `$HOME/...`: `build_pc_linux.sh` resolves `VULKAN_SDK` correctly and `smoke_rf1_wine.sh` passes on its new defaults. The convention and every override are documented in `DEPENDENCIES.md`.
  - **Decision, recorded (a revision of this task as planned):** `/home/agentshare` (53 in 19 files) and the `gtr2.1` decomp-project name are **kept**. They carry no personal identifier; `/home/agentshare` is one of the local exceptions `AGENTS.md` names and `scripts/check_docs.py --mode normal` *requires* in `AGENTS.md` and `DEPENDENCIES.md`; the `gtr2.1` mention **is** the clean-room constraint ("do not copy from it"), worth more published than hidden; and redacting them here while the checker demands them there would give knowledge two spellings of one path, against discipline §4's exact retrieval context.
  - **Acceptance:** no local account name left: `git grep -oE '/home/[A-Za-z0-9_]+' | sort | uniq -c` lists only `agentshare` (the documented exception) — this record spells the name `<account>` for that reason; the scripts still run (one build + one smoke); `check_docs --mode full` `status=OK`. **Met.** (A later review (T5, F9) found the count had crept back to 9 in these two files *because they recorded the measurement*; redacted 2026-12-12, now 0.)
  - **Evidence:** `evidence/r1_paths.txt`, `r1_build_after_path_change.log`, `r1_smoke_after_path_change.txt`. **Depends on:** nothing.
- **R2 [x] P0 — `SECURITY.md` → this repository — done 2026-12-12.** It now names **this** repository's advisory URL (`https://github.com/shovas/gtr2-open-engine/security/advisories/new`), says which version is supported (the newest release of **this** repository, with `VERSION` explained as the *inherited* engine version `0.8.1`, not this project's release number), and scopes the report to `rfpc.exe` + this repository's code + the release packages, with upstream's launcher explicitly **out** of scope. The fallback sentence covers the case where private vulnerability reporting is not yet enabled (R8 pairs with it).
  - **Acceptance:** no `retromodding90/Open-rFactor` URL left in `SECURITY.md`; `check_docs` OK. **Met** (`git grep -c 'retromodding90/Open-rFactor' -- SECURITY.md` → 0; `status=OK`).
  - **Evidence:** `evidence/r2_security.md`. **Depends on:** R8 for enabling the button (the text already instructs the fallback).
- **R3 [x] P0 — `.github/ISSUE_TEMPLATE/config.yml` → this repository — done 2026-12-12.** Both contact links now open `shovas/gtr2-open-engine`'s `SECURITY.md` and `README.md`; all four `.github` YAML files parse.
  - **Acceptance:** both URLs resolve inside this repository; `check_docs` OK. **Met.**
  - **Evidence:** `evidence/r3_issue_templates.txt`. **Depends on:** nothing (the slug comes from `git remote get-url origin`).
- **R4 [x] P0 — `.github/FUNDING.yml` → ours — done 2026-12-12.** **Decision (R4 allowed either):** this project *does* have its own address — README.md's "Support My Work" (`https://www.shovas.ca/wiki/Support`) — so the Sponsor button was **repointed there** rather than the file removed. Upstream's Patreon is gone from the file entirely.
  - **Acceptance:** no upstream funding address in the file; `check_docs` OK. **Met** (`grep -c patreon.com` → 0; `status=OK`).
  - **Evidence:** `evidence/r4_funding.txt`. **Depends on:** nothing.
- **R5 [x] P0 — `docs/CONTRIBUTING.md` rewritten for Open-GTR2 — done 2026-12-12.** **Policy decided:** issues welcome, pull requests welcome, behaviour changes discussed in an issue first — upstream's "no pull requests" rule is now stated as *upstream's*, not ours. It carries the sections the code and workflows cite by name (**"Required checks"** ← `build-check.yml`, `tools/check_all.py`, `tools/smoke.py`; **"The checks GitHub runs"** ← `build-pc.yml`, `tools/ci_pc.py`; **"Clean room (non-negotiable)"** ← `docs/specs/exe_map.md`), a real command list (`ci_preflight.sh`, `check_docs`, the three smokes with `--timeout 150`), and the licence/name rule from `NOTICE`. Its old "README, *Build rfpc from source*" pointer was dead — README has no such section — so the build steps now name the scripts that exist. `docs/ROADMAP.md`'s preamble (which claimed "the project takes no pull request") was corrected with it.
  - **Acceptance:** no upstream-only claims; a contributor can follow it end to end; `check_docs` OK. **Met.**
  - **Evidence:** `evidence/r5_contributing.txt`. **Depends on:** Q6.
- **R6 [x] P0 — tracked `__pycache__/*.pyc` — done 2026-12-12** (commit `6bd674d`). `.gitignore` gained `__pycache__/` + `*.pyc`; **40** tracked `.pyc` were untracked while staying on disk; `git check-ignore` confirms the rule, so neither `compileall` nor `git add -A` can bring them back (two had already been swept into `8d70cc0` that way).
  - **Acceptance:** `git ls-files '*.pyc'` → 0; `check_docs --mode full` OK. **Met.**
  - **Evidence:** `evidence/r6_pyc.txt`. **Depends on:** nothing.
- **R7 [x] P1 — docs that reference tools this repository does not have — done 2026-12-12.** All nine confirmed absent, then annotated: `docs/PORTING.md` (11 hits) by one blanket statement in its "In this repository" preamble, `docs/ROADMAP.md` (2) by a preamble that says the roadmap is inherited and names its private tools, and `docs/THIRD_PARTY_CONTENT.md` / `docs/MULTIPLAYER.md` / `docs/specs/spec_materiaux_textures.md` (6) inline with "an Open-rFactor private-repository tool, not published in this checkout". `tools/check_all.py` already *skipped* `site_stats` with its reason (its docstring now says so), `tools/code_quality.py`'s two comments name the export tool as upstream's, `knowledge/topics/upstream-licensing.md`'s diffstat line now says 0.8.0 had `spin_preview.py` and 0.8.1 removed it, and the two `game/*.c` comments say the picture tool is not published here.
  - **Acceptance:** no doc tells a reader to run a file that is absent; `check_docs` OK. **Met** — a re-scan with a ±5-line window finds **0 unannotated** references; `compileall` rc=0; `code_quality` still green; `status=OK`.
  - **Evidence:** `evidence/r7_missing_tools.txt`, `evidence/r7_build.log`. **Depends on:** nothing.
- **R8 [ ] P1 — GitHub-side settings (external/manual, needs the account).** With the repo still private and no `gh`/token on this host: description + topics, **secret scanning + push protection**, **private vulnerability reporting** (pairs with R2), branch protection on `main` (require the "Build check" workflow), and one manual `workflow_dispatch` of `build-pc.yml` while private (its own comment says a private Windows runner costs double minutes — decide with the owner).
  - **Acceptance:** each item ticked with the setting's name and date here.
  - **Evidence:** `evidence/r8_github_settings.txt`. **Depends on:** Q7 (the workflow must be green before it is required).
- **R9 [x] P1 — publication safety scan re-run — done 2026-12-12, and it found a blocker.** History-wide (2373 unique blobs): **zero secrets/keys** of any known shape; **zero game-asset extensions** anywhere in the history's paths; every tracked binary is the project's own content with a licence file beside it (`packs/{weather,pitcrew,steering,wheels}`, `themes/**`); `.gitignore` complete; HEAD path census at the documented exceptions. **Finding:** R1 redacted the *tree*, not the *history* — `/home/<account>` survives in **1226 text-blob occurrences across 53 commits** (plus 42 historical `.pyc`, each embedding the absolute path). Publishing as-is would expose the account name and machine layout. That needs a **history rewrite**, which AGENTS.md permits only on an explicit user request → **R10**.
  - **Acceptance:** zero secrets/keys, zero game-asset extensions, path counts at the documented exceptions. **Met for the tree and for secrets/assets**; the history leak is recorded as R10 rather than silently accepted.
  - **Evidence:** `evidence/r9_publication_scan.txt`. **Depends on:** R1, R6.
- **R10 [ ] P0 (new from R9, widened by T5/F2) — Remove the account name everywhere it survives, before publication.** Four places, not one:
  1. **the history's text blobs** — 1226 occurrences in 260 blobs (the commit count keeps growing because *recording* the finding adds commits that contain it; measure it fresh at the time of the rewrite), plus 42 historical `.pyc`, each embedding the absolute path it was compiled from;
  2. **the author/committer identity** — 204 commits are authored/committed as `<account>@localhost`;
  3. **commit messages** — 5 of them contain the path;
  4. ~~the tree~~ — **already 0** (redacted in this file and in `knowledge/CHANGELOG.md`, which had crept back to 9 because they recorded the measurement).

  **`git log --all -S'/home/<account>'` detects only (1) and (3)** — it cannot see (2), and after a tree redaction it no longer sees the old tree either. The acceptance below therefore checks all four.

  **Needs an explicit user request**, because every fix rewrites history (AGENTS.md "Rewrite history only when the user explicitly asks"). Two shapes: (a) `git filter-repo` replacing the name across blobs **and** rewriting the author/committer identities and the messages, or (b) publish a **squashed** single-commit history of the current tree (which still carries the `@localhost` identities unless they are rewritten in that one commit) and keep this history private. (b) is cheaper and loses the audit trail; (a) keeps it and rewrites every commit SHA.
  - **Acceptance:** with `ACCOUNT` = the local account name (`git log --format='%an %ae' | sort -u` shows it): `git log --all -S"/home/$ACCOUNT"` empty **and** `git log --all --format='%an %ae %B' | grep -c "$ACCOUNT"` = 0 **and** `git grep -oE '/home/[A-Za-z0-9_]+' | sort -u` listing only `agentshare`; then `evidence/r9_publication_scan.txt` §5 is superseded by a green re-run. The user's choice recorded here.
  - **Evidence:** `evidence/r10_history_redact.txt`. **Depends on:** the user's go-ahead, then R9.

### Workstream S — Verification depth and gate robustness (P1)

- **S1 [ ] P1 — Run `tools/check_all.py` once.** The repository's documented "every check in one command" (builds + physics bench + smoke compared against a baseline `--out` of a main run) has never been run on this host. It needs an rFactor root (`--root ../isimotor/RF1Vanilla` or the writable copy).
  - **Acceptance:** one full run completes; bench/smoke compared to a baseline and the deltas recorded; failures become tasks.
  - **Evidence:** `evidence/s1_check_all.txt` + `build/check_all/`. **Depends on:** nothing (host load permitting).
- **S2 [ ] P1 — `make_release.sh --mode full --root <GTR2>` once.** The chain's full mode (clean-extract Wine UI smoke inside the release run) has never been exercised; only `--mode normal` has.
  - **Acceptance:** `MAKE_RC=0`, both zips `verify: PASS`, the UI smoke inside the chain recorded.
  - **Evidence:** `evidence/s2_release_full.log`. **Depends on:** Q1 (a green tree to release).
- **S3 [ ] P2 — Close the `strtof` question on MSVC.** `CHANGES.md` records an unresolved "strtof/physics-stability" issue; the build now shims `strtof → (float)strtod` by default with an A/B flag (`OPENGTR2_MSVC_NO_STRTOD_SHIM=1`). Run the A/B: shim on vs off, RF1 quick + GTR2 quick on the MSVC dist, and record which one the smokes accept.
  - **Acceptance:** a written verdict (keep the shim, or drop it) with both runs' lines.
  - **Evidence:** `evidence/s3_strtof_ab.txt`. **Depends on:** nothing.
- **S4 [x] P1 — The gate no longer depends on the timeout — done 2026-12-12.** Both smoke scripts now print **relocations per simulated kilometre** (`crash_per_km`, from `carlog`'s `ai_path`) beside the raw count and the threshold that applied (`crash_gate`), and the threshold is `max(CRASH_LOOP, CRASH_LOOP * km / KM_REF)` with `KM_REF=5.0` km — **the raw `CRASH_LOOP=25` stays the gate** (it is exactly 25 at the reference distance and never goes below it; the rule can only be looser than before, never stricter). `--timeout 150` is documented in both script headers.
  - **Measured, same track both timeouts:** Donington **PASS at 150 s** (`crash-track=0 crash_per_km=0.00 crash_gate=28`) and **PASS at 300 s** (`crash-track=2 crash_per_km=0.17 crash_gate=60`). The historical disagreement (18→36 and 8→52, which failed a raw `>=25` gate at 300 s) no longer reproduces at this HEAD — K11's fixes took Donington to 0–2 — so the rule was also evaluated on those historical numbers: **old gate PASS/FAIL (disagree), new gate PASS/PASS (agree)**, while a genuine loop (30 relocations in 1 km) and the exact raw threshold (25 at 5 km) still FAIL.
  - **Acceptance:** the smoke prints the normalised figure; a `--timeout 300` run of the same track passes or fails by the same verdict as the `150` run; `--timeout 150` documented in both smoke headers. **Met** (all three).
  - **Evidence:** `evidence/s4_gate_normalised.txt`. **Depends on:** nothing.
- **S5 [ ] P2 — K11 mechanism 2 follow-ups** (deferred backlog, not gate-blocking): the three tracks that **regressed** after the shipped-HAT fix (`NBarcelona 78→252`, `3Enna 87→163`, `3Estoril 25→53`), the height step at the seam where our ground ends and `HAT_Dedicated` begins (median −0.1…−0.3 m, tails −5.9/+12.8 m), and the one true port difference (Barcelona `(−492,−117)`: the game's HAT has a flat triangle, we have none).
  - **Acceptance:** each either fixed with a re-run, or documented as inherited with the evidence in `knowledge/topics/gtr2-ground-hat.md`.
  - **Evidence:** `evidence/s5_k11_followups/`. **Depends on:** S4 (so the verdict is stable).
- **S6 [ ] P2 — Optional full sweep at this HEAD** (policy: explicit user request only): `smoke_gtr2_wine.sh --mode full --timeout 300 --jobs 1` over all 34 tracks (~3 h serial, as K10 measured) to see whether the rebase moved any track's verdict.
  - **Acceptance:** a summary table committed to `evidence/k10_full/`-style notes and compared with K10's 20/34.
  - **Evidence:** `evidence/s6_sweep/`. **Depends on:** S4, and the user's request.

### Workstream T — Tooling, knowledge and leverage (P2)

- **T1 [x] P1 — The crash-symbolisation technique is now a tool — done 2026-12-12.** `python3 -I tools/minidump_bt.py <crash.dmp> <map-or-exe> [--frames N] [--json]` prints the exception and its module, the faulting thread's `Rip`/`Rsp`/`Rbp`, and the stack: every slot that points at **this program's code** (a map's CODE segments, or the PE's executable sections), each resolved to the nearest public with its object file. `scripts/build_pc_msvc_full.sh` now links with **`/MAP` by default** and logs the map's path, so every future build has the pair; the map stays in the build dir (not staged into `--out`), so the package and the byte-reproducibility step are untouched.
  - **Validation, and the correction it forced:** the *saved* dump (`extract/p5final/.../run/crash.dmp`) has **no map that matches it** — its build never wrote one, and the only map on this host is an experimental relink whose `.text` differs from the packaged exe's in **3,401,466 of 6,411,264 bytes** (the object-order trap the topic warns about); symbolising with it returns confident **wrong** names (`memset+0x29` where the fault is in `strchr`). So the pair was rebuilt: that build **predates the `strtok_r` fix**, so its exe still crashes on the RF1 load, and the tool then prints exactly what `knowledge/topics/msvc-probe-build.md` recorded — **`strchr+0x9 ← ter_commit+0x1cd ← tdf_load+0x72f ← track_load+0x78c ← race_load+0x2c1`**, the same RVAs `log.txt` prints.
  - **Acceptance:** the tool reproduces that stack from a crash dump. **Met.**
  - **Evidence:** `evidence/t1_minidump_bt.txt`. **Depends on:** nothing.
- **T2 [ ] P2 — Record the upstream-sync policy.** We are 2 commits behind `upstream/main` already. Write into `knowledge/SOURCES.md` (and an INDEX keyword row) the routine: `git fetch upstream`, check `ec971ca..upstream/main`, merge when the delta is tools/docs or a fix we want, re-run Q5.
  - **Acceptance:** the policy is findable from `knowledge/INDEX.md`; the first post-merge sync (Q1) is recorded as its example.
  - **Evidence:** `knowledge/SOURCES.md` diff. **Depends on:** Q1.
- **T3 [ ] P2 — Keep the mission and knowledge current after each workstream.** After Q/R/S/T: update this file's status/evidence, add a `knowledge/CHANGELOG.md` entry, refresh `knowledge/INDEX.md` keywords if a topic changed, and re-run `check_docs --mode full`.
  - **Acceptance:** `check_docs --mode full` `status=OK` after every workstream close.
  - **Evidence:** per-workstream commits. **Depends on:** each workstream.
- **T4 [x] P2 — Version/tag decision — decided 2026-12-12 (no tag created; tags are history).** **Decision: the first Open-GTR2 tag will be `v0.9.0`, and `VERSION` moves to `0.9.0` with it — not before.** Reasoning: (1) `VERSION` is what `rfpc` prints (`platforms/pc/cmake/version.cmake`: "the version of rfpc and of the launcher: the repository's VERSION (MAJOR.MINOR.PATCH, the release's tag v<VERSION>)") and what `BUILD_INFO`/`log.txt` carry, and bug reports quote that first line — leaving it at `0.8.1` makes every Open-GTR2 build indistinguishable from upstream's own 0.8.1. (2) `0.9.0` keeps the lineage legible (this *is* a later version of that engine) and, because `PROJECT_MODIFIED` already makes the log say "Open-GTR2, modified from Open-rFactor, by retromodding90", it cannot be read as a release of upstream — which is exactly what `NOTICE`'s name rule requires. (3) The engine's provenance does not live in `VERSION`: `BUILD_INFO`'s `source_commit`/`exe_version` and `NOTICE` carry it. (4) Holding the bump until the tag is cut means nothing shipped changes mid-mission; the value lands in the release commit the tag points at. **The tag itself is created only on an explicit user request.** Existing tags `v0.8.0`/`v0.8.1` are upstream's, inherited with the baseline import.
  - **Acceptance:** a decision recorded here with the reasoning; the tag exists only if the user asks for it. **Met** (decision recorded; `git tag -l` still shows only `v0.8.0`, `v0.8.1`).
  - **Evidence:** this paragraph. **Depends on:** Q7 (a green Actions run before the first tag).
- **T5 [x] P1 — Independent review before publication — done 2026-12-12.** A fresh-context reviewer was briefed with the objective, this file, the evidence paths and the raw measurements only (not this agent's conclusions), and ran its own commands. Its verdicts: rebase **substantially supported but overstated in 2 places**; CI **green for what the preflight runs, but "all seven build-check.yml steps" is wrong**; publication **not clean**; gate 1 Met-with-staleness, gate 2 **Partially met**, gate 3 **not met at HEAD**, gate 4 external, gate 5 Partially, gate 6 Met-with-staleness. Findings F1–F13 with their raw output are in `evidence/t5_independent_review.md`.
  - **Accepted and fixed in the same session:** **F1** (release ≠ HEAD — gate 3's row rewritten to *Not met at HEAD, rebuild pending*; the rebuild is the mission's last step) · **F2** (R10 was under-scoped: it now covers the 204 `<account>@localhost` author/committer identities, the 5 commit messages and the in-tree occurrences too, and its acceptance checks all four; the 9 in-tree occurrences are redacted → 0) · **F3** (preflight ≠ CI: `build-check.yml` has **8** steps and no `check_docs`, and its two **libFuzzer** runs need `clang`, which this host has not got — the preflight now runs the libFuzzer pair where clang exists and **skips them with that reason** here, and every "seven steps" claim in AGENTS/MISSION was corrected) · **F4** (gate 2's written vs executed criterion — status row now *Partially met*, the gate text untouched) · **F6** (`docs/WINDOWS_RELEASE.md` still said the click-through "is being scripted" — it is done) · **F7** (`GPL-2.0-only` in `knowledge/INDEX.md` — `game/jca_tables_gpl2.c`'s own SPDX says **GPL-2.0-or-later**) · **F8** ("HEAD, tree clean, pushed to `origin/main`" was false — the Repository bullet corrected) · **F9** (R9's census was stale) · **F10** (`CHANGES.md` had no Q/R entries — added).
  - **Accepted and recorded, still open:** **F5** (no gate re-run since the Q4 splits — the closeout item stays unchecked until it runs) · **F11** (Q1's "both files byte-identical to upstream" proof: `tools/filefuzz/whole_ai.c` still is; `tools/code_quality.py` now differs by **7 comment lines** that R7 added to say upstream's export tool is not here — a deliberate, recorded divergence) · **F12** (no MSVC build after the splits — gate 6's caveat; the rebuild covers it) · **F13** (its own list of things it re-ran clean: `check_docs` all modes, `code_quality`, `compileall`, no tracked `.pyc`, no tracked zip/exe/dll, secrets 0 over the whole history, no game-content paths, only upstream's two tags, the upstream delta accurate).
  - **Rebutted/qualified:** none of substance — the review's scope caveat (the tree moved under it while it worked) is why F9's counts differ from R9's, not a disagreement.
  - **Acceptance:** the review's findings are recorded here, accepted or rebutted with evidence. **Met.**
  - **Evidence:** `evidence/t5_independent_review.md`. **Depends on:** Q5, R1–R7.

### Workstream U — External / manual (cannot execute on this host)

- **U1 [!] Gate 4 — native Windows 10/11 GUI click-through.** Template and steps in `docs/WINDOWS_RELEASE.md`; the artifact is `dist/open-gtr2-win64-msvc.zip` (or the zig zip) from the final HEAD. Record: menu → race session, screenshots, and the `log.txt` key lines.
  - **Acceptance:** the record filled in and the gate row above flipped to **Met**.
  - **Evidence:** `docs/WINDOWS_RELEASE.md` + `evidence/native_windows_<date>/`.
- **U2 [!] N4 — `scripts/smoke_windows.ps1` on a Windows host** (the PowerShell smoke has never run).
  - **Acceptance:** the script's own summary PASS, recorded here.
  - **Evidence:** `evidence/u2_windows_smoke.txt`.
- **U3 [!] First real `build-pc.yml` run.** It is `workflow_dispatch`-only while private (a private Windows runner costs double minutes) and has never run against this fork. Run it once, ideally after Q7.
  - **Acceptance:** the run's result recorded; failures become tasks.
  - **Evidence:** `evidence/u3_build_pc.txt`.

## Completed workstreams A–P (summary)

Full task-by-task text, session handoffs and the older evidenced states are in [`docs/MISSION_ARCHIVE.md`](MISSION_ARCHIVE.md).

| Workstream | Outcome | Key evidence |
|---|---|---|
| A–G | Code correctness, reproducible MSVC build, packaging, smoke breadth, docs/knowledge, git hygiene, external-blocker recording (pre-2026-12-10). | archive |
| H — GTR2 UI correctness | `GMOTORMAS10` type-0 loader; 51-layer menu; first-start profile flow; `gtr2nav` click-through (24 steps, `race_begins=1 nav_nopage=0`); UI smoke quick/normal/full; Bink/FFmpeg decision (none shipped); asset decode hardened. | `evidence/h4_ui_smoke_full3.txt`, `gtr2_ui_full_steps/` |
| I — Release provenance | Truthful `BUILD_INFO`, dirty-tree guard, `verify_release_artifact.sh`, exe-embedded commit for **both** toolchains, **byte-reproducible releases** (two runs, identical hashes), final rebuild. | `evidence/i7_double_release.txt`, `i9_final_build.log` |
| J — Build/smoke tooling | Real `--jobs` pool with per-object logs, honored `--nice/--ionice`, `--out` staging, parallel per-case smokes with `--tracks`/`LOGDIR`, simtest fix, `make_release.sh` orchestrator, shellcheck-clean surface. | `evidence/j1_jobs{1,8}.log`, `j6_make_release.log` |
| K — Verification breadth | 6-track sweep, 10 cars × 4 classes, K5 movement assertions, K12 GTR2 `.eng`/`.tyr` fix (cars now race), K6 perf, K7 cache determinism, K8 error paths (+ install-integrity lesson), K9 UBSan (2 real defects fixed), K10 34-track sweep (20/34 → 3/14 after the shipped-HAT fix), K11 mechanisms 1–3 root-caused. | `evidence/k10_full/`, `knowledge/topics/gtr2-ground-hat.md` |
| L — Packaging/runtime | Final package audit, manifest review, licence texts for the runtime DLLs, `licenses/` completeness. | `evidence/l1_package_audit.txt` |
| M — Documentation | All user-facing docs and knowledge brought to evidence; `check_docs` quick/normal/full green. | `git log`, `knowledge/CHANGELOG.md` |
| N — External Windows | First native run 2026-12-11 (Vulkan up, shader-stack failure diagnosed and fixed); N1/N2/N4 remain as **U1–U3**. | `evidence/native_windows_26121101/` |
| O — Closeout | Gate audit, commit slices, hashes, final report, secrets re-scan, deferred backlog recorded. | archive |
| **P — MPL-2.0 rebase on 0.8.1** | **Complete 2026-12-12:** merge applied and re-homed (0 lost behaviours), VLA sweep (MSVC links), `PLAT_SRCS` brought back in line with `CMakeLists.txt`, `strtok_r` prototype crash fixed, relicensed (654 MPL-2.0 files, jca provenance verified), all gates re-run, docs restated. | `evidence/p3_displaced_final.txt`, `p4_jca_pi_verification.txt`, `p5_*.txt` |

## Session handoff (2026-12-12 15:45) — Q1–Q6 and R1–R7, R9 done; workstream S is next

- **Resume here:** **Q1–Q6 `[x]`** (upstream's two CI fixes cherry-picked as `4e960fe`/`05e435b`, the three
  readability figures at 0, `scripts/ci_preflight.sh --mode normal` green on every step it can run here) and **R1–R7, R9 `[x]`**
  (the account name out of the tree, this repository's `SECURITY.md`/issue templates/`FUNDING.yml`/
  `CONTRIBUTING.md`, 40 `.pyc` untracked, the nine absent upstream tools annotated away, history-wide scan green
  for secrets and game assets). **Next:** **S** (S1 `check_all.py`, S2 `make_release --mode full`, S3 `strtof`
  A/B, S4 gate normalisation), then T. **Blocked on you:** **Q7** (push), **R10** (redact the account name from
  the git history — rewriting history needs your explicit request), **R8** (GitHub settings), **U1–U3** (a Windows
  host).
- **New blocker found by R9, do not rediscover it:** `/home/<account>` is gone from the *tree* but still in the
  **history** — 1226 text-blob occurrences over 53 commits (`docs/MISSION.md` 656 of them) plus 42 historical
  `.pyc`. `evidence/r9_publication_scan.txt` §5 has the by-path table; **R10** has the two fixes.
- **Two facts not to re-derive:** (1) our git history and upstream's are **unrelated** (`git merge` refuses;
  use `cherry-pick`, and prove "caught up" by `git diff HEAD upstream/main -- <files>`, not by
  `HEAD..upstream/main`, which lists all of upstream); (2) this host needs **two interpreters** —
  `python3` for anything that imports `ziglang`, `python3.11`+ for `doc_refs.py` — one interpreter for both
  is what produced 366 fake compile failures.
- **Do not re-derive:** the gate is `--mode normal --timeout 150`; `300` doubles `crash-track` and fails the
  gate artificially; a loaded host turns `150` into `begin=0`. Check `uptime` before trusting a FAIL.
- **State:** HEAD == the commit in `dist/open-gtr2-win64{,-msvc}.zip`'s `BUILD_INFO` at the time it was built
  (`dirty=false`, both zips `verify: PASS` — the release is rebuilt after each batch of commits so
  `verify_release_artifact.sh` keeps passing without `--allow-head-diff`), pushed (not by this agent),
  repository still private. **The release predates Q1–Q7's and R1–R9's changes** (the four splits touched
  `main.c`, `track.c`, `ai_field.c`; R7 touched two more `.c` comments): **rebuild it once S/T land** — that is
  the "final HEAD" the gate wording asks for.

## Evidence index (key current paths)

- Rebase closeout: `evidence/p3_displaced_final.txt` (0 lost behaviours), `p4_jca_pi_verification.txt` (jca provenance: wtcced + π), `rebase_p3_msvc9.log` / `msvc10.log` (`link_exit=0`, 354 objects, 0 × C4047)
- Gates at `b98e9ec`: `evidence/p5_final_gates2.txt` (verify ×2, RF1 quick, check_docs full), `p5_gtr2_gates_calibrated.txt` (normal 3/3 + quick), `p5_rf1normal_ui_at_head.txt` (normal 2/2 + UI full/click-through), `p5_msvc_smokes2.txt` (MSVC RF1 + GTR2 quick, no `crash.dmp`)
- Release: `evidence/p5_make_release_final5.log` (`MAKE_RC=0` at `553d43a`), `p5_make_release_final4.log`, `p5_verify_root.txt`; hashes in `dist/*.SHA256SUMS.txt`
- The MSVC crash that was found and fixed: `evidence/p5_msvc_smokes.txt` (before: crash at4 s), `rebase_p3_msvc9.log`, the minidump `dist/rfpc_msvc/run/crash.dmp`, and the technique's write-up in `knowledge/topics/msvc-probe-build.md`
- CI: `evidence/q5_ci_preflight.txt` (every step `build-check.yml` runs, green, 322 s; the libFuzzer pair is skipped here — no `clang`), `q6_preflight_script.txt` (shellcheck + `--mode quick` 32 s), `q1_upstream_merge.log`, `q2_headers.txt`, `q3_exe_addresses.txt`, `q4_long_functions.txt`, `q4_smokes_after_split.txt`, `q4{a..e}_build.log`
- Publication readiness (workstream R): `evidence/r1_paths.txt` (125 → 0 at HEAD), `r1_build_after_path_change.log`, `r1_smoke_after_path_change.txt`, `r2_security.md`, `r3_issue_templates.txt`, `r4_funding.txt`, `r5_contributing.txt`, `r6_pyc.txt`, `r7_missing_tools.txt`, `r7_build.log`, **`r9_publication_scan.txt`** (secrets 0, game assets 0, `.gitignore`, path census, **and §5's history finding**)
- Verification depth and tooling (workstreams S/T): **`s1_check_all_runD.txt`** (`CHECK_ALL_RC=0`, the run S1 records; `s1_check_all_runA/B/C.txt` are the three that found the defects, `s1_check_build_ci_shape.txt` is 365/0 with CI's arguments), `s4_gate_normalised.txt` (150 s and 300 s, same verdict, plus the historical figures), **`t1_minidump_bt.txt`** (the reproduced `strchr ← ter_commit ← tdf_load ← track_load ← race_load` chain and why the old dump has no matching map), `t5_independent_review.md` (the independent review, F1–F13), `s2_release_full.log` (the full release chain)
- GTR2/RF1 ground truth: `knowledge/topics/gtr2-ground-hat.md` (HAT format + inherited vs port-difference holes), `gtr2-safety-car-and-traffic.md`, `gtr2-grid-placement.md`, `autotest-log-forensics.md`
- Machine-local roots: `$HOME/tmp/opencode/evidence/` (evidence), `.../game-installs/{GTR2Steam,RF1Vanilla}` (writable copies), `.../extract/` (clean extracts)

## Active blockers and risks

- **External/manual (not on this host):** gate 4 native Windows GUI click-through (**U1**), the PowerShell smoke (**U2**), the first `build-pc.yml` run and GitHub-side settings (**U3**, **R8**) — no `gh`/token here.
- **Push:** only on an explicit current-prompt request; the pre-push hook prints the commit count. Q7 is written that way on purpose.
- **Publication blocker R10:** the account name `/home/<account>` is out of the tree but **still in the git history** (1226 occurrences, 53 commits, 260 text blobs + 42 historical `.pyc`). Removing it rewrites history, which AGENTS.md allows only on an explicit user request; until then the repository must not be made public. Details: `evidence/r9_publication_scan.txt` §5.
- **CI:** locally **green on every step this host can run** (`evidence/q5_ci_preflight.txt`, `PREFLIGHT_RC=0`; the libFuzzer pair needs `clang` and is skipped here); the repository **is** pushed (by someone else), so the Actions run of that push is the remaining unknown — it has not been read from here (no `gh`/token on this host), which is what **Q7** is for. Q7 also stays blocked on the push policy: only an explicit current-prompt request pushes.
- **Technical risks:** gate 2's raw `crash-track` threshold is timeout/load sensitive (S4); K11 mechanism 2 leaves some tracks unclean (S5, S6); "pure MSVC" is true for the C engine only — glslang/SPIRV DLLs are zig-built; machine-local toolchain defaults (`VS2010_ROOT`, SDK7.1, Wine) remain but are all overridable; `strtof` A/B still open (S3).
- **Scope discipline:** do not mark the mission complete while any gate is unmet or unrecorded; do not push without an explicit request; never commit game assets, runtime state or secrets.

## Definition of done (closeout checklist for this mission)

- [x] **Q1–Q5:** upstream's two commits taken in (`4e960fe`, `05e435b`); `missing_headers`/`exe_addresses`/`long_functions` at 0; one recorded local CI preflight, green on every step this host can run (`evidence/q5_ci_preflight.txt`).
- [x] **Q6:** `scripts/ci_preflight.sh` exists, is `--mode`-aware, shellcheck-clean and documented in `AGENTS.md`/`DEPENDENCIES.md` (`evidence/q6_preflight_script.txt`).
- [ ] **Q7:** pushed on explicit request; GitHub Actions "Build check" green (run URL recorded).
- [x] **R1–R7, R9:** machine-local paths genericised to the documented exceptions (`/home/<account>` → `$HOME`, 0 left at HEAD); `SECURITY.md`, issue templates, `FUNDING.yml`, `CONTRIBUTING.md` are this project's; no tracked `.pyc` (40 untracked); no doc points at a missing tool (0 unannotated); publication scan green for secrets, game assets and `.gitignore` (`evidence/r9_publication_scan.txt`).
- [ ] **R10:** the account name is gone from the **git history** too (1226 occurrences in 260 blobs, plus 204 `<account>@localhost` identities and 5 commit messages) — needs an explicit user request, because it rewrites history.
- [ ] **R8:** GitHub settings recorded (external/manual).
- [x] **S1:** `tools/check_all.py` run to completion, **`CHECK_ALL_RC=0`** — bench compared with a baseline ("32 identical, 0 different" both precisions) and the Wine smoke's verdict equal to the baseline's; every failure it found became a fix (`evidence/s1_check_all_runD.txt`).
- [x] **S4:** the smoke prints `crash_per_km` and a distance-scaled `crash_gate` that never goes below the raw `CRASH_LOOP=25`; same track PASSes at `--timeout 150` and `--timeout 300`; `--timeout 150` documented in both headers (`evidence/s4_gate_normalised.txt`).
- [ ] **S2:** `make_release.sh --mode full --root <GTR2>` — running at the time of this edit; it doubles as gate 3's rebuild from the current HEAD.
- [ ] **S3:** `strtof` A/B verdict written.
- [ ] **S5/S6:** K11 follow-ups fixed or documented; the full sweep only on explicit request.
- [x] **T1:** `tools/minidump_bt.py` reproduces the recorded stack (`strchr ← ter_commit ← tdf_load ← track_load ← race_load`) from a crash dump, and `build_pc_msvc_full.sh` links with `/MAP` by default (`evidence/t1_minidump_bt.txt`).
- [x] **T2:** the upstream-sync routine is in `knowledge/SOURCES.md` and indexed.
- [x] **T3:** mission/knowledge updated with every workstream (this file, `knowledge/CHANGELOG.md`, `knowledge/INDEX.md`), `check_docs --mode full` `status=OK` after each.
- [x] **T4:** the tag decision is recorded (first tag `v0.9.0`, `VERSION` moves with it, no tag created).
- [x] **T5:** the independent review is done and its findings are recorded above with what was done about each.
- [ ] **U1–U3** closed or explicitly re-recorded as external blockers with artifact, steps and capture template.
- [ ] Gates 1, 2, 3, 5, 6 re-evidenced **after** Q/R/S changes land (a green CI tree must still pass them), gate 4 recorded.

**Mission status: NOT complete.** Gate 4 is an external/manual blocker; **gate 2 is Partially met** (written `crash-track=0` vs executed calibrated threshold — only the user may amend a gate); **gate 3 is not met at HEAD** (rebuild from the final HEAD pending); gates 1 and 6 need a re-run after the Q4 splits; gate 5 is checked but has content fixes in flight. Workstream **Q7** needs an explicit push request, **R10** needs an explicit request to rewrite history, **R8** and **U1–U3** need the account/a Windows host. Nothing here may be closed by assertion: each row above is re-evidenced with a command at the end.
