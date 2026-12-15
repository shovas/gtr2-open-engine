#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0

# Attempt a Windows x64 MSVC build using a local VS2010+SDK7.1 toolchain under Wine.
# This is a host-local proof/wiring script: it documents blockers; it does not require sudo.
# Env overrides:
#   VS2010_ROOT   - VS2010 root containing VC/ and sdk7.1/ (default: known local path)
#   SDK7_X64_LIBS - extracted Windows SDK 7.1 x64 .Lib dir (default: ${TMPDIR:-/tmp}/open-gtr2/sdk7-x64lib-full)
#   WINE          - wine binary (default: $HOME/wine/bin/wine)
#   WINEPREFIX    - wine prefix (default: ${TMPDIR:-/tmp}/open-gtr2/wineprefix-gtr2)
set -euo pipefail

usage() {
  cat <<'USAGE'
usage: scripts/build_pc_msvc.sh [--mode quick|normal|full] [--jobs N] [--nice N] [--ionice N] [--target jca|compile-probe]

Modes:
  quick   compile representative project sources with cl.exe (default)
  normal  quick + attempt cmake configure for rfpc with MSVC-wine toolchain (reports blocker)
  full    normal (same; full MSVC dep build not automated)

Defaults: --mode normal --jobs <physical cores> --nice 10 --ionice 3
USAGE
}

MODE=normal
JOBS=$(nproc 2>/dev/null || echo 4)
NICE=10
IONICE=3
TARGET=compile-probe
while [[ $# -gt 0 ]]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE="$2"; shift 2;;
    --ionice) IONICE="$2"; shift 2;;
    --target) TARGET="$2"; shift 2;;
    -h|--help) usage; exit 0;;
    *) echo "unknown arg: $1" >&2; usage; exit 2;;
  esac
done

ROOT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
# Scratch locations: TMPDIR-aware, empty/unset -> /tmp (scripts/lib_scratch.sh).
# shellcheck source=scripts/lib_scratch.sh
. "$ROOT_DIR/scripts/lib_scratch.sh"
SCRATCH="$(open_gtr2_scratch)" || exit 1
# R1 (publication): the default used to name ANOTHER account's home directory on this lab host.
# It now points at $SCRATCH/vs2010 - a symlink on this machine to wherever the VS2010 tree
# really lives; a different machine sets VS2010_ROOT itself (DEPENDENCIES.md).
VS2010_ROOT=${VS2010_ROOT:-$SCRATCH/vs2010}
SDK7_X64_LIBS=${SDK7_X64_LIBS:-$SCRATCH/sdk7-x64lib-full}
WINE=${WINE:-$HOME/wine/bin/wine}
export WINEPREFIX=${WINEPREFIX:-$SCRATCH/wineprefix-gtr2}
export WINEDEBUG=${WINEDEBUG:--all}
LOGDIR=${LOGDIR:-$SCRATCH/evidence}
# TMPDIR is shared and hard-capped: clean stale work dirs from failed runs, then refuse to
# start a build that cannot fit its ~1 GiB work dir (AGENTS.md "scratch root and its limits").
open_gtr2_gc 1
open_gtr2_check_free 1073741824 "the MSVC probe work dir (~1 GiB)" || exit 2
mkdir -p "$LOGDIR"
STAMP=$(date +%Y%m%d-%H%M%S)
LOG="$LOGDIR/msvc_build_${MODE}_${STAMP}.log"

CL="$VS2010_ROOT/VC/bin/x86_amd64/cl.exe"
LINK="$VS2010_ROOT/VC/bin/x86_amd64/link.exe"
INCLUDE_VC="$VS2010_ROOT/VC/include"
INCLUDE_SDK="$VS2010_ROOT/sdk7.1/Include"
LIB_VC="$VS2010_ROOT/VC/lib/amd64"
LIB_SDK_UCRT="$VS2010_ROOT/sdk7.1/Lib/x64" # may not exist; SDK7.1 extracted libs used below

have() { command -v "$1" >/dev/null 2>&1; }
run() { echo "+ $*" | tee -a "$LOG"; "$@" 2>&1 | tee -a "$LOG"; }

