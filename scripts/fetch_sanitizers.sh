#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0
# Fetches AddressSanitizer + UBSan runtimes for gcc WITHOUT root, so the fuzzers can be built with
# -fsanitize=address,undefined on a host that has no clang (this one: Rocky Linux 9, gcc 11, no clang
# binary - see docs/MISSION.md V5 and DEPENDENCIES.md).
#
#   scripts/fetch_sanitizers.sh [--out DIR] [--force] [--nice N] [--ionice N]
#
#   --out DIR    where to put them (default build/sanitizers, gitignored; relative to the repo root)
#   --force      re-fetch even if they are already there
# It downloads the two distro packages with `dnf download` (no root needed), extracts them with
# rpm2cpio, symlinks the runtimes into <out>/lib, records their SHA-256 in <out>/MANIFEST.txt, and
# proves the result with a canary: a deliberate heap overflow that must be caught by AddressSanitizer.
# Exit 0: present and the canary was caught. Exit 2: this host cannot do it (no dnf/download, no gcc).
# Then tools/netfuzz/build.py --asan and tools/filefuzz/build.py --asan work, and scripts/ci_preflight.sh
# runs them (it skips with this script's name as the reason when they are absent).
set -uo pipefail

ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=build/sanitizers
FORCE=0
NICE=10
IONICE=3

usage() {
  cat <<'U'
usage: scripts/fetch_sanitizers.sh [--out DIR] [--force] [--nice N] [--ionice N]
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
LIB="$OUT/lib"
PRIO=()
command -v nice >/dev/null 2>&1 && [[ "$NICE" -ne 0 ]] && PRIO+=(nice -n "$NICE")
command -v ionice >/dev/null 2>&1 && [[ "$IONICE" -ne 0 ]] && PRIO+=(ionice -c "$IONICE")

canary() {  # 0 = AddressSanitizer caught the planted overflow
  local src="$OUT/canary.c" exe="$OUT/canary" log="$OUT/canary.log" rc
  cat > "$src" <<'EOF'
/* The canary of scripts/fetch_sanitizers.sh: a heap overflow no optimizer can remove (volatile index),
   which AddressSanitizer must catch for the fetched runtimes to be worth anything. */
#include <stdlib.h>
#include <string.h>
int main(void) {
  char *p = malloc(8);
  volatile int i = 8;
  memset(p, 0, 8);
  p[i] = 'x';
  free(p);
  return 0;
}
EOF
  "${PRIO[@]}" gcc -O0 -g -fsanitize=address,undefined -fno-sanitize-recover=all \
      -L "$LIB" -Wl,-rpath,"$LIB" "$src" -o "$exe" > "$OUT/canary.build.log" 2>&1 || return 1
  "$exe" > "$log" 2>&1
  rc=$?
  grep -q 'ERROR: AddressSanitizer: heap-buffer-overflow' "$log" || return 1
  [[ "$rc" -ne 0 ]] || return 1
  return 0
}

if [[ -f "$LIB/libasan.so" && "$FORCE" -eq 0 ]]; then
  if canary; then
    echo "sanitizers: present in ${OUT#"$ROOT"/} (canary caught) - nothing to do"
    exit 0
  fi
  echo "sanitizers: present but the canary failed; re-running with --force" >&2
  FORCE=1
fi

command -v gcc >/dev/null 2>&1 || { echo "sanitizers: no gcc on this host (need gcc with -fsanitize=address)" >&2; exit 2; }
command -v rpm2cpio >/dev/null 2>&1 || { echo "sanitizers: no rpm2cpio on this host" >&2; exit 2; }
command -v cpio >/dev/null 2>&1 || { echo "sanitizers: no cpio on this host" >&2; exit 2; }

mkdir -p "$OUT"
TMP=$(mktemp -d "$OUT/fetch.XXXXXX") || exit 2
trap 'rm -rf "$TMP"' EXIT

got=""
if command -v dnf >/dev/null 2>&1 && dnf download --help >/dev/null 2>&1; then
  echo "sanitizers: fetching libasan + libubsan (x86_64) with dnf download ..."
  if "${PRIO[@]}" dnf download --archlist=x86_64 libasan libubsan --destdir "$TMP" >/dev/null 2>&1; then
    got=dnf
  elif "${PRIO[@]}" dnf download libasan libubsan --destdir "$TMP" >/dev/null 2>&1; then
    got=dnf   # multilib host: i686 copies came too; only x86_64 is used below
  fi
fi
if [[ -z "$got" ]] && command -v yumdownloader >/dev/null 2>&1; then
  echo "sanitizers: fetching with yumdownloader ..."
  (cd "$TMP" && "${PRIO[@]}" yumdownloader --arch x86_64 libasan libubsan >/dev/null 2>&1) && got=yumdownloader
fi
if [[ -z "$got" ]]; then
  echo "sanitizers: cannot download the packages (need 'dnf download' or 'yumdownloader', network to the distro repo)." >&2
  echo "            Alternative: install libasan and libubsan yourself, then point" >&2
  echo "            OPENGTR2_SANITIZERS at a directory holding libasan.so/libubsan.so symlinks." >&2
  exit 2
fi

mapfile -t rpms < <(find "$TMP" -name 'libasan-*.x86_64.rpm' -o -name 'libubsan-*.x86_64.rpm' | sort)
if [[ ${#rpms[@]} -lt 2 ]]; then
  echo "sanitizers: expected libasan and libubsan x86_64 rpms, found ${#rpms[@]}" >&2
  exit 1
fi
rm -rf "$OUT/root" "$LIB"
mkdir -p "$OUT/root" "$LIB"
for r in "${rpms[@]}"; do
  (cd "$OUT/root" && rpm2cpio "$r" | cpio -idm --quiet) || { echo "sanitizers: extract failed: $r" >&2; exit 1; }
done

asan=$(find "$OUT/root" -name 'libasan.so.6.*' -type f | head -1)
ubsan=$(find "$OUT/root" -name 'libubsan.so.1.*' -type f | head -1)
[[ -n "$asan" && -n "$ubsan" ]] || { echo "sanitizers: runtimes not found after extraction" >&2; exit 1; }
rel_asan=${asan#"$OUT/"}
rel_ubsan=${ubsan#"$OUT/"}
ln -sf "../$rel_asan" "$LIB/libasan.so"
ln -sf "../$rel_asan" "$LIB/libasan.so.6"
ln -sf "../$rel_ubsan" "$LIB/libubsan.so"
ln -sf "../$rel_ubsan" "$LIB/libubsan.so.1"
( cd "$TMP" && sha256sum -- *.rpm > "$OUT/MANIFEST.txt" )

if canary; then
  echo "sanitizers: OK - ${#rpms[@]} packages in ${OUT#"$ROOT"/}, canary caught by AddressSanitizer"
  echo "            (tools/netfuzz/build.py --asan, tools/filefuzz/build.py --asan)"
  exit 0
fi
echo "sanitizers: fetched, but the canary was NOT caught - see $OUT/canary.log" >&2
exit 1
