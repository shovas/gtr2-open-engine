#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0
# Fetches a working clang + libFuzzer runtime WITHOUT root, so the two libFuzzer steps of
# build-check.yml (netfuzz, filefuzz --libfuzzer) can run on a host that has no clang (this one:
# Rocky Linux 9 ships clangd/clang-check but no clang driver, and there is no root - see
# docs/MISSION.md Z2 and DEPENDENCIES.md).
#
#   scripts/fetch_fuzzclang.sh [--out DIR] [--force] [--nice N] [--ionice N]
#
#   --out DIR    where to put it (default build/clang, gitignored; relative to the repo root)
#   --force      re-fetch even if a working clang is already there
#
# It downloads the distro packages with `dnf download` (no root needed), extracts them with
# rpm2cpio into <out>, records their SHA-256 in <out>/MANIFEST.txt, and proves the result with a
# canary: a libFuzzer target that must build with -fsanitize=fuzzer and execute runs.
# Exit 0: present and the canary ran. Exit 2: this host cannot do it (no dnf/rpm2cpio/cpio).
# Then `command -v clang` finds <out>/usr/bin/clang once it is on PATH - scripts/ci_preflight.sh
# picks this directory up automatically (it skips those two steps with this script's name as the
# reason when it is absent). Same pattern as scripts/fetch_sanitizers.sh (V5, ASan/UBSan runtimes).
set -uo pipefail

ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=build/clang
FORCE=0
NICE=10
IONICE=3

usage() {
  cat <<'U'
usage: scripts/fetch_fuzzclang.sh [--out DIR] [--force] [--nice N] [--ionice N]
U
}
while [[ $# -gt 0 ]]; do
  case "$1" in
    --out) OUT="$2"; shift 2;;
    --force) FORCE=1; shift;;
    --nice) NICE="$2"; shift 2;;
    --ionice) IONICE="$2"; shift 2;;
    -h|--help) usage; exit 0;;
    *) echo "unknown arg: $1" >&2; usage >&2; exit 2;;
  esac
done
case "$NICE" in ''|*[!0-9]*) echo "invalid --nice: $NICE" >&2; exit 2;; esac
case "$IONICE" in ''|*[!0-9]*) echo "invalid --ionice: $IONICE" >&2; exit 2;; esac

cd "$ROOT" || exit 2
[[ "$OUT" = /* ]] || OUT="$ROOT/$OUT"
PRIO=()
command -v nice >/dev/null 2>&1 && [[ "$NICE" -ne 0 ]] && PRIO+=(nice -n "$NICE")
command -v ionice >/dev/null 2>&1 && [[ "$IONICE" -ne 0 ]] && PRIO+=(ionice -c "$IONICE")

if ! command -v dnf >/dev/null 2>&1 || ! dnf download --help >/dev/null 2>&1; then
  echo "fuzzclang: no dnf download on this host (dnf-plugins-core) - exit 2"; exit 2
fi
if ! command -v rpm2cpio >/dev/null 2>&1 || ! command -v cpio >/dev/null 2>&1; then
  echo "fuzzclang: no rpm2cpio/cpio on this host - exit 2"; exit 2
fi

clang_env() {  # the environment a fetched clang needs (driver + its libs on the extracted tree)
  PATH="$OUT/usr/bin:$OUT/usr/lib64/llvm22/bin:$PATH"
  LD_LIBRARY_PATH="$OUT/usr/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
  export PATH LD_LIBRARY_PATH
}

canary() {  # 0 = a libFuzzer target builds with -fsanitize=fuzzer and executes runs
  local dir="$OUT/canary" src exe log
  src="$dir/fz.c"; exe="$dir/fz"; log="$dir/fz.log"
  mkdir -p "$dir" || return 1
  cat > "$src" <<'EOF'
/* The canary of scripts/fetch_fuzzclang.sh: a libFuzzer target, nothing else. */
#include <stddef.h>
#include <stdint.h>
int LLVMFuzzerTestOneInput(const uint8_t *d, size_t n) { (void)d; (void)n; return 0; }
EOF
  clang_env
  clang -fsanitize=fuzzer,address,undefined "$src" -o "$exe" >"$log" 2>&1 || {
    echo "fuzzclang: canary build failed:"; tail -5 "$log"; return 1; }
  "$exe" -runs=100 >"$log" 2>&1 || { echo "fuzzclang: canary run failed:"; tail -5 "$log"; return 1; }
  grep -q "Done 100 runs" "$log" || { echo "fuzzclang: canary printed no 'Done 100 runs'"; tail -3 "$log"; return 1; }
  return 0
}

if [[ "$FORCE" -eq 0 && -x "$OUT/usr/bin/clang" ]]; then
  if canary; then
    echo "fuzzclang: already present and canary-passing at $OUT (use --force to re-fetch)"
    exit 0
  fi
  echo "fuzzclang: present but not working - re-fetching"
fi

TMP=$(mktemp -d "${TMPDIR:-/tmp}/fuzzclang.XXXXXX") || exit 2
trap 'rm -rf "$TMP"' EXIT
echo "fuzzclang: fetching clang clang-libs llvm-libs compiler-rt (x86_64) with dnf download ..."
# The explicit set: dnf download --resolve is unreliable about depth here, and these four are the
# driver, its shared libs, and the libFuzzer/ASan runtimes (compiler-rt owns /usr/lib/clang/<v>).
if ! "${PRIO[@]}" dnf download --archlist=x86_64 clang clang-libs llvm-libs compiler-rt \
     --destdir "$TMP" >/dev/null 2>&1; then
  echo "fuzzclang: dnf download failed - exit 2"; exit 2
fi
echo "fuzzclang: $(find "$TMP" -maxdepth 1 -name '*.rpm' | wc -l) packages"

rm -rf "$OUT" || exit 2
mkdir -p "$OUT" || exit 2
for r in "$TMP"/*.rpm; do
  rpm2cpio "$r" 2>/dev/null | (cd "$OUT" && cpio -idm --quiet) || { echo "fuzzclang: extract failed: $r"; exit 2; }
done

clang_env
if ! clang --version >/dev/null 2>&1; then
  echo "fuzzclang: the fetched clang does not run - exit 2"; clang --version 2>&1 | head -3; exit 2
fi
if ! canary; then exit 2; fi

{
  echo "# scripts/fetch_fuzzclang.sh manifest ($(date -Is))"
  (cd "$TMP" && sha256sum ./*.rpm)
  clang --version | head -1
} > "$OUT/MANIFEST.txt"

echo "fuzzclang: OK - $(clang --version | head -1) at $OUT (canary: build + 100 libFuzzer runs)"
echo "fuzzclang: put it on PATH for tools: PATH=\"$OUT/usr/bin:\$PATH\" (ci_preflight finds it itself)"
exit 0
