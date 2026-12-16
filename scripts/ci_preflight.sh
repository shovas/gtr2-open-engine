#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0
# The checks GitHub runs (`.github/workflows/build-check.yml`), locally, before a push. CI's own steps, in its
# order: check_build (the common code and the harness), code_quality --check --base, compileall, gen_physrp
# --check (generated physics-header sync), netfuzz under
# libFuzzer (120 s) and standalone (60 s), filefuzz under libFuzzer (120 s) and standalone (60 s), doc_refs.
# This script runs all of those, plus `check_docs` (our own; CI does not run it), and never needs a file of
# the game.
#
#   scripts/ci_preflight.sh [--mode quick|normal|full] [--jobs N] [--nice N] [--ionice N] [--base REV]
#
#   quick   <=60s:  code_quality --check, doc_refs, compileall, check_docs quick
#   normal  <=5min: quick + check_build + a short run of each fuzzer (libFuzzer where clang exists,
#                   standalone always, ASan where scripts/fetch_sanitizers.sh has been run once, libFuzzer
#                   where scripts/fetch_fuzzclang.sh has been run once)
#   full           : normal replaced by CI's own durations: 120 s under libFuzzer + 60 s standalone, each
#                   fuzzer (and 60 s under AddressSanitizer)
#   --base REV     the revision code_quality also checks the reference file against (default origin/main:
#                  the last push, which is what CI passes as github.event.before)
#
# doc_refs.py needs Python >= 3.11 (possessive quantifiers); this script picks python3.11 when the
# default python3 is older. compileall writes its cache outside the tree (PYTHONPYCACHEPREFIX), so the
# working tree is never dirtied by a preflight.
set -uo pipefail
# AK7: fork-heavy tool — raise the thread ceiling to the hard limit before anything spawns
# (discipline §13 item 7; no root needed — soft may be raised up to hard).
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true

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
mkdir -p build || exit 1   # the last-step log below is repo-relative (discipline 14)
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
SKIP=()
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
# Informational (W9): the per-user task ceiling and the safe --jobs it allows - printed because
# the steps below are exactly the heavy work it watches. Never a step and never a failure here:
# limits are environmental and this preflight's job is CI parity (a FAIL exit from check_limits
# is swallowed on purpose).
LIM=$(bash "$ROOT/scripts/check_limits.sh" --mode quick 2>&1 || true)
echo "=== limits (informational, never fails the preflight) ==="
echo "$LIM" | grep -E 'RLIMIT_NPROC threads|scratch |safe --jobs|check_limits:' || echo "  (no limits output)"
step  "code_quality --check"  "$PY" -I tools/code_quality.py --check --base "$BASE"
step  "doc_refs"              "$PY_DOCREFS" -I tools/doc_refs.py
step  "compileall (tools/cmake/platforms)" python3 -m compileall -q tools cmake platforms
step  "gen_physrp --check"      "$PY" -I tools/gen_physrp.py --check
step  "check_docs --mode quick" python3 scripts/check_docs.py --mode quick
step  "check_tracked_assets"    bash scripts/check_tracked_assets.sh --mode quick
# AK6: shellcheck gate — the tree is clean today (verified 2026-12-15); keep it so. Skipped with
# a reason where shellcheck is absent (never a false failure on a bare host).
if command -v shellcheck >/dev/null 2>&1; then
  step "shellcheck (scripts/tools/hooks)" shellcheck -x scripts/*.sh tools/simtest/*.sh .githooks/*
else
  echo "skip shellcheck (not installed on this host)"
  SKIP+=("shellcheck: not installed")
fi

if [[ "$MODE" != quick ]]; then
  ZLIB=build/pc-linux/release/_deps/zlib-src
  # AK2: lua.h lives in lua-src/src - passing the root (the old path) made check_build's lua_ok
  # false, so theme.c/theme_api.c were SKIPPED in every local run while CI compiles them
  # (--lua "$RUNNER_TEMP/lua/src"). Now the same files are checked here too.
  LUA=build/pc-linux/release/_deps/lua-src/src
  if [[ ! -d "$ZLIB" || ! -d "$LUA" ]]; then
    # AK2(a): a fresh clone has no _deps (a zig build creates them). Fetch the pinned zlib/Lua
    # exactly as build-check.yml does - same URLs, same SHA-256 - so the local run matches CI
    # instead of failing; if the fetch fails, check_build skips with the reason below.
    echo "=== fetch pinned zlib/Lua (the URLs and SHA-256 of build-check.yml) ==="
    if bash -c '
      set -e
      d=build/pc-linux/release/_deps
      mkdir -p "$d"
      if [ ! -d "$d/zlib-src" ]; then
        t=$(mktemp "${TMPDIR:-/tmp}/zlib.XXXXXX.tar.gz")
        curl -fsSL -o "$t" https://github.com/madler/zlib/releases/download/v1.3.2/zlib-1.3.2.tar.gz
        echo "bb329a0a2cd0274d05519d61c667c062e06990d72e125ee2dfa8de64f0119d16  $t" | sha256sum -c -
        mkdir -p "$d/zlib-src"; tar -xzf "$t" -C "$d/zlib-src" --strip-components=1; rm -f "$t"
      fi
      if [ ! -d "$d/lua-src" ]; then
        t=$(mktemp "${TMPDIR:-/tmp}/lua.XXXXXX.tar.gz")
        curl -fsSL -o "$t" https://www.lua.org/ftp/lua-5.4.8.tar.gz
        echo "4f18ddae154e793e46eeab727c59ef1c0c0c2b744e7b94219710d76f530629ae  $t" | sha256sum -c -
        mkdir -p "$d/lua-src"; tar -xzf "$t" -C "$d/lua-src" --strip-components=1; rm -f "$t"
      fi'; then
      echo "ok   fetch pinned zlib/Lua"
    else
      echo "warn pinned fetch failed (network?) - check_build will skip with its reason"
    fi
  fi
  if [[ -d "$ZLIB" && -d "$LUA" ]]; then
    step "check_build (common code + harness)" "$PY" -I tools/check_build.py --zlib "$ZLIB" --lua "$LUA" --target x86_64-linux-gnu --jobs "$JOBS"
  else
    echo "skip check_build (no zlib/lua under build/pc-linux/release/_deps/ and the pinned fetch failed; run ./scripts/build_pc_linux.sh once, or retry with the network)"
    SKIP+=("check_build: no deps (fetch failed)")
  fi
  FUZZ=10
  # The libFuzzer configuration (AddressSanitizer + libFuzzer's own driver) is what CI runs, but it needs a
  # `clang` binary: `zig cc -fsanitize=fuzzer` does not link here (undefined `runner_stop_input_poller`
  # from zig's bundled fuzzer), and this host has no clang outside LLVM's tooling (clangd/clang-check) and
  # no root to install one. So those two steps are SKIPPED with that reason rather than failed (CI's
  # ubuntu-24.04 runner ships clang; there is no hosted run to read - Q7 was cancelled). AddressSanitizer
  # itself no longer depends on clang: the step below runs both fuzzers under ASan+UBSan with gcc and the
  # runtimes `scripts/fetch_sanitizers.sh` fetches once per host (docs/MISSION.md V5).
  # A rootless clang counts too: scripts/fetch_fuzzclang.sh once puts a working clang (driver +
  # libFuzzer runtime) into build/clang; use it when the host has none (docs/MISSION.md Z2).
  if ! command -v clang >/dev/null 2>&1 && [[ -x "$ROOT/build/clang/usr/bin/clang" ]]; then
    PATH="$ROOT/build/clang/usr/bin:$ROOT/build/clang/usr/lib64/llvm22/bin:$PATH"
    LD_LIBRARY_PATH="$ROOT/build/clang/usr/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
    export PATH LD_LIBRARY_PATH
    echo "clang: using the rootless build/clang (scripts/fetch_fuzzclang.sh)"
  fi
  HAVE_CLANG=0
  command -v clang >/dev/null 2>&1 && HAVE_CLANG=1
  if [[ "$MODE" == full ]]; then
    # CI's own durations and configurations: 120 s under libFuzzer and 60 s standalone.
    if [[ "$HAVE_CLANG" -eq 1 ]]; then
      step "netfuzz (libFuzzer, 120s)"  "$PY" -I tools/netfuzz/build.py --libfuzzer --run 120 --out "$PYCACHE/netfuzz-lf"
      step "filefuzz (libFuzzer, 120s)" "$PY" -I tools/filefuzz/build.py --zlib "$ZLIB" --libfuzzer --run 120 --out "$PYCACHE/filefuzz-lf"
    else
      echo "skip netfuzz/filefuzz libFuzzer (no clang on this host - run scripts/fetch_fuzzclang.sh; CI's ubuntu-24.04 runner has it - see Q7)"
      SKIP+=("libfuzzer: no clang")
    fi
    step "netfuzz (standalone, 60s)"  "$PY" -I tools/netfuzz/build.py --run 60  --out "$PYCACHE/netfuzz"
    step "filefuzz (standalone, 60s)" "$PY" -I tools/filefuzz/build.py --zlib "$ZLIB" --run 60  --out "$PYCACHE/filefuzz"
    ASAN_S=60
  else
    # Short runs: the standalone fuzzer always, the libFuzzer build only where clang exists.
    if [[ "$HAVE_CLANG" -eq 1 ]]; then
      step "netfuzz (libFuzzer, short)"  "$PY" -I tools/netfuzz/build.py --libfuzzer --run "$FUZZ" --out "$PYCACHE/netfuzz-lf"
      step "filefuzz (libFuzzer, short)" "$PY" -I tools/filefuzz/build.py --zlib "$ZLIB" --libfuzzer --run "$FUZZ" --out "$PYCACHE/filefuzz-lf"
    else
      echo "skip netfuzz/filefuzz libFuzzer (no clang on this host - run scripts/fetch_fuzzclang.sh; CI's ubuntu-24.04 runner has it - see Q7)"
      SKIP+=("libfuzzer: no clang")
    fi
    step "netfuzz (standalone, short)"  "$PY" -I tools/netfuzz/build.py --run "$FUZZ" --out "$PYCACHE/netfuzz"
    step "filefuzz (standalone, short)" "$PY" -I tools/filefuzz/build.py --zlib "$ZLIB" --run "$FUZZ" --out "$PYCACHE/filefuzz"
    ASAN_S=$FUZZ
  fi
  # AddressSanitizer: no clang needed - gcc plus the runtimes scripts/fetch_sanitizers.sh fetches once per
  # host (dnf download + rpm2cpio, no root; the runtimes live in build/sanitizers, gitignored). Present ->
  # both fuzzers run under ASan+UBSan for the same duration as the standalone step; absent -> skipped with
  # the command that fetches them, the same pattern as the libFuzzer pair above. This is the local half of
  # CI's AddressSanitizer coverage (the libFuzzer pair above is the other half and still needs clang).
  if [[ -f build/sanitizers/lib/libasan.so ]]; then
    step "netfuzz (ASan+UBSan)"  "$PY" -I tools/netfuzz/build.py --asan --run "$ASAN_S" --out "$PYCACHE/netfuzz-asan"
    step "filefuzz (ASan+UBSan)" "$PY" -I tools/filefuzz/build.py --zlib "$ZLIB" --asan --run "$ASAN_S" --out "$PYCACHE/filefuzz-asan"
  else
    echo "skip ASan fuzzers (build/sanitizers absent; run scripts/fetch_sanitizers.sh once)"
    SKIP+=("asan: not fetched")
  fi
fi

rm -rf "$PYCACHE"
if [[ ${#SKIP[@]} -gt 0 ]]; then
  echo "skipped (this host, not a failure): ${SKIP[*]}"
fi
if [[ ${#FAIL[@]} -gt 0 ]]; then
  echo "FAILED: ${FAIL[*]}"
  exit 1
fi
echo "ci_preflight: every step green (mode=$MODE)"
exit 0
