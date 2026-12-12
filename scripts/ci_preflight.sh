#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0
# The checks GitHub runs (`.github/workflows/build-check.yml`), locally, before a push: the code's
# readability figures, the manuals' references, the Python tools' syntax, the common-code build, and the
# two fuzzers. Nothing here needs a file of the game.
#
#   scripts/ci_preflight.sh [--mode quick|normal|full] [--jobs N] [--nice N] [--ionice N] [--base REV]
#
#   quick   <=60s:  code_quality --check, doc_refs, compileall, check_docs quick
#   normal  <=5min: quick + check_build (the common code and the harness) + a short run of each fuzzer
#   full           : normal + the fuzzers at the durations CI uses (120 s + 60 s each)
#   --base REV     the revision code_quality also checks the reference file against (default origin/main:
#                  the last push, which is what CI passes as github.event.before)
#
# doc_refs.py needs Python >= 3.11 (possessive quantifiers); this script picks python3.11 when the
# default python3 is older. compileall writes its cache outside the tree (PYTHONPYCACHEPREFIX), so the
# working tree is never dirtied by a preflight.
set -uo pipefail

MODE=quick
JOBS=$(nproc 2>/dev/null || echo 4)
NICE=10
IONICE=3
BASE=origin/main
ROOT=$(cd "$(dirname "$0")/.." && pwd)

usage() {
  cat <<'U'
usage: scripts/ci_preflight.sh [--mode quick|normal|full] [--jobs N] [--nice N] [--ionice N] [--base REV]
U
}
while [[ $# -gt 0 ]]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE="$2"; shift 2;;
    --ionice) IONICE="$2"; shift 2;;
    --base) BASE="$2"; shift 2;;
    -h|--help) usage; exit 0;;
    *) echo "unknown arg: $1" >&2; usage >&2; exit 2;;
  esac
done
case "$MODE" in quick|normal|full) ;; *) echo "invalid --mode: $MODE" >&2; exit 2;; esac
case "$JOBS" in ''|*[!0-9]*) echo "invalid --jobs: $JOBS" >&2; exit 2;; esac
[[ "$JOBS" -ge 1 ]] || { echo "invalid --jobs: $JOBS (need >= 1)" >&2; exit 2; }

cd "$ROOT" || exit 1
PRIO=()
command -v nice >/dev/null 2>&1 && [[ "$NICE" -ne 0 ]] && PRIO+=(nice -n "$NICE")
command -v ionice >/dev/null 2>&1 && [[ "$IONICE" -ne 0 ]] && PRIO+=(ionice -c "$IONICE")

# Two interpreters, because this host needs both: the build/fuzz tools call `python -m ziglang`, which is
# installed for the default python3 only, while doc_refs.py needs Python >= 3.11 (possessive quantifiers;
# CI runs 3.12). Using one interpreter for both is what made the first preflight report 366 compile
# failures - ziglang was simply not importable there.
PY=python3
PY_DOCREFS=python3
if ! "$PY" -c 'import sys; print(sys.version_info >= (3, 11))' | grep -q True; then
  if command -v python3.11 >/dev/null 2>&1; then PY_DOCREFS=python3.11; else
    echo "warn: doc_refs needs Python >= 3.11 and python3.11 is not installed; that step will fail" >&2
  fi
fi
if ! "$PY" -c 'import ziglang' >/dev/null 2>&1; then
  echo "warn: $PY cannot import ziglang; check_build and the fuzzers will fail (pip install ziglang)" >&2
fi
PYCACHE=$(mktemp -d "${TMPDIR:-/tmp}/pycache.XXXXXX")
export PYTHONPYCACHEPREFIX="$PYCACHE"

FAIL=()
step() {  # step <name> <command...>
  local name="$1"; shift
  local t0 t1 rc
  t0=$(date +%s)
  echo "=== $name ==="
  "${PRIO[@]}" "$@" >build/ci_preflight_last.log 2>&1
  rc=$?
  t1=$(date +%s)
  if [[ $rc -eq 0 ]]; then
    printf 'ok   %-28s %ss\n' "$name" "$((t1 - t0))"
  else
    printf 'FAIL %-28s %ss (rc=%s)\n' "$name" "$((t1 - t0))" "$rc"
    FAIL+=("$name")
    tail -25 build/ci_preflight_last.log | sed 's/^/     | /'
  fi
  return 0
}

echo "ci_preflight mode=$MODE jobs=$JOBS nice=$NICE ionice=$IONICE base=$BASE python=$($PY --version 2>&1)"
step  "code_quality --check"  "$PY" -I tools/code_quality.py --check --base "$BASE"
step  "doc_refs"              "$PY_DOCREFS" -I tools/doc_refs.py
step  "compileall (tools/cmake/platforms)" python3 -m compileall -q tools cmake platforms
step  "check_docs --mode quick" python3 scripts/check_docs.py --mode quick

if [[ "$MODE" != quick ]]; then
  ZLIB=build/pc-linux/release/_deps/zlib-src
  LUA=build/pc-linux/release/_deps/lua-src
  if [[ -d "$ZLIB" && -d "$LUA" ]]; then
    step "check_build (common code + harness)" "$PY" -I tools/check_build.py --zlib "$ZLIB" --lua "$LUA" --target x86_64-linux-gnu
  else
    echo "skip check_build (no local zlib/lua under build/pc-linux/release/_deps/)"
    FAIL+=("check_build-skipped")
  fi
  FUZZ=10
  [[ "$MODE" == full ]] && FUZZ=0   # 0 = let the fuzzer use its own default durations
  if [[ "$FUZZ" -gt 0 ]]; then
    step "netfuzz (short)"  "$PY" -I tools/netfuzz/build.py --run "$FUZZ" --out "$PYCACHE/netfuzz"
    step "filefuzz (short)" "$PY" -I tools/filefuzz/build.py --zlib "$ZLIB" --run "$FUZZ" --out "$PYCACHE/filefuzz"
  else
    step "netfuzz (CI durations)"  "$PY" -I tools/netfuzz/build.py --run 120 --out "$PYCACHE/netfuzz"
    step "netfuzz (standalone)"     "$PY" -I tools/netfuzz/build.py --run 60  --out "$PYCACHE/netfuzz-zig"
    step "filefuzz (CI durations)" "$PY" -I tools/filefuzz/build.py --zlib "$ZLIB" --run 120 --out "$PYCACHE/filefuzz"
    step "filefuzz (standalone)"    "$PY" -I tools/filefuzz/build.py --zlib "$ZLIB" --run 60  --out "$PYCACHE/filefuzz-zig"
  fi
fi

rm -rf "$PYCACHE"
if [[ ${#FAIL[@]} -gt 0 ]]; then
  echo "FAILED: ${FAIL[*]}"
  exit 1
fi
echo "ci_preflight: every step green (mode=$MODE)"
exit 0
