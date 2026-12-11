#!/usr/bin/env sh
set -eu
# Linux-hosted cross-build of Open-rFactor PC target (produces Windows rfpc.exe).
# Best-effort: requires cmake, ninja, python3+ziglang, and a Vulkan SDK headers dir.

NICE_VAL=10
IONICE_VAL=3
JOBS=$(lscpu -p=CPU,CORE,SOCKET 2>/dev/null | grep -v '^#' | awk -F, '{print $2"-"$3}' | sort -u | wc -l)
[ "$JOBS" -gt 0 ] 2>/dev/null || JOBS=$(nproc 2>/dev/null || echo 4)
MODE=release
CLEAN=0
while [ $# -gt 0 ]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE_VAL="$2"; shift 2;;
    --ionice) IONICE_VAL="$2"; shift 2;;
    --clean) CLEAN=1; shift;;
    -h|--help) echo "Usage: $0 [--mode release|debug] [--jobs N] [--nice N] [--ionice N] [--clean]"; exit 0;;
    *) echo "Unknown arg: $1" >&2; exit 2;;
  esac
done

ROOT_DIR=$(CDPATH='' cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT_DIR"

export PATH="$HOME/.local/bin:$PATH"
export VULKAN_SDK="${VULKAN_SDK:-$HOME/tmp/opencode/vulkansdk}"
export RFPC_ZIG="${RFPC_ZIG:-$(python3 -c "import ziglang,os; print(os.path.join(os.path.dirname(ziglang.__file__),'zig'))")}" 

if [ ! -f "$VULKAN_SDK/Include/vulkan/vulkan.h" ]; then
  echo "ERROR: Vulkan headers not found at $VULKAN_SDK/Include/vulkan/vulkan.h" >&2
  echo "Set VULKAN_SDK or create a minimal SDK dir (see docs/PLAN.md)." >&2
  exit 2
fi

BUILD="build/pc-linux/$MODE"
DIST="dist/rfpc-linux-$MODE"
if [ "$CLEAN" -eq 1 ]; then rm -rf "$BUILD"; fi
mkdir -p "$BUILD"

echo "[build] mode=$MODE jobs=$JOBS nice=$NICE_VAL ionice=$IONICE_VAL"
echo "[build] zig=$RFPC_ZIG"
echo "[build] vulkan_sdk=$VULKAN_SDK"

ionice -c 3 -n "$IONICE_VAL" nice -n "$NICE_VAL" \
  cmake -G Ninja -S platforms/pc -B "$BUILD" \
  -DCMAKE_TOOLCHAIN_FILE="$ROOT_DIR/scripts/zig-toolchain-linux.cmake" \
  -DCMAKE_BUILD_TYPE="$(echo "$MODE" | sed 's/release/Release/;s/debug/Debug/')" \
  -DRFPC_VULKAN_SDK="$VULKAN_SDK"

ionice -c 3 -n "$IONICE_VAL" nice -n "$NICE_VAL" \
  cmake --build "$BUILD" -j "$JOBS"

# Restore runtime glslang DLLs (build copies dummy glslang.dll from fake SDK) into both the
# mode dist and dist/rfpc (the directory package_win64_release.sh actually packages).
# J7: both locations are defaults, not fixed paths - override GLANG_BIN/GLANG_DEPS to build on
# another machine (they hold the Vulkan SDK's Bin and the MinGW-w64 packages that supply the
# runtime DLLs; missing files only warn, see restore_dlls).
GLANG_BIN="${GLANG_BIN:-$HOME/tmp/opencode/vulkansdk/Bin}"
GLANG_DEPS="${GLANG_DEPS:-$HOME/tmp/opencode}"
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

echo "[result] build finished. Check $BUILD and $DIST (glslang runtime DLLs restored if available)."