echo "mode=$MODE jobs=$JOBS nice=$NICE ionice=$IONICE" | tee "$LOG"
echo "VS2010_ROOT=$VS2010_ROOT" | tee -a "$LOG"
echo "SDK7_X64_LIBS=$SDK7_X64_LIBS" | tee -a "$LOG"

for p in "$CL" "$LINK" "$INCLUDE_VC" "$INCLUDE_SDK" "$LIB_VC"; do
  if [[ ! -e "$p" ]]; then echo "missing required toolchain path: $p" | tee -a "$LOG"; exit 1; fi
done
if [[ ! -d "$SDK7_X64_LIBS" ]]; then echo "missing SDK7_X64_LIBS: $SDK7_X64_LIBS" | tee -a "$LOG"; exit 1; fi
if [[ ! -x "$WINE" ]]; then echo "missing wine: $WINE" | tee -a "$LOG"; exit 1; fi

# Wine-visible paths (Z: mapping)
z() { echo "Z:${1//\//\\}"; }
WIN_INCLUDE="$(z "$INCLUDE_VC");$(z "$INCLUDE_SDK")"
WIN_LIB="$(z "$LIB_VC");$(z "$SDK7_X64_LIBS")"
if [[ -d "$LIB_SDK_UCRT" ]]; then WIN_LIB="$WIN_LIB;$(z "$LIB_SDK_UCRT")"; fi

TMP="$(open_gtr2_tmpdir msvc-build)"
mkdir -p "$TMP/obj"
echo "TMP=$TMP" | tee -a "$LOG"

