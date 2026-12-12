#!/usr/bin/env sh
# SPDX-License-Identifier: MPL-2.0

# Writes the BUILD_INFO.txt of a release package, honestly: the commit really at HEAD when the
# package is made, whether the tree was dirty (and a hash of what was dirty), the times, the
# toolchain the caller names and the hash of the exe packaged. Never claims a commit that was
# not built: a dirty tree is refused unless --allow-dirty is passed, and is then recorded.
#
# Usage: release_provenance.sh --out FILE --name NAME --mode MODE --builder LABEL
#                              --toolchain TEXT --exe PATH [--allow-dirty]
set -eu

OUT=""
NAME=""
MODE=""
BUILDER=""
TOOLCHAIN=""
EXE=""
ALLOW_DIRTY=0

usage() {
  echo "Usage: $0 --out FILE --name NAME --mode MODE --builder LABEL --toolchain TEXT --exe PATH [--allow-dirty]" >&2
  exit 2
}

while [ $# -gt 0 ]; do
  case "$1" in
    --out) OUT="$2"; shift 2;;
    --name) NAME="$2"; shift 2;;
    --mode) MODE="$2"; shift 2;;
    --builder) BUILDER="$2"; shift 2;;
    --toolchain) TOOLCHAIN="$2"; shift 2;;
    --exe) EXE="$2"; shift 2;;
    --allow-dirty) ALLOW_DIRTY=1; shift;;
    -h|--help) usage;;
    *) echo "Unknown arg: $1" >&2; usage;;
  esac
done

if [ -z "$OUT" ] || [ -z "$NAME" ] || [ -z "$MODE" ] || [ -z "$EXE" ]; then usage; fi
[ -f "$EXE" ] || { echo "ERROR: $EXE not found." >&2; exit 2; }

COMMIT=$(git rev-parse HEAD 2>/dev/null || echo unknown)
SHORT=$(git rev-parse --short HEAD 2>/dev/null || echo unknown)
BRANCH=$(git rev-parse --abbrev-ref HEAD 2>/dev/null || echo unknown)
DESCRIBE=$(git describe --always --dirty 2>/dev/null || echo unknown)
# --untracked-files=all: a repository may hide untracked files by default, and an untracked file is
# part of what a package could miss.
STATUS=$(git status --porcelain --untracked-files=all 2>/dev/null || true)
DIRTY=false
DIRTY_HASH=""
if [ -n "$STATUS" ]; then
  DIRTY=true
  if [ "$ALLOW_DIRTY" != 1 ]; then
    echo "ERROR: the working tree is dirty; commit first or pass --allow-dirty." >&2
    echo "$STATUS" >&2
    exit 3
  fi
  DIRTY_HASH=$(
    { printf '%s\n' "$STATUS"
      printf '%s\n' "$STATUS" | sed 's/^...//' | while IFS= read -r p; do
        [ -f "$p" ] && sha256sum "$p"
      done
    } | sha256sum | cut -d' ' -f1
  )
fi
EXE_SHA=$(sha256sum "$EXE" 2>/dev/null | cut -d' ' -f1 || echo unknown)
EXE_BYTES=$(wc -c < "$EXE" | tr -d ' ')
# The revision the exe carries (orf_version.h: "0.8.0 (1a2b3c4d)"): it names the sources really built, which a
# package made later must not overwrite with a newer HEAD.
EXE_VERSION=$(grep -aoE '[0-9]+\.[0-9]+\.[0-9]+ \([0-9a-f]{4,}\)' "$EXE" 2>/dev/null | head -1 || true)
EXE_COMMIT=""
case "$EXE_VERSION" in
  *"("*")") EXE_COMMIT=$(printf '%s' "$EXE_VERSION" | sed 's/.*(\(.*\))/\1/');;
esac
MATCHES=true
if [ -n "$EXE_COMMIT" ] && [ "$SHORT" != unknown ]; then
  case "$COMMIT" in
    "$EXE_COMMIT"*) ;;
    *) MATCHES=false; echo "WARNING: $EXE was built from $EXE_COMMIT, not HEAD ($SHORT)." >&2;;
  esac
fi
{
  echo "name=$NAME"
  echo "mode=$MODE"
  echo "source_commit=$COMMIT"
  echo "source_commit_short=$SHORT"
  echo "source_branch=$BRANCH"
  echo "source_describe=$DESCRIBE"
  echo "dirty=$DIRTY"
  [ "$DIRTY" = true ] && echo "dirty_paths_sha256=$DIRTY_HASH"
  # Reproducible builds: with SOURCE_DATE_EPOCH set (the packagers set it to the commit's own
  # time) both stamp lines come from it, so two packages of the same sources are byte-identical.
  # Without it the wall clock is recorded, as before.
  _stamp=""
  if [ -n "${SOURCE_DATE_EPOCH:-}" ]; then
    _stamp=$(date -u -d "@$SOURCE_DATE_EPOCH" '+%Y-%m-%d %H:%M:%S %z' 2>/dev/null || echo "")
  fi
  [ -n "${BUILD_START_UTC:-}" ] && echo "build_start_utc=${_stamp:-$BUILD_START_UTC}"
  echo "date_utc=${_stamp:-$(date -u '+%Y-%m-%d %H:%M:%S %z')}"
  echo "toolchain=$TOOLCHAIN"
  echo "platform=windows-x64"
  echo "host=$(uname -srm 2>/dev/null || echo unknown)"
  echo "builder=$BUILDER"
  [ -n "$EXE_VERSION" ] && echo "exe_version=$EXE_VERSION"
  [ -n "$EXE_COMMIT" ] && echo "exe_build_commit=$EXE_COMMIT"
  echo "exe_matches_head=$MATCHES"
  echo "exe_sha256=$EXE_SHA"
  echo "exe_bytes=$EXE_BYTES"
} > "$OUT"
