#!/usr/bin/env sh
# SPDX-License-Identifier: MPL-2.0

set -eu
# Linux-hosted cross-build of Open-rFactor PC target (produces Windows rfpc.exe).
# Best-effort: requires cmake, ninja, python3+ziglang, and a Vulkan SDK headers dir.

NICE_VAL=10
IONICE_VAL=3
JOBS=$(lscpu -p=CPU,CORE,SOCKET 2>/dev/null | grep -v '^#' | awk -F, '{print $2"-"$3}' | sort -u | wc -l)
[ "$JOBS" -gt 0 ] 2>/dev/null || JOBS=$(nproc 2>/dev/null || echo 4)
MODE=release
CLEAN=0
SAN=""
while [ $# -gt 0 ]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE_VAL="$2"; shift 2;;
    --ionice) IONICE_VAL="$2"; shift 2;;
    --clean) CLEAN=1; shift;;
    --sanitize) SAN="$2"; shift 2;;
    -h|--help) echo "Usage: $0 [--mode release|debug] [--jobs N] [--nice N] [--ionice N] [--clean] [--sanitize undefined]
  --sanitize VAL  build with -fsanitize=VAL (K9: 'undefined' works for x86_64-windows-gnu with zig;
                  'address' does not - zig ships no ASan runtime for that target, lld-link fails on
                  __asan_init). Uses its own build dir (build/pc-linux/<mode>-<val>) and its own
                  output (dist/rfpc-<mode>-<val>), leaving dist/rfpc untouched."; exit 0;;
    *) echo "Unknown arg: $1" >&2; exit 2;;
  esac
done

ROOT_DIR=$(CDPATH='' cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT_DIR"

export PATH="$HOME/.local/bin:$PATH"
# Scratch locations: TMPDIR-aware, empty/unset -> /tmp (scripts/lib_scratch.sh).
# shellcheck source=scripts/lib_scratch.sh
. "$ROOT_DIR/scripts/lib_scratch.sh"
SCRATCH="$(open_gtr2_scratch)" || exit 1
export VULKAN_SDK="${VULKAN_SDK:-$SCRATCH/vulkansdk}"
export RFPC_ZIG="${RFPC_ZIG:-$(python3 -c "import ziglang,os; print(os.path.join(os.path.dirname(ziglang.__file__),'zig'))")}" 

if [ ! -f "$VULKAN_SDK/Include/vulkan/vulkan.h" ]; then
  echo "ERROR: Vulkan headers not found at $VULKAN_SDK/Include/vulkan/vulkan.h" >&2
  echo "Set VULKAN_SDK or create a minimal SDK dir (see docs/PLAN.md)." >&2
  exit 2
fi

BUILD="build/pc-linux/$MODE"
DIST="dist/rfpc-linux-$MODE"
# K9: a sanitizer build keeps its own build dir and its own output so it cannot clobber the
# release dist. The flags go to the compiler and the link (zig cc accepts both for this target).
SAN_CFLAGS=""
SAN_OUT=""
if [ -n "$SAN" ]; then
  BUILD="$BUILD-$SAN"
  DIST="$DIST-$SAN"
  SAN_CFLAGS="-fsanitize=$SAN -fsanitize-recover=$SAN"
  SAN_OUT="dist/rfpc-$MODE-$SAN"
fi
if [ "$CLEAN" -eq 1 ]; then rm -rf "$BUILD"; fi
mkdir -p "$BUILD"

echo "[build] mode=$MODE jobs=$JOBS nice=$NICE_VAL ionice=$IONICE_VAL${SAN:+ sanitize=$SAN}"
echo "[build] zig=$RFPC_ZIG"
echo "[build] vulkan_sdk=$VULKAN_SDK"

ionice -c 3 -n "$IONICE_VAL" nice -n "$NICE_VAL" \
  cmake -G Ninja -S platforms/pc -B "$BUILD" \
  -DCMAKE_TOOLCHAIN_FILE="$ROOT_DIR/scripts/zig-toolchain-linux.cmake" \
  -DCMAKE_BUILD_TYPE="$(echo "$MODE" | sed 's/release/Release/;s/debug/Debug/')" \
  -DRFPC_VULKAN_SDK="$VULKAN_SDK" \
  ${SAN_OUT:+-DRFPC_DIST="$ROOT_DIR/$SAN_OUT"} \
  ${SAN_CFLAGS:+-DCMAKE_C_FLAGS="$SAN_CFLAGS" -DCMAKE_EXE_LINKER_FLAGS="$SAN_CFLAGS"}

ionice -c 3 -n "$IONICE_VAL" nice -n "$NICE_VAL" \
  cmake --build "$BUILD" -j "$JOBS"

# Restore runtime glslang DLLs (build copies dummy glslang.dll from fake SDK) into both the
# mode dist and dist/rfpc (the directory package_win64_release.sh actually packages).
# J7: both locations are defaults, not fixed paths - override GLANG_BIN/GLANG_DEPS to build on
# another machine (they hold the Vulkan SDK's Bin and the MinGW-w64 packages that supply the
# runtime DLLs; missing files only warn, see restore_dlls).
GLANG_BIN="${GLANG_BIN:-$SCRATCH/vulkansdk/Bin}"
GLANG_DEPS="${GLANG_DEPS:-$SCRATCH}"
restore_dlls() {
  tgt="$1"
  [ -d "$tgt" ] || return 0
  if [ -f "$GLANG_BIN/glslang.dll" ]; then cp "$GLANG_BIN/glslang.dll" "$tgt/" 2>/dev/null || true; fi
  for f in   "$GLANG_DEPS/gcc14/mingw64/bin/libstdc++-6.dll"   "$GLANG_DEPS/gcc14/mingw64/bin/libgcc_s_seh-1.dll"   "$GLANG_DEPS/winp/mingw64/bin/libwinpthread-1.dll"   "$GLANG_DEPS/spirv/mingw64/bin/libSPIRV-Tools.dll"   "$GLANG_DEPS/spirv/mingw64/bin/libSPIRV-Tools-opt.dll"   "$GLANG_DEPS/spirv/mingw64/bin/libSPIRV-Tools-shared.dll"   "$GLANG_DEPS/glslangpkg/mingw64/bin/libglslang-default-resource-limits.dll"; do
    if [ -f "$f" ]; then cp "$f" "$tgt/" 2>/dev/null || true; fi
  done
}
restore_dlls "$DIST"
restore_dlls "dist/rfpc"
[ -n "$SAN_OUT" ] && restore_dlls "$SAN_OUT"

# AG4 (2026-12-15): the staged dist carries its provenance too, so "dist == HEAD" is provable
# without a rebuild (the release_provenance.sh writer the packages use). --allow-dirty: builds
# from a dirty dev tree are normal and are recorded honestly (dirty=true), never hidden; a
# failure here warns instead of failing the build.
if [ -f "dist/rfpc/rfpc.exe" ]; then
  scripts/release_provenance.sh --out "dist/rfpc/BUILD_INFO" --name "rfpc (staged dist)" --mode "$MODE" \
    --builder "linux-cross-zig" --toolchain "zig cc cross-compile to Windows x64 (staged dist; see the build log)" \
    --exe "dist/rfpc/rfpc.exe" --allow-dirty \
    || echo "[build] WARNING: could not write dist/rfpc/BUILD_INFO" >&2
fi

echo "[result] build finished. Check $BUILD and $DIST (glslang runtime DLLs restored if available)."