export INCLUDE="$WIN_INCLUDE"
export LIB="$WIN_LIB"
# x86_amd64 cl.exe is a 32-bit PE needing mspdb100.dll from VC/bin.
# Symlink the toolchain bin into temp so DLLs resolve from one dir without modifying the source.
BINDIR="$TMP/bin"
mkdir -p "$BINDIR"
for f in "$VS2010_ROOT/VC/bin/x86_amd64"/* "$VS2010_ROOT/VC/bin"/mspdb*.dll "$VS2010_ROOT/VC/bin"/msvcr*.dll "$VS2010_ROOT/VC/bin"/msvcp*.dll "$VS2010_ROOT/Common7/IDE"/*.dll; do
  [ -e "$f" ] || continue
  ln -sf "$f" "$BINDIR/$(basename "$f")" 2>/dev/null || true
done
CL="$BINDIR/cl.exe"
LINK="$BINDIR/link.exe"
echo "BINDIR=$BINDIR target=$TARGET" | tee -a "$LOG"

# minimal zlib include for jca.c probe (avoid mixing Linux system headers)
ZLIB_INC="$TMP/zinc"
mkdir -p "$ZLIB_INC"
for h in zlib.h zconf.h; do
  if [ -f "/usr/include/$h" ]; then cp -f "/usr/include/$h" "$ZLIB_INC/"; fi
  if [ -f "$ROOT_DIR/build/pc-linux/release/_deps/zlib-src/$h" ]; then cp -f "$ROOT_DIR/build/pc-linux/release/_deps/zlib-src/$h" "$ZLIB_INC/"; fi
done
compile_one() {
  local src="$1" obj="$2"
  run "$WINE" "$CL" /nologo /c /O2 /W3 /D_CRT_SECURE_NO_WARNINGS /DWIN32 /D_WINDOWS \
    "/I$(z "$ROOT_DIR/game")" "/I$(z "$ROOT_DIR/src/shared")" "/I$(z "$ROOT_DIR/src/platform")" \
    "/I$(z "$ZLIB_INC")" \
    "/Fo$(z "$obj")" "$(z "$src")"
}

echo "== compile probe ==" | tee -a "$LOG"
compile_one "$ROOT_DIR/game/jca.c" "$TMP/obj/jca.obj"
compile_one "$ROOT_DIR/game/jca_tables_gpl2.c" "$TMP/obj/jca_tables_gpl2.obj"

# Small standalone link proof using main-less objects is not possible; create tiny harness
cat > "$TMP/jca_probe.c" << 'C'
#include <stdio.h>
unsigned char *jca_decrypt(const unsigned char *in, int in_len, int *out_len);
int main(void){ int out=0; unsigned char *p=jca_decrypt((const unsigned char*)"x",1,&out); printf("p=%p out=%d\n",(void*)p,out); return 0; }
C
run "$WINE" "$CL" /nologo /c /O2 /W3 /D_CRT_SECURE_NO_WARNINGS /DWIN32 /D_WINDOWS \
  "/I$(z "$ROOT_DIR/game")" "/Fo$(z "$TMP/obj/jca_probe.obj")" "$(z "$TMP/jca_probe.c")"
set +e
run "$WINE" "$LINK" /nologo "/OUT:$(z "$TMP/jca_probe.exe")" "$(z "$TMP/obj/jca_probe.obj")" "$(z "$TMP/obj/jca.obj")" "$(z "$TMP/obj/jca_tables_gpl2.obj")" kernel32.lib user32.lib
LINK_RC=$?
set -e
if [[ $LINK_RC -eq 0 ]]; then
  run "$WINE" "$TMP/jca_probe.exe" || true
  echo "PASS compile+link probe (jca) -> $TMP/jca_probe.exe" | tee -a "$LOG"
else
  echo "COMPILE PASS (jca.c, jca_tables_gpl2.c). Link probe needs zlib (unresolved uncompress) - expected without MSVC-built zlib." | tee -a "$LOG"
  echo "BLOCKER for full link: provide MSVC-built zlib and other deps." | tee -a "$LOG"
fi

if [[ "$MODE" == "quick" ]]; then
  echo "quick mode done (skipping cmake configure)" | tee -a "$LOG"
  exit 0
fi

echo "== cmake MSVC configure attempt ==" | tee -a "$LOG"
# cmake expects cl.exe to work as a host compiler; Wine-wrapped cl.exe usually breaks detection.
# We still attempt and capture the blocker.
BUILD="$ROOT_DIR/build/pc-msvc-wine"
mkdir -p "$BUILD"
WRAP="$TMP/wrap"; mkdir -p "$WRAP"
cat > "$WRAP/cl.exe" <<WRAP
#!/usr/bin/env bash
export WINEPREFIX='$WINEPREFIX' WINEDEBUG='${WINEDEBUG:--all}' INCLUDE='$WIN_INCLUDE' LIB='$WIN_LIB'
exec '$WINE' '$CL' "\$@"
WRAP
cat > "$WRAP/link.exe" <<WRAP
#!/usr/bin/env bash
export WINEPREFIX='$WINEPREFIX' WINEDEBUG='${WINEDEBUG:--all}' INCLUDE='$WIN_INCLUDE' LIB='$WIN_LIB'
exec '$WINE' '$LINK' "\$@"
WRAP
cat > "$WRAP/lib.exe" <<WRAP
#!/usr/bin/env bash
export WINEPREFIX='$WINEPREFIX' WINEDEBUG='${WINEDEBUG:--all}' INCLUDE='$WIN_INCLUDE' LIB='$WIN_LIB'
exec '$WINE' '$VS2010_ROOT/VC/bin/x86_amd64/lib.exe' "\$@"
WRAP
chmod +x "$WRAP/cl.exe" "$WRAP/link.exe" "$WRAP/lib.exe"

set +e
(
  cd "$BUILD"
  CC="$WRAP/cl.exe" CXX="$WRAP/cl.exe" \
  run cmake -S "$ROOT_DIR/platforms/pc" -B "$BUILD" -G Ninja \
    -DCMAKE_SYSTEM_NAME=Windows \
    -DCMAKE_C_COMPILER="$WRAP/cl.exe" \
    -DCMAKE_CXX_COMPILER="$WRAP/cl.exe" \
    -DCMAKE_LINKER="$WRAP/link.exe" \
    -DCMAKE_AR="$WRAP/lib.exe" \
    -DCMAKE_BUILD_TYPE=Release \
    -DORF_BUILD_TOOLS=OFF
) 
RC=$?
set -e
echo "cmake_configure_exit=$RC" | tee -a "$LOG"
if [[ $RC -ne 0 ]]; then
  echo "BLOCKER: cmake configure with wine-wrapped MSVC failed (expected). See $LOG" | tee -a "$LOG"
  exit 0
fi
echo "cmake configure succeeded unexpectedly; attempting build" | tee -a "$LOG"
run cmake --build "$BUILD" -j "$JOBS" || { echo "BLOCKER: build failed. See $LOG" | tee -a "$LOG"; exit 0; }
