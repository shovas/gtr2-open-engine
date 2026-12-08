#!/usr/bin/env sh
set -eu
# Import Open-rFactor source snapshot (no .git) into this repo for adaptation.
# Default is dry-run. Pass --execute to copy.

SRC="../Open-rFactor"
DST="."
MODE="dry-run"
while [ $# -gt 0 ]; do
  case "$1" in
    --source) SRC="$2"; shift 2;;
    --dest) DST="$2"; shift 2;;
    --execute) MODE="execute"; shift;;
    --dry-run) MODE="dry-run"; shift;;
    -h|--help) echo "Usage: $0 [--source ../Open-rFactor] [--dest .] [--dry-run|--execute]"; exit 0;;
    *) echo "Unknown arg: $1" >&2; exit 2;;
  esac
done

if [ ! -d "$SRC/.git" ] && [ ! -f "$SRC/VERSION" ]; then
  echo "ERROR: source does not look like Open-rFactor checkout: $SRC" >&2
  exit 2
fi

echo "[plan] source=$SRC"
echo "[plan] dest=$DST"
echo "[plan] mode=$MODE"
echo "[info] upstream version: $(cat "$SRC/VERSION" 2>/dev/null || echo unknown)"
echo "[info] upstream commit: $(git -C "$SRC" rev-parse --short HEAD 2>/dev/null || echo unknown)"

if [ "$MODE" != "execute" ]; then
  echo "[dry-run] would rsync source tree (excluding .git) into dest, preserving LICENSE/NOTICE review requirement"
  echo "[dry-run] re-run with --execute after reviewing LICENSE/NOTICE obligations"
  exit 0
fi

rsync -a --exclude='.git/' "$SRC"/ "$DST"/
echo "[done] imported snapshot. Review LICENSE/NOTICE and record upstream commit in CHANGES.md/knowledge."
