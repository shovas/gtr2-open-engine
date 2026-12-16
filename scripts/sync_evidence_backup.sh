#!/usr/bin/env bash
# Mirror the evidence tree out of ${TMPDIR:-/tmp} (a shared mount systemd-tmpfiles reaps after
# 10 days) into durable storage under $HOME/open-gtr2-backups/ — AG1's retention policy.
#
#   scripts/sync_evidence_backup.sh            incremental copy + SHA-256 manifest + verify
#   scripts/sync_evidence_backup.sh --check    verify the existing manifest only (no copy)
#   scripts/sync_evidence_backup.sh --dest DIR mirror somewhere else
#
# The destination defaults to the newest existing evidence-* dir under the backup root, else a
# fresh evidence-YYYY-MM-DD. The manifest (SHA256SUMS.txt, dest-side, never hashes itself) is
# regenerated on every sync, so it always describes what is actually there.
set -u

usage() {
  echo "usage: $0 [--check] [--dest DIR] [--help]" >&2
  exit 2
}

SRC="${TMPDIR:-/tmp}/open-gtr2/evidence"
ROOT="$HOME/open-gtr2-backups"
CHECK=0
DEST=""
while [ $# -gt 0 ]; do
  case "$1" in
    --check) CHECK=1; shift;;
    --dest) DEST="${2:-}"; [ -n "$DEST" ] || usage; shift 2;;
    -h|--help) usage;;
    *) echo "unknown arg: $1" >&2; usage;;
  esac
done

[ -d "$SRC" ] || { echo "evidence_backup: no evidence tree at $SRC" >&2; exit 1; }

if [ -z "$DEST" ]; then
  # newest evidence-* directory, else today's (find, not ls — SC2012)
  newest=$(find "$ROOT" -maxdepth 1 -type d -name 'evidence-*' -printf '%f\n' 2>/dev/null | sort | tail -1 || true)
  if [ -n "$newest" ]; then DEST="$ROOT/$newest"; else DEST="$ROOT/evidence-$(date +%F)"; fi
fi

MANIFEST="$DEST/SHA256SUMS.txt"

if [ "$CHECK" -eq 1 ]; then
  [ -f "$MANIFEST" ] || { echo "evidence_backup: no manifest at $MANIFEST (run without --check first)" >&2; exit 1; }
  cd "$DEST" || exit 1
  if sha256sum -c "$MANIFEST" --quiet; then
    echo "evidence_backup: check OK — $(wc -l < "$MANIFEST") files, $(du -sh "$DEST" | cut -f1) at $DEST"
    exit 0
  fi
  echo "evidence_backup: CHECK FAILED for $DEST" >&2
  exit 1
fi

mkdir -p "$DEST" || exit 1
# Incremental: cp -a updates what changed, keeps what the source no longer has (a superset is
# fine — evidence is append-only in practice), and preserves mtimes so the reaper's clock stays
# visible in the copy.
cp -a "$SRC/." "$DEST/" || { echo "evidence_backup: copy failed" >&2; exit 1; }
# Manifest built in a temp file OUTSIDE the tree (SC2094: never read+write the same file), then
# moved in — it therefore hashes everything except itself.
M=$(mktemp "${TMPDIR:-/tmp}/evidence_manifest.XXXXXX") || exit 1
(cd "$DEST" && find . -type f ! -name SHA256SUMS.txt -print0 | sort -z | xargs -0 sha256sum) > "$M" || { rm -f "$M"; exit 1; }
mv "$M" "$DEST/SHA256SUMS.txt" || exit 1
cd "$DEST" || exit 1
sha256sum -c SHA256SUMS.txt --quiet || { echo "evidence_backup: verify FAILED" >&2; exit 1; }
echo "evidence_backup: mirrored $(wc -l < SHA256SUMS.txt) files ($(du -sh "$DEST" | cut -f1)) -> $DEST (verify OK)"
