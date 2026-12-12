#!/usr/bin/env sh
# SPDX-License-Identifier: MPL-2.0

set -eu
# Import Open-rFactor source snapshot (no .git) for adaptation.
# Default is dry-run. Pass --execute to copy.
# Safety: preserves Open-GTR2-owned files unless --force-overwrite is given.

SRC="../Open-rFactor"
DST="."
MODE="dry-run"
FORCE=0
while [ $# -gt 0 ]; do
  case "$1" in
    --source) SRC="$2"; shift 2;;
    --dest) DST="$2"; shift 2;;
    --execute) MODE="execute"; shift;;
    --dry-run) MODE="dry-run"; shift;;
    --force-overwrite) FORCE=1; shift;;
    -h|--help) echo "Usage: $0 [--source ../Open-rFactor] [--dest .] [--dry-run|--execute] [--force-overwrite]"; exit 0;;
    *) echo "Unknown arg: $1" >&2; exit 2;;
  esac
done

if [ ! -d "$SRC/.git" ] && [ ! -f "$SRC/VERSION" ]; then
  echo "ERROR: source does not look like Open-rFactor checkout: $SRC" >&2
  exit 2
fi

echo "[plan] source=$SRC"
echo "[plan] dest=$DST"
echo "[plan] mode=$MODE force_overwrite=$FORCE"
echo "[info] upstream version: $(cat "$SRC/VERSION" 2>/dev/null || echo unknown)"
echo "[info] upstream commit: $(git -C "$SRC" rev-parse --short HEAD 2>/dev/null || echo unknown)"

# Files we own locally and should not silently overwrite.
PROTECT="README.md AGENTS.md CHANGES.md FEATURES.md CAPABILITIES.md DEPENDENCIES.md LICENSE NOTICE .gitignore docs/PLAN.md docs/ISIMOTOR.md docs/AGENTSHARE.md docs/OPEN_RFACTOR.md knowledge scripts .githooks"

echo "[info] protected paths (kept unless --force-overwrite): $PROTECT"
if [ "$MODE" != "execute" ]; then
  echo "[dry-run] would rsync source tree (excluding .git) into dest"
  echo "[dry-run] re-run with --execute after reviewing LICENSE/NOTICE obligations"
  exit 0
fi

EXCLUDES="--exclude=.git/"
if [ "$FORCE" -ne 1 ]; then
  for p in $PROTECT; do EXCLUDES="$EXCLUDES --exclude=$p"; done
fi

# shellcheck disable=SC2086
rsync -a $EXCLUDES "$SRC"/ "$DST"/
echo "[done] imported snapshot (protected files preserved=$((1-FORCE))). Review LICENSE/NOTICE and record upstream commit in CHANGES.md/knowledge."
