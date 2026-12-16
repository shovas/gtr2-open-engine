#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# scripts/make_release.sh: one command from a clean tree to both verified release zips.
# Chain: dirty guard -> zig build -> MSVC build (staged via --out) -> package both -> verify both
# -> print hashes. Build logs land in build/release/ (gitignored); redirect the run itself to the
# evidence dir when recording a mission task (evidence/j6_make_release.log).
set -euo pipefail
# AK7: fork-heavy tool — raise the thread ceiling to the hard limit before anything spawns
# (discipline §13 item 7; no root needed — soft may be raised up to hard).
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true

MODE=normal
JOBS=$(nproc 2>/dev/null || echo 4)
NICE=10
IONICE=3
SKIP_BUILD=0
ALLOW_DIRTY=0
OUT_NAME=""
ROOT=""

usage() {
  cat <<'U'
usage: scripts/make_release.sh [--mode quick|normal|full] [--jobs N] [--nice N] [--ionice N]
                                [--skip-build] [--out-name NAME] [--allow-dirty] [--root DIR]
  quick   : zig build only, then package + verify both (fast audit path)
  normal  : zig + MSVC builds, package both, verify both including extraction (default)
  full    : as normal, plus the Wine UI smoke on each clean extract (requires --root GTR2_ROOT)
  --skip-build  package/verify the already-staged exes; verify still demands they match HEAD
  --out-name N  zig zip N.zip, MSVC zip N-msvc.zip (default open-gtr2-win64[-msvc])
  --allow-dirty package a dirty tree (BUILD_INFO records dirty=true; for audits, not releases)
U
}
while [[ $# -gt 0 ]]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE="$2"; shift 2;;
    --ionice) IONICE="$2"; shift 2;;
    --skip-build) SKIP_BUILD=1; shift;;
    --out-name) OUT_NAME="$2"; shift 2;;
    --allow-dirty) ALLOW_DIRTY=1; shift;;
    --root) ROOT="$2"; shift 2;;
    -h|--help) usage; exit 0;;
    *) echo "unknown arg: $1" >&2; usage; exit 2;;
  esac
done
case "$MODE" in quick|normal|full) ;; *) echo "invalid --mode: $MODE" >&2; exit 2;; esac
case "$JOBS" in ''|*[!0-9]*) echo "invalid --jobs: $JOBS" >&2; exit 2;; esac
[ "$JOBS" -ge 1 ] || { echo "invalid --jobs: $JOBS (need >= 1)" >&2; exit 2; }
if [ "$MODE" = full ] && [ -z "$ROOT" ]; then
  echo "--mode full needs --root GTR2_ROOT (the clean-extract UI smoke runs on it)" >&2
  exit 2
fi

ROOT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
cd "$ROOT_DIR"
LOGDIR_REL="build/release"
mkdir -p "$LOGDIR_REL"
START=$(date +%s)
step() { echo "[make] $*"; }

# 1. Dirty guard: a release must come from committed source (same rule/exit code as packaging).
if [ "$ALLOW_DIRTY" -eq 0 ]; then
  DIRTY=$(git status --porcelain --untracked-files=all)
  if [ -n "$DIRTY" ]; then
    echo "ERROR: dirty tree (a release must be built from committed source; use --allow-dirty to audit anyway):" >&2
    printf '%s\n' "$DIRTY" | head -20 >&2
    exit 3
  fi
fi
step "mode=$MODE jobs=$JOBS nice=$NICE ionice=$IONICE skip_build=$SKIP_BUILD head=$(git rev-parse --short HEAD)"

# 2. Builds. quick builds the zig artifact only; the MSVC zip then packages the staged exe, and
# verify still fails honestly if that exe's embedded commit is not HEAD.
PKG_ARGS=()
[ "$ALLOW_DIRTY" -eq 1 ] && PKG_ARGS+=(--allow-dirty)
if [ "$SKIP_BUILD" -eq 1 ]; then
  step "--skip-build: packaging the staged exes (dist/rfpc, dist/rfpc_msvc)"
else
  step "zig build (release, jobs=$JOBS)"
  ./scripts/build_pc_linux.sh --mode release --jobs "$JOBS" --nice "$NICE" --ionice "$IONICE" 2>&1 | tee "$LOGDIR_REL/zig_build.log"
  if [ "$MODE" != quick ]; then
    step "MSVC build (normal, jobs=$JOBS, staged to dist/rfpc_msvc)"
    ./scripts/build_pc_msvc_full.sh --mode normal --jobs "$JOBS" --nice "$NICE" --ionice "$IONICE" --out dist/rfpc_msvc 2>&1 | tee "$LOGDIR_REL/msvc_build.log"
  fi
fi

# 3. Package both.
ZIG_NAME="${OUT_NAME:-open-gtr2-win64}"
MSVC_NAME="$ZIG_NAME-msvc"
step "package zig -> dist/$ZIG_NAME.zip"
./scripts/package_win64_release.sh --mode release --out-name "$ZIG_NAME" ${PKG_ARGS[@]+"${PKG_ARGS[@]}"}
step "package MSVC -> dist/$MSVC_NAME.zip"
./scripts/package_msvc_release.sh --mode release --out-name "$MSVC_NAME" ${PKG_ARGS[@]+"${PKG_ARGS[@]}"}

# 4. Verify both (quick: metadata/contents; normal: + extraction; full: + clean-extract UI smoke).
VMODE=normal
[ "$MODE" = quick ] && VMODE=quick
for zip in "dist/$ZIG_NAME.zip" "dist/$MSVC_NAME.zip"; do
  step "verify $zip (mode=$VMODE)"
  VARGS=(--mode "$VMODE" --zip "$zip" --jobs "$JOBS" --nice "$NICE" --ionice "$IONICE")
  [ -n "$ROOT" ] && VARGS+=(--root "$ROOT")
  ./scripts/verify_release_artifact.sh "${VARGS[@]}"
done

# 5. Hashes and provenance, end to end.
step "hashes:"
sha256sum "dist/$ZIG_NAME.zip" "dist/$MSVC_NAME.zip"
for n in "$ZIG_NAME" "$MSVC_NAME"; do
  grep -E '^(source_commit|exe_build_commit|exe_sha256|dirty)=' "dist/$n/BUILD_INFO.txt" | sed "s/^/$n: /"
done
step "done in $(( $(date +%s) - START ))s"
