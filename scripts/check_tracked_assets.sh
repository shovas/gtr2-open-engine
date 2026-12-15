#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0
# The mechanical proprietary/binary guard (docs/PLAN.md, phase 0: "Add mechanical pre-commit/CI
# guard for proprietary/binary patterns"): what may be TRACKED in this repository, checked over
# `git ls-files` - fast and forward-looking; the history-wide scan is R9's
# (evidence/r9_publication_scan.txt), which this complements rather than repeats.
#
#   scripts/check_tracked_assets.sh [--mode quick|normal|full]
#
# Five rules, each from a recorded decision:
#   1. no game-asset extension anywhere in a tracked path. The list is exactly the one R9 scanned
#      the whole history with (.mas .gmt .gto .gms .tm .car .veh .aiw .tdf .gdb .scn .trk .rfm
#      .sd .bik .bk2 .wem .hdr .dds .tga .bmp) - docs/MISSION.md R9.
#   2. no executable/object/archive artifacts (exe, dll, zip, o, a, so, lib, pdb, obj, pyc, ...):
#      the release zips and the DLLs are built and packaged, never tracked (T5/F13 re-checked this).
#   3. every binary-content file lives under the two allowlisted content roots, packs/ and themes/
#      - the project's own content with a licence file beside it (R9). Widening the allowlist is a
#      deliberate one-line edit here, recorded in the commit that makes it.
#   4. no __pycache__ path (R6: the 40 tracked .pyc were untracked and ignored; this keeps them out).
#   5. no machine-absolute home path (/home/<name>) in a tracked file's CONTENT except the documented
#      /home/agentshare exception (AGENTS "Known local exceptions"; discipline 14: prefer \$HOME/xxx).
#      This is the commit-time enforcement of the rule the history scrubs had to cure by rewriting
#      every commit (R10 + 2026-12-14); forward-looking only, the history-wide scans were R9's.
#
# Exit 0: clean. Exit 1: violations, each printed as "FAIL <rule>: <path>". Exit 2: not a checkout.
# --mode exists because every recurring check in this project accepts one (AGENTS.md); this check
# has no depth levels - quick, normal and full behave identically (~2 s either way).
set -uo pipefail

MODE=normal
usage() { echo "usage: $0 [--mode quick|normal|full]"; }
while [[ $# -gt 0 ]]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    -h|--help) usage; exit 0;;
    *) echo "unknown arg: $1" >&2; usage >&2; exit 2;;
  esac
done
case "$MODE" in quick|normal|full) ;; *) echo "invalid --mode: $MODE" >&2; exit 2;; esac

ROOT=$(git rev-parse --show-toplevel 2>/dev/null) || { echo "check_tracked_assets: not a git checkout" >&2; exit 2; }
cd "$ROOT" || exit 2

# R9's game-asset extension list, verbatim (docs/MISSION.md R9).
GAME_EXT='mas|gmt|gto|gms|tm|car|veh|aiw|tdf|gdb|scn|trk|rfm|sd|bik|bk2|wem|hdr|dds|tga|bmp'
# Build/package/object artifacts: never tracked (built by the release chain, ignored by .gitignore).
BIN_EXT='exe|dll|zip|7z|rar|o|a|so|lib|pdb|obj|pyc|pyo|class|jar|iso|img|wasm'
ALLOWED_ROOTS='^(packs|themes)/'

tmp=$(mktemp -d "${TMPDIR:-/tmp}/assets.XXXXXX") || exit 2
trap 'rm -rf "$tmp"' EXIT
git ls-files > "$tmp/list" || exit 2
total=$(wc -l < "$tmp/list")

fail=0
report() { # <rule> <newline-separated paths>
  local rule="$1" p
  while IFS= read -r p; do
    [ -n "$p" ] || continue
    echo "FAIL $rule: $p"
    fail=$((fail + 1))
  done <<< "$2"
}

report "game-asset extension" "$(grep -iE "\.($GAME_EXT)\$" "$tmp/list" || true)"
report "executable/artifact extension" "$(grep -iE "\.($BIN_EXT)\$" "$tmp/list" || true)"
report "__pycache__ path" "$(grep -E '(^|/)__pycache__/' "$tmp/list" || true)"
# Rule 3: content, not extension - batch `file` over everything outside the allowlist (NUL-safe paths).
# `file` pads its per-file output to a column when it gets a list ("path:    binary"), hence the [[:space:]]+.
report "binary content outside packs/, themes/" \
  "$(grep -vE "$ALLOWED_ROOTS" "$tmp/list" | tr '\n' '\0' | xargs -0 -r file --mime-encoding 2>/dev/null | grep -E ':[[:space:]]+binary$' | sed 's/:[[:space:]]*binary$//' || true)"

# Rule 5: contents, per tracked file - a file fails if it has any /home/<name> match that is not
# the agentshare exception (placeholder forms like /home/<name> or \$HOME do not match the pattern).
home_viol=$(while IFS= read -r f; do
  [ -f "$f" ] || continue
  grep -I -E '/home/[A-Za-z0-9_]+' "$f" 2>/dev/null | grep -v '/home/agentshare' >/dev/null 2>&1 && printf '%s\n' "$f"
done < "$tmp/list")
report "machine-absolute home path in content (use \$HOME/xxx; discipline 14)" "$home_viol"

echo "check_tracked_assets: $total tracked files checked (mode=$MODE)"
if [ "$fail" -gt 0 ]; then
  echo "check_tracked_assets: $fail violation(s)"
  exit 1
fi
echo "check_tracked_assets: OK"
