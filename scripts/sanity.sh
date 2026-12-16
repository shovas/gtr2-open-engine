#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0
# shellcheck disable=SC2016  # the single-quoted step bodies expand in their own bash, by design
# scripts/sanity.sh: the Phase-1+2 capability suite as one command (docs/MISSION.md AC1).
#
# What each mode runs (the Phase-1 list is the capability suite: things that must work for the
# project to function; it is a suite, not a changed-path check, so quick is minutes long by
# design - the documented exception to the <=60s quick rule, noted in AGENTS.md's commands):
#   quick   git hooks/HEAD, docs, guard, the moved recovery mirrors readable, remote configured,
#           the rootless-clang canary, build, RF1 serial smoke, the GTR2 2-car 2-slot smoke,
#           the UI smoke, check_all quick
#   normal  + ci_preflight --mode normal (CI parity incl. libFuzzer/ASan)
#   full    + make_release (both zips, its own verify) + verify_release_artifact on both zips
#           + the standalone MSVC dist + check_all --mode normal
#
# Usage: scripts/sanity.sh [--mode quick|normal|full] [--jobs N] [--nice N] [--ionice N]
#                          [--out DIR] [--cars CSV]
#   --out DIR   where every step's log and the summary land
#               (default: ${TMPDIR:-/tmp}/open-gtr2/evidence/sanity)
#   --cars CSV  the GTR2 slot-test cars (default: 03004,04142 - one per slot)
# Steps run in order, each in its own log; the run continues past a failure and the summary
# lists every FAIL (the ci_preflight pattern). Run it alone: the smokes take X displays and
# wine prefixes. Exit 0 only when every step is green.

set -u
ulimit -u 2048 || true

MODE=normal
JOBS=""
NICE=10
IONICE=3
# Scratch locations: TMPDIR-aware, empty/unset -> /tmp (scripts/lib_scratch.sh).
# shellcheck source=scripts/lib_scratch.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib_scratch.sh"
SCRATCH="$(open_gtr2_scratch)" || exit 1
OUT="${SANITY_OUT:-$SCRATCH/evidence/sanity}"
CARS="03004_GT_VIPER.car,04142_G2_BMW_M3GTR.car"  # the smoke's --cars csv takes .car file names
TRACK=4Dubai   # the reference track the original slot test used
while [[ $# -gt 0 ]]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE="$2"; shift 2;;
    --ionice) IONICE="$2"; shift 2;;
    --out) OUT="$2"; shift 2;;
    --cars) CARS="$2"; shift 2;;
    --track) TRACK="$2"; shift 2;;
    -h|--help) sed -n '4,24p' "$0" | sed 's/^# \{0,1\}//'; exit 0;;
    *) echo "sanity.sh: unknown argument: $1" >&2; exit 2;;
  esac
done
case "$MODE" in quick|normal|full) ;; *) echo "sanity.sh: bad --mode: $MODE" >&2; exit 2;; esac
if [[ -z "$JOBS" ]]; then JOBS=$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 4); fi

ROOT_DIR=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT_DIR" || exit 2
mkdir -p "$OUT"
export LOGDIR="$OUT"   # the smokes write their logs and summaries here

PRIO=()
if command -v nice >/dev/null 2>&1; then PRIO+=(nice -n "$NICE"); fi
if command -v ionice >/dev/null 2>&1; then PRIO+=(ionice -c "$IONICE"); fi

FAIL=()
step() {  # step <name> <command...>
  local name="$1"; shift
  local t0 t1 rc log
  log="$OUT/sanity_${name}.log"
  t0=$(date +%s)
  echo "=== $name ==="
  "${PRIO[@]}" "$@" >"$log" 2>&1
  rc=$?
  t1=$(date +%s)
  if [[ $rc -eq 0 ]]; then
    printf 'ok   %-16s %ss\n' "$name" "$((t1 - t0))"
  else
    printf 'FAIL %-16s %ss (rc=%s)  log: %s\n' "$name" "$((t1 - t0))" "$rc" "$log"
    FAIL+=("$name")
    tail -25 "$log" | sed 's/^/     | /'
  fi
  return 0
}

echo "sanity mode=$MODE jobs=$JOBS out=$OUT $(date -Is)"

# ---- Phase 1: the capability suite (every mode) ----

step git git -c advice.detachedHead=false rev-parse --verify HEAD
# The hooks the push policy depends on (AGENTS Git policy).
step git_hooks bash -c '
  hp=$(git config core.hooksPath || echo .githooks)
  [[ -x "$hp/pre-push" ]] || { echo "pre-push not executable at $hp/pre-push"; exit 1; }
  [[ -x "$hp/pre-commit" ]] || { echo "pre-commit not executable at $hp/pre-commit"; exit 1; }
  echo "hooksPath=$hp, both hooks executable"'

step docs python3 scripts/check_docs.py --mode quick
step guard bash scripts/check_tracked_assets.sh --mode quick

