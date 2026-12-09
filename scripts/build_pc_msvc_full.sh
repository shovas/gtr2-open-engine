#!/usr/bin/env bash
# Full-ish pure-MSVC (VS2010 cl.exe/link.exe/lib.exe under Wine) build attempt for rfpc.
# Builds C deps (zlib,lua) + all rfpc game/platform C sources with MSVC, then attempts link.
# Third-party C++ deps (glslang/spirv-tools) and prebuilt SDL3/ffmpeg are reported as blockers
# when MSVC-built versions are unavailable.
set -euo pipefail
usage(){ cat <<'U'
usage: scripts/build_pc_msvc_full.sh [--mode quick|normal|full] [--jobs N] [--nice N] [--ionice N]
  quick  : compile zlib+lua+jca probe with MSVC (same as build_pc_msvc.sh quick)
  normal : compile zlib+lua+all rfpc game/platform C objects with MSVC; attempt link (default)
  full   : normal + attempt to build ffmpeg objects if sources present (best effort)
U
}
MODE=normal; JOBS=$(nproc 2>/dev/null||echo 4); NICE=10; IONICE=3
while [[ $# -gt 0 ]]; do case "$1" in --mode) MODE="$2"; shift 2;; --jobs) JOBS="$2"; shift 2;; --nice) NICE="$2"; shift 2;; --ionice) IONICE="$2"; shift 2;; -h|--help) usage; exit 0;; *) echo "unknown arg: $1">&2; usage; exit 2;; esac; done
ROOT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
VS2010_ROOT=${VS2010_ROOT:-/<host>/home/<account>/tiw-gtr2/gtr2-recompile-deps/vs2010}
SDK7_X64_LIBS=${SDK7_X64_LIBS:-$HOME/tmp/opencode/sdk7-x64lib-full}
WINE=${WINE:-$HOME/wine/bin/wine}
export WINEPREFIX=${WINEPREFIX:-$HOME/tmp/opencode/wineprefix-gtr2}
export WINEDEBUG=${WINEDEBUG:--all}
LOGDIR=${LOGDIR:-$HOME/tmp/opencode/evidence}
mkdir -p "$LOGDIR"
STAMP=$(date +%Y%m%d-%H%M%S)
LOG="$LOGDIR/msvc_full_${MODE}_${STAMP}.log"
z(){ echo "Z:${1//\//\\}"; }
TMP="$HOME/tmp/opencode/msvc-full-$STAMP"
mkdir -p "$TMP/obj" "$TMP/lib" "$TMP/bin"
# symlink tool bin
for f in "$VS2010_ROOT/VC/bin/x86_amd64"/* "$VS2010_ROOT/VC/bin"/mspdb*.dll "$VS2010_ROOT/VC/bin"/msvcr*.dll "$VS2010_ROOT/VC/bin"/msvcp*.dll "$VS2010_ROOT/Common7/IDE"/*.dll; do [ -e "$f" ] || continue; ln -sf "$f" "$TMP/bin/$(basename "$f")" 2>/dev/null || true; done
CL="$TMP/bin/cl.exe"; LINK="$TMP/bin/link.exe"; LIBEXE="$TMP/bin/lib.exe"
WIN_INCLUDE="$(z "$VS2010_ROOT/VC/include");$(z "$VS2010_ROOT/sdk7.1/Include")"
WIN_LIB="$(z "$VS2010_ROOT/VC/lib/amd64");$(z "$SDK7_X64_LIBS")"
export INCLUDE="$WIN_INCLUDE" LIB="$WIN_LIB"
log(){ echo "$*" | tee -a "$LOG"; }
run(){ echo "+ $*" | tee -a "$LOG"; "$@" 2>&1 | tee -a "$LOG"; }
cc_one(){ local obj="$1"; shift; mkdir -p "$(dirname "$obj")"; run "$WINE" "$CL" /nologo /c /O2 /W3 /D_CRT_SECURE_NO_WARNINGS /DWIN32 /D_WINDOWS /DWIN64 /DNDEBUG "$@" "/Fo$(z "$obj")"; }
log "mode=$MODE jobs=$JOBS nice=$NICE ionice=$IONICE"
log "VS2010_ROOT=$VS2010_ROOT"
log "SDK7_X64_LIBS=$SDK7_X64_LIBS"
log "TMP=$TMP"
for p in "$VS2010_ROOT/VC/bin/x86_amd64/cl.exe" "$VS2010_ROOT/VC/bin/x86_amd64/link.exe" "$VS2010_ROOT/VC/bin/x86_amd64/lib.exe" "$SDK7_X64_LIBS"; do [ -e "$p" ] || { log "missing: $p"; exit 1; }; done

# zlib include
ZINC="$TMP/zinc"; mkdir -p "$ZINC"
for h in zlib.h zconf.h; do [ -f "/usr/include/$h" ] && cp -f "/usr/include/$h" "$ZINC/"; [ -f "$ROOT_DIR/build/pc-linux/release/_deps/zlib-src/$h" ] && cp -f "$ROOT_DIR/build/pc-linux/release/_deps/zlib-src/$h" "$ZINC/"; done

log "== build zlib (MSVC) =="
ZLIB_SRC="$ROOT_DIR/build/pc-linux/release/_deps/zlib-src"
ZLIB_OBJS=()
if [ -d "$ZLIB_SRC" ]; then
  for src in adler32.c compress.c crc32.c deflate.c gzclose.c gzlib.c gzread.c gzwrite.c infback.c inffast.c inflate.c inftrees.c trees.c uncompr.c zutil.c; do
    if [ -f "$ZLIB_SRC/$src" ]; then
      obj="$TMP/obj/zlib/${src%.c}.obj"
      cc_one "$obj" "/I$(z "$ZLIB_SRC")" "/I$(z "$ZINC")" "$(z "$ZLIB_SRC/$src")"
      ZLIB_OBJS+=("$(z "$obj")")
    fi
  done
  run "$WINE" "$LIBEXE" /nologo "/OUT:$(z "$TMP/lib/zlib.lib")" "${ZLIB_OBJS[@]}"
  log "PASS zlib.lib"
else
  log "BLOCKER: zlib source not found at $ZLIB_SRC"
fi

log "== build lua (MSVC) =="
LUA_SRC="$ROOT_DIR/build/pc-linux/release/_deps/lua-src/src"
LUA_OBJS=()
if [ -d "$LUA_SRC" ]; then
  for src in lapi.c lcode.c lctype.c ldebug.c ldo.c ldump.c lfunc.c lgc.c llex.c lmem.c lobject.c lopcodes.c lparser.c lstate.c lstring.c ltable.c ltm.c lundump.c lvm.c lzio.c lauxlib.c lbaselib.c lcorolib.c ldblib.c liolib.c lmathlib.c loadlib.c loslib.c lstrlib.c ltablib.c lutf8lib.c linit.c; do
    if [ -f "$LUA_SRC/$src" ]; then
      obj="$TMP/obj/lua/${src%.c}.obj"
      cc_one "$obj" "/I$(z "$LUA_SRC")" "$(z "$LUA_SRC/$src")" || { log "WARN lua $src failed"; }
      [ -f "$obj" ] && LUA_OBJS+=("$(z "$obj")")
    fi
  done
  if [ ${#LUA_OBJS[@]} -gt 0 ]; then
    run "$WINE" "$LIBEXE" /nologo "/OUT:$(z "$TMP/lib/lua.lib")" "${LUA_OBJS[@]}"
    log "PASS lua.lib (${#LUA_OBJS[@]} objs)"
  fi
else
  log "BLOCKER: lua source not found at $LUA_SRC"
fi

if [[ "$MODE" == "quick" ]]; then log "quick mode done"; exit 0; fi

log "== compile rfpc game/platform C sources (MSVC) =="
# collect sources (same as ninja)
GAME_SRCS=()
while IFS= read -r f; do GAME_SRCS+=("$f"); done < <(cd "$ROOT_DIR" && ls game/*.c game/third_party/*.c game/third_party/monocypher/*.c game/third_party/lzma/*.c 2>/dev/null)
PLAT_SRCS=(src/platform/plat_pc.c src/platform/plat_pc_fs.c src/platform/plat_pc_input.c src/platform/plat_pc_dinput.c src/platform/plat_pc_xinput.c src/platform/plat_pc_vidmode.c src/platform/plat_pc_net.c shared/orf_vidmode.c shared/orf_config.c shared/orf_wheels.c src/gfx/gfx_pc.c src/gfx/gfx_null.c src/vulkan/vk_core.c src/vulkan/vk_mem.c src/vulkan/vk_frame.c src/vulkan/vk_tex.c src/vulkan/vk_prog.c src/vulkan/vk_hlsl.c src/vulkan/vk_tone.c src/vulkan/vk_post.c src/vulkan/vk_rain.c src/vulkan/vk_glass.c game/bink.c)
# excludes? keep same set roughly
FAIL=0; OK=0
for src in "${GAME_SRCS[@]}" "${PLAT_SRCS[@]}"; do
  [ -f "$ROOT_DIR/$src" ] || continue
  obj="$TMP/obj/rfpc/${src%.c}.obj"
  mkdir -p "$(dirname "$obj")"
  # per-source includes
  INC=( "/I$(z "$ROOT_DIR/game")" "/I$(z "$ROOT_DIR/src")" "/I$(z "$ROOT_DIR/src/platform")" "/I$(z "$ROOT_DIR/src/gfx")" "/I$(z "$ROOT_DIR/src/vulkan")" "/I$(z "$ROOT_DIR/src/shared")" "/I$(z "$ROOT_DIR/shared")" "/I$(z "$ROOT_DIR/game/third_party")" "/I$(z "$ROOT_DIR/game/third_party/monocypher")" "/I$(z "$ROOT_DIR/game/third_party/lzma")" "/I$(z "$ZINC")" "/I$(z "$LUA_SRC")" )
  # SDL3/ffmpeg/glslang includes if present
  [ -d "$ROOT_DIR/build/pc-linux/release/_deps/sdl3-src/include" ] && INC+=( "/I$(z "$ROOT_DIR/build/pc-linux/release/_deps/sdl3-src/include")" )
  [ -d "$ROOT_DIR/build/pc-linux/release/_deps/ffmpeg-src" ] && INC+=( "/I$(z "$ROOT_DIR/build/pc-linux/release/_deps/ffmpeg-src")" )
  [ -d "$ROOT_DIR/build/pc-linux/release/_deps/glslang-src" ] && INC+=( "/I$(z "$ROOT_DIR/build/pc-linux/release/_deps/glslang-src")" )
  set +e
  cc_one "$obj" "${INC[@]}" "$(z "$ROOT_DIR/$src")" >>"$LOG" 2>&1
  rc=$?
  set -e
  if [ $rc -eq 0 ]; then OK=$((OK+1)); else FAIL=$((FAIL+1)); echo "FAIL $src (rc=$rc)" | tee -a "$LOG"; fi
done
log "compile objects: ok=$OK fail=$FAIL"

log "== link attempt =="
OBJS=()
while IFS= read -r o; do OBJS+=("$(z "$o")"); done < <(find "$TMP/obj/rfpc" -name '*.obj' -type f | sort)
if [ ${#OBJS[@]} -eq 0 ]; then log "BLOCKER: no objects to link"; exit 0; fi
LIBS=()
[ -f "$TMP/lib/zlib.lib" ] && LIBS+=("$(z "$TMP/lib/zlib.lib")")
[ -f "$TMP/lib/lua.lib" ] && LIBS+=("$(z "$TMP/lib/lua.lib")")
# SDL3/ffmpeg/glslang built as MSVC? not present
for need in sdl3.lib avformat.lib avcodec.lib avutil.lib glslang.lib; do
  [ -f "$TMP/lib/$need" ] || log "BLOCKER missing dep lib: $need (needs MSVC build or prebuilt MSVC import lib)"
done
set +e
run "$WINE" "$LINK" /nologo "/OUT:$(z "$TMP/rfpc_msvc.exe")" "${OBJS[@]}" "${LIBS[@]}" \
  kernel32.lib user32.lib gdi32.lib winspool.lib shell32.lib ole32.lib oleaut32.lib uuid.lib comdlg32.lib advapi32.lib \
  winmm.lib ws2_32.lib bcrypt.lib iphlpapi.lib setupapi.lib version.lib imm32.lib dinput8.lib dxguid.lib
LINK_RC=$?
set -e
log "link_exit=$LINK_RC"
if [ $LINK_RC -eq 0 ]; then log "PASS: $TMP/rfpc_msvc.exe"; else log "BLOCKER: link failed (see log). Likely missing MSVC-built SDL3/ffmpeg/glslang/spirv-tools libs."; fi
log "log=$LOG"