# The pre-scrub recovery mirrors (knowledge/SOURCES.md): moved out of $HOME/tmp by the
# 2026-12-15 clean-out; they must exist and be readable or the recovery path is gone.
step backups bash -c '
  d="$HOME/open-gtr2-backups"
  [[ -d "$d" ]] || { echo "missing: $d (the recovery mirrors)"; exit 1; }
  n=0
  for m in "$d"/*.git; do
    [[ -d "$m" ]] || continue
    git -C "$m" rev-parse --git-dir >/dev/null 2>&1 || { echo "unreadable: $m"; exit 1; }
    git -C "$m" for-each-ref --count=1 refs/ >/dev/null 2>&1 || { echo "no refs: $m"; exit 1; }
    n=$((n + 1))
  done
  [[ $n -ge 1 ]] || { echo "no bare mirrors under $d"; exit 1; }
  # AG1 (2026-12-15): the evidence tree lives in the reaped /tmp — the durable mirror under
  # $HOME/open-gtr2-backups/evidence-* must exist and match its SHA-256 manifest.
  bash scripts/sync_evidence_backup.sh --check || exit 1
  echo "$n mirror(s) readable, evidence mirror verified"'

# Remote configured (not reachable: GitHub is unavailable to this project, R8 - configured is
# the check; pushing needs its own explicit request anyway).
step remote git remote get-url origin

# The rootless libFuzzer/ASan toolchain canary (Z2): present or the fuzz steps are skipped.
step fuzzclang bash -c '
  c="build/clang/usr/bin/clang"
  [[ -x "$c" ]] || { echo "missing: $c - run scripts/fetch_fuzzclang.sh"; exit 1; }
  "$c" --version | head -1'

step build scripts/build_pc_linux.sh --jobs "$JOBS"
# AG4: the staged dist must carry BUILD_INFO naming the commit it was just built from
# (build_pc_linux.sh writes it; a mismatch means the wiring broke or a stale dist slipped in).
step dist_info bash -c '
  bi=dist/rfpc/BUILD_INFO
  [ -f "$bi" ] || { echo "missing $bi (build_pc_linux.sh writes it)"; exit 1; }
  c=$(sed -n "s/^source_commit=//p" "$bi"); h=$(git rev-parse HEAD)
  [ "$c" = "$h" ] || { echo "staged dist built from $c, HEAD is $h"; exit 1; }
  echo "staged BUILD_INFO == HEAD ${c:0:7}, dirty=$(sed -n "s/^dirty=//p" "$bi")"
  # AI5: package freshness — INFORMATIONAL, never fails (mid-cycle drift is normal; AJ2 rebuilds
  # at the final HEAD). Prints the zips'"'"' BUILD_INFO commit against HEAD so staleness is visible.
  for z in dist/open-gtr2-win64 dist/open-gtr2-win64-msvc; do
    [ -f "$z/BUILD_INFO.txt" ] || { echo "$z: no package yet (nothing to compare)"; continue; }
    zc=$(sed -n "s/^source_commit=//p" "$z/BUILD_INFO.txt")
    if [ "$zc" = "$h" ]; then echo "$z: == HEAD"; else echo "$z: STALE — built ${zc:0:7}, HEAD is ${h:0:7} (closeout rebuilds, AJ2)"; fi
  done'
step rf1_serial scripts/smoke_rf1_wine.sh --mode quick --timeout 150 --jobs 1
step gtr2_slots scripts/smoke_gtr2_wine.sh --mode quick --timeout 150 --jobs 2 --tracks "$TRACK" --cars "$CARS"
step ui scripts/smoke_gtr2_ui_wine.sh --mode quick
step check_all python3 -I tools/check_all.py --mode quick --out "$OUT/check_all"

# ---- Phase 2: the heavy suite ----

if [[ "$MODE" != quick ]]; then
  step preflight scripts/ci_preflight.sh --mode normal
  # AI3: the GTR2 material decode's structural tripwire (AE1) — baseline-free by design; the
  # rationale and the four invariants live in the script's header. ~3 min (one bounded wine census).
  step gmtsurvey bash scripts/gmtsurvey_check.sh --mode normal
fi

if [[ "$MODE" == full ]]; then
  # make_release: dirty guard -> zig build -> MSVC build -> package both -> verify both.
  step release scripts/make_release.sh --mode normal --jobs "$JOBS"
  # Belt and braces: the AC1 wording asks for both zips verified explicitly as well.
  step verify_win64 scripts/verify_release_artifact.sh --zip dist/open-gtr2-win64.zip --mode quick
  step verify_msvc scripts/verify_release_artifact.sh --zip dist/open-gtr2-win64-msvc.zip --mode quick
  step msvc scripts/build_pc_msvc_full.sh --mode normal --jobs "$JOBS" --out dist/rfpc_msvc
  step check_all_normal python3 -I tools/check_all.py --mode normal --out "$OUT/check_all_normal"
fi

{
  echo "=== sanity mode=$MODE $(date -Is) ==="
  if [[ ${#FAIL[@]} -eq 0 ]]; then
    echo "ALL GREEN (${#FAIL[@]} failures)"
  else
    echo "${#FAIL[@]} FAILED: ${FAIL[*]}"
  fi
} | tee "$OUT/sanity_${MODE}_summary.txt"

[[ ${#FAIL[@]} -eq 0 ]]
