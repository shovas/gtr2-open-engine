#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0

# Full-ish pure-MSVC (VS2010 cl.exe/link.exe/lib.exe under Wine) build attempt for rfpc.
# Builds C deps (zlib,lua) + all rfpc game/platform C sources with MSVC, then attempts link.
# Third-party C++ deps (glslang/spirv-tools) and prebuilt SDL3/ffmpeg are reported as blockers
# when MSVC-built versions are unavailable.
set -euo pipefail
# AK7: fork-heavy tool — raise the thread ceiling to the hard limit before anything spawns
# (discipline §13 item 7; no root needed — soft may be raised up to hard).
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true
usage(){ cat <<'U'
usage: scripts/build_pc_msvc_full.sh [--mode quick|normal|full] [--jobs N] [--nice N] [--ionice N] [--out DIR] [--keep N]
  quick  : compile zlib+lua+jca probe with MSVC (same as build_pc_msvc.sh quick)
  normal : compile zlib+lua+all rfpc game/platform C objects with MSVC; attempt link (default)
  full   : normal + attempt to build ffmpeg objects if sources present (best effort)
  --jobs N    bounded parallel compile pool (default: physical cores)
  --keep N    work dirs (msvc-full.*) to keep after a successful build: newest N by mtime
              (default 2; --keep -1 disables the prune; they had piled to 100 dirs / 14 GB)
  --nice N    nice level applied to compiler/linker children (default 10; 0 = default priority)
  --ionice N  ionice class applied to children (default 3 = idle; 0 = none)
  --out DIR   after a successful link, stage rfpc.exe + runtime DLLs + run/cache/spirv into DIR
              (no probe exes, no runtime state) so the dist is runnable without a manual copy
U
}
MODE=normal; JOBS=$(nproc 2>/dev/null||echo 4); NICE=10; IONICE=3; OUT=""; KEEP=2
while [[ $# -gt 0 ]]; do case "$1" in --mode) MODE="$2"; shift 2;; --jobs) JOBS="$2"; shift 2;; --nice) NICE="$2"; shift 2;; --ionice) IONICE="$2"; shift 2;; --out) OUT="$2"; shift 2;; --keep) KEEP="$2"; shift 2;; -h|--help) usage; exit 0;; *) echo "unknown arg: $1">&2; usage; exit 2;; esac; done
case "$MODE" in quick|normal|full) ;; *) echo "invalid --mode: $MODE" >&2; exit 2;; esac
case "$JOBS" in ''|*[!0-9]*) echo "invalid --jobs: $JOBS (need a positive integer)" >&2; exit 2;; esac
case "$KEEP" in ''|*[!0-9-]*) echo "invalid --keep: $KEEP (an integer, -1 disables)" >&2; exit 2;; esac
[ "$JOBS" -ge 1 ] || { echo "invalid --jobs: $JOBS (need >= 1)" >&2; exit 2; }
NICE_CHK="${NICE#[+-]}"
case "$NICE_CHK" in ''|*[!0-9]*) echo "invalid --nice: $NICE (need an integer, e.g. 10 or -5)" >&2; exit 2;; esac
case "$IONICE" in ''|*[!0-9]*) echo "invalid --ionice: $IONICE (need a class number, e.g. 3)" >&2; exit 2;; esac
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
MSVC14_ROOT=${MSVC14_ROOT:-$HOME/opt/msvc/VC/Tools/MSVC/14.52.37025}
WINE=${WINE:-$HOME/wine/bin/wine}
export WINEPREFIX=${WINEPREFIX:-$SCRATCH/wineprefix-gtr2}
export WINEDEBUG=${WINEDEBUG:--all}
LOGDIR=${LOGDIR:-$SCRATCH/evidence}
# TMPDIR is shared and hard-capped: clean stale work dirs from failed runs first (the
# keep-N prune below only ever runs after a SUCCESS), then refuse to start a build that
# cannot fit its ~2 GiB work dir.
open_gtr2_gc 1
open_gtr2_check_free 2147483648 "the MSVC build work dir (~2 GiB)" || exit 2
mkdir -p "$LOGDIR"
STAMP=$(date +%Y%m%d-%H%M%S)
LOG="$LOGDIR/msvc_full_${MODE}_${STAMP}.log"
z(){ echo "Z:${1//\//\\}"; }
# Work dir: a random mktemp path, never a predictable one (world-writable /tmp).
TMP="$(open_gtr2_tmpdir msvc-full)"
mkdir -p "$TMP/obj" "$TMP/lib" "$TMP/bin"
# Prefer modern MSVC (C11 support) with VS2010+SDK7.1 headers/libs (local, pure MSVC compiler/linker).
if [ -f "$MSVC14_ROOT/bin/Hostx64/x64/cl.exe" ]; then
  MSVC_BIN="$MSVC14_ROOT/bin/Hostx64/x64"
  MSVC_ROOT="$MSVC14_ROOT"
  echo "using MSVC14: $MSVC_BIN" | tee -a "$LOG"
  for f in "$MSVC_BIN"/*; do [ -e "$f" ] || continue; ln -sf "$f" "$TMP/bin/$(basename "$f")" 2>/dev/null || true; done
  COMPILER_NAME="msvc14"
  EXTRA_CFLAGS="/std:c11"
else
  MSVC_BIN="$VS2010_ROOT/VC/bin/x86_amd64"
  MSVC_ROOT="$VS2010_ROOT/VC"
  echo "using VS2010: $MSVC_BIN" | tee -a "$LOG"
  for f in "$VS2010_ROOT/VC/bin/x86_amd64"/* "$VS2010_ROOT/VC/bin"/mspdb*.dll "$VS2010_ROOT/VC/bin"/msvcr*.dll "$VS2010_ROOT/VC/bin"/msvcp*.dll "$VS2010_ROOT/Common7/IDE"/*.dll; do [ -e "$f" ] || continue; ln -sf "$f" "$TMP/bin/$(basename "$f")" 2>/dev/null || true; done
  COMPILER_NAME="vs2010"
  EXTRA_CFLAGS=""
fi
CL="$TMP/bin/cl.exe"; LINK="$TMP/bin/link.exe"; LIBEXE="$TMP/bin/lib.exe"
# Patched VS2010 VC include (remove codeanalysis SAL conflict for modern cl.exe) + SDK7.1 includes.
VCINC="$TMP/vc_include"
cp -a "$VS2010_ROOT/VC/include" "$VCINC"
rm -rf "$VCINC/CodeAnalysis" "$VCINC/codeanalysis"
mkdir -p "$VCINC/codeanalysis"
cat > "$VCINC/codeanalysis/sourceannotations.h" <<'H'
#ifndef _SOURCEANNOTATIONS_H_
#define _SOURCEANNOTATIONS_H_
#endif
H

# Minimal intrin.h stub: VS2010 intrin.h is incompatible with MSVC14 cl parser.
cat > "$VCINC/intrin.h" <<'H'
#ifndef _INC_INTRIN
#define _INC_INTRIN
#include <crtdefs.h>
/* Avoid redefining MSVC built-in intrinsics; just block VS2010 intrin.h. */
#define __INTRIN_H_
#endif
H

# Patched SDK7.1 headers for MSVC14 preprocessor (oaidl/propidl _VARIANT_BOOL token-paste issue)
SDKINC="$TMP/sdk_include"
mkdir -p "$SDKINC"
cp -a "$VS2010_ROOT/sdk7.1/Include/." "$SDKINC/"
SDKINC="$SDKINC" python3 - <<'PY2'
import os
root=os.environ.get('SDKINC','')
# Fix wtypes.h: MSVC14 preprocessor chokes on _VARIANT_BOOL /##/ token paste.
# Handle case-insensitive filenames on Linux.
targets = {'wtypes.h','oaidl.h','propidl.h'}
for fn in os.listdir(root):
    if fn.lower() not in targets: continue
    p=os.path.join(root,fn)
    t=open(p,errors='ignore').read()
    t2=t.replace('/##/','//')
    if fn.lower()=='wtypes.h':
        # Replace the broken macro definition robustly.
        import re
        t2=re.sub(r'(?m)^#define\s+_VARIANT_BOOL\s+//\s*$', '#define _VARIANT_BOOL VARIANT_BOOL', t2)
        # Also handle any leftover form
        t2=t2.replace('#define _VARIANT_BOOL\t//', '#define _VARIANT_BOOL VARIANT_BOOL')
    if t2!=t:
        open(p,'w').write(t2)
PY2
WIN_INCLUDE="$(z "$VCINC");$(z "$MSVC14_ROOT/include");$(z "$SDKINC");$(z "$VS2010_ROOT/sdk7.1/Include")"
WIN_LIB="$(z "$VS2010_ROOT/VC/lib/amd64");$(z "$SDK7_X64_LIBS");$(z "$MSVC14_ROOT/lib/x64")"
export INCLUDE="$WIN_INCLUDE" LIB="$WIN_LIB"
log(){ echo "$*" | tee -a "$LOG"; }
# J2: actually apply the requested priority to compiler/linker children (these flags used to be
# log-only). Unsupported tools are reported once and the build continues at default priority.
PRIO=()
if command -v nice >/dev/null 2>&1 && [ "$NICE" -ne 0 ]; then PRIO+=(nice -n "$NICE"); fi
if command -v ionice >/dev/null 2>&1 && [ "$IONICE" -ne 0 ]; then PRIO+=(ionice -c "$IONICE"); fi
run(){ echo "+ ${PRIO[*]:+${PRIO[*]} }$*" | tee -a "$LOG"; "${PRIO[@]}" "$@" 2>&1 | tee -a "$LOG"; return "${PIPESTATUS[0]}"; }
log "mode=$MODE jobs=$JOBS nice=$NICE ionice=$IONICE prio=${PRIO[*]:-default} out=${OUT:-none} compiler=${COMPILER_NAME:-?} msvc_root=${MSVC_ROOT:-?}"
log "VS2010_ROOT=$VS2010_ROOT"
log "SDK7_X64_LIBS=$SDK7_X64_LIBS"
log "TMP=$TMP"
for p in "$VS2010_ROOT/VC/bin/x86_amd64/cl.exe" "$VS2010_ROOT/VC/bin/x86_amd64/link.exe" "$VS2010_ROOT/VC/bin/x86_amd64/lib.exe" "$SDK7_X64_LIBS"; do [ -e "$p" ] || { log "missing: $p"; exit 1; }; done

# shim includes (zlib + C99 compat for VS2010)
ZINC="$TMP/zinc"; mkdir -p "$ZINC"
for h in zlib.h zconf.h; do [ -f "/usr/include/$h" ] && cp -f "/usr/include/$h" "$ZINC/"; [ -f "$ROOT_DIR/build/pc-linux/release/_deps/zlib-src/$h" ] && cp -f "$ROOT_DIR/build/pc-linux/release/_deps/zlib-src/$h" "$ZINC/"; done
cat > "$ZINC/inttypes.h" <<'H'
#ifndef _INTTYPES_H
#define _INTTYPES_H
#include <stdint.h>
#endif
H
# glslang stub for MSVC compile probe (link will still need real libs)
mkdir -p "$ZINC/glslang/Include" "$ZINC/glslang/Public"
cat > "$ZINC/glslang/Include/glslang_c_interface.h" <<'H'
#ifndef GLSLANG_C_IFACE_STUB_H
#define GLSLANG_C_IFACE_STUB_H
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "glslang/Public/resource_limits_c.h"
typedef struct glslang_shader_s glslang_shader_t;
typedef struct glslang_program_s glslang_program_t;
typedef enum { GLSLANG_STAGE_VERTEX=0, GLSLANG_STAGE_TESSCONTROL=1, GLSLANG_STAGE_TESSEVALUATION=2, GLSLANG_STAGE_GEOMETRY=3, GLSLANG_STAGE_FRAGMENT=4, GLSLANG_STAGE_COMPUTE=5 } glslang_stage_t;
typedef enum { GLSLANG_SOURCE_NONE=0, GLSLANG_SOURCE_GLSL=1, GLSLANG_SOURCE_HLSL=2 } glslang_source_t;
typedef enum { GLSLANG_CLIENT_NONE=0, GLSLANG_CLIENT_VULKAN=1, GLSLANG_CLIENT_OPENGL=2 } glslang_client_t;
typedef enum { GLSLANG_TARGET_VULKAN_1_0 = (1<<22), GLSLANG_TARGET_VULKAN_1_3 = (1<<22)|3 } glslang_target_client_version_t;
typedef enum { GLSLANG_TARGET_NONE=0, GLSLANG_TARGET_SPV_1_0 = (1<<16), GLSLANG_TARGET_SPV_1_6 = (1<<16)|6 } glslang_target_language_t;
#define GLSLANG_TARGET_SPV GLSLANG_TARGET_SPV_1_0
typedef glslang_target_language_t glslang_target_language_version_t;
typedef enum { GLSLANG_MSG_DEFAULT_BIT=0, GLSLANG_MSG_RELAXED_ERRORS_BIT=(1<<0), GLSLANG_MSG_SUPPRESS_WARNINGS_BIT=(1<<1), GLSLANG_MSG_AST_BIT=(1<<2), GLSLANG_MSG_SPV_RULES_BIT=(1<<3), GLSLANG_MSG_VULKAN_RULES_BIT=(1<<4), GLSLANG_MSG_READ_HLSL_BIT=(1<<8), GLSLANG_MSG_HLSL_LEGALIZATION_BIT=(1<<14), GLSLANG_MSG_HLSL_DX9_COMPATIBLE_BIT=(1<<16), GLSLANG_MSG_ONLY_PREPROCESSOR_BIT=(1<<20) } glslang_messages_t;
typedef enum { GLSLANG_NO_PROFILE=0, GLSLANG_CORE_PROFILE=1, GLSLANG_COMPATIBILITY_PROFILE=2, GLSLANG_ES_PROFILE=3 } glslang_profile_t;
typedef struct {
  glslang_source_t language;
  glslang_stage_t stage;
  glslang_client_t client;
  glslang_target_client_version_t client_version;
  glslang_target_language_t target_language;
  glslang_target_language_version_t target_language_version;
  const char** strings;
  int strings_count;
  const char* code;
  const char* entrypoint;
  const char* source_entrypoint;
  int default_version;
  glslang_profile_t default_profile;
  int force_default_version_and_profile;
  int forward_compatible;
  glslang_messages_t messages;
  const glslang_resource_t* resource;
} glslang_input_t;
typedef struct { int generate_debug_info; int strip_debug_info; int disable_optimizer; int optimize_size; int disassemble; int validate; int emit_nonsemantic_shader_debug_info; int emit_nonsemantic_shader_debug_source; int compile_only; int optimize_performance; } glslang_spv_options_t;
typedef struct { int major; int minor; int patch; const char* flavor; } glslang_version_t;
static inline int glslang_initialize_process(void){return 1;}
static inline void glslang_finalize_process(void){}
static inline void glslang_get_version(glslang_version_t* v){ if(v){ v->major=0; v->minor=0; v->patch=0; v->flavor="stub"; } }
static inline glslang_shader_t* glslang_shader_create(const glslang_input_t* i){(void)i;return (glslang_shader_t*)1;}
static inline void glslang_shader_delete(glslang_shader_t* s){(void)s;}
static inline void glslang_shader_set_entry_point(glslang_shader_t* s,const char* p){(void)s;(void)p;}
static inline void glslang_shader_set_source_entry_point(glslang_shader_t* s, const char* p){(void)s;(void)p;}
static inline int glslang_shader_preprocess(glslang_shader_t* s,const glslang_input_t* i){(void)s;(void)i;return 1;}
static inline int glslang_shader_parse(glslang_shader_t* s,const glslang_input_t* i){(void)s;(void)i;return 1;}
static inline const char* glslang_shader_get_info_log(glslang_shader_t* s){(void)s;return "";}
static inline const char* glslang_shader_get_preprocessed_code(glslang_shader_t* s){(void)s;return "";}
static inline glslang_program_t* glslang_program_create(void){return (glslang_program_t*)1;}
static inline void glslang_program_delete(glslang_program_t* p){(void)p;}
static inline void glslang_program_add_shader(glslang_program_t* p, glslang_shader_t* s){(void)p;(void)s;}
static inline int glslang_program_link(glslang_program_t* p,int m){(void)p;(void)m;return 1;}
static inline void glslang_program_SPIRV_generate_with_options(glslang_program_t* p, glslang_stage_t st, glslang_spv_options_t* o){(void)p;(void)st;(void)o;}
static inline size_t glslang_program_SPIRV_get_size(glslang_program_t* p){(void)p;return 0;}
static inline void glslang_program_SPIRV_get(glslang_program_t* p, unsigned int* out){(void)p;(void)out;}
static inline const char* glslang_program_get_info_log(glslang_program_t* p){(void)p;return "";}
static inline const char* glslang_program_SPIRV_get_messages(glslang_program_t* p){(void)p;return "";}
#endif
H
cat > "$ZINC/glslang/Public/resource_limits_c.h" <<'H'
#ifndef RESOURCE_LIMITS_C_STUB_H
#define RESOURCE_LIMITS_C_STUB_H
typedef struct glslang_limits_s { int non_inductive_for_loops; int while_loops; int do_while_loops; int general_uniform_indexing; int general_attribute_matrix_vector_indexing; int general_varying_indexing; int general_sampler_indexing; int general_variable_indexing; int general_constant_matrix_vector_indexing; } glslang_limits_t;
typedef struct glslang_resource_s {
  int max_lights; int max_clip_planes; int max_texture_units; int max_texture_coords; int max_vertex_attribs;
  int max_vertex_uniform_components; int max_varying_floats; int max_vertex_texture_image_units; int max_combined_texture_image_units;
  int max_texture_image_units; int max_fragment_uniform_components; int max_draw_buffers; int max_vertex_uniform_vectors;
  int max_varying_vectors; int max_fragment_uniform_vectors; int max_vertex_output_vectors; int max_fragment_input_vectors;
  int min_program_texel_offset; int max_program_texel_offset; int max_clip_distances; int max_compute_work_group_count_x;
  int max_compute_work_group_count_y; int max_compute_work_group_count_z; int max_compute_work_group_size_x; int max_compute_work_group_size_y;
  int max_compute_work_group_size_z; int max_compute_uniform_components; int max_compute_texture_image_units; int max_compute_image_uniforms;
  int max_compute_atomic_counters; int max_compute_atomic_counter_buffers; int max_varying_components; int max_vertex_output_components;
  int max_geometry_input_components; int max_geometry_output_components; int max_fragment_input_components; int max_image_units;
  int max_combined_image_units_and_fragment_outputs; int max_combined_shader_output_resources; int max_image_samples; int max_vertex_image_uniforms;
  int max_fragment_image_uniforms; int max_combined_image_uniforms; int max_geometry_texture_image_units; int max_geometry_output_vertices;
  int max_geometry_total_output_components; int max_geometry_uniform_components; int max_geometry_varying_components; int max_tess_control_input_components;
  int max_tess_control_output_components; int max_tess_control_texture_image_units; int max_tess_control_uniform_components; int max_tess_control_total_output_components;
  int max_tess_evaluation_input_components; int max_tess_evaluation_output_components; int max_tess_evaluation_texture_image_units; int max_tess_evaluation_uniform_components;
  int max_tess_patch_components; int max_patch_vertices; int max_tess_gen_level; int max_viewports;
  int max_vertex_atomic_counters; int max_tess_control_atomic_counters; int max_tess_evaluation_atomic_counters; int max_geometry_atomic_counters; int max_fragment_atomic_counters; int max_combined_atomic_counters;
  int max_atomic_counter_bindings; int max_vertex_atomic_counter_buffers; int max_tess_control_atomic_counter_buffers; int max_tess_evaluation_atomic_counter_buffers; int max_geometry_atomic_counter_buffers; int max_fragment_atomic_counter_buffers; int max_combined_atomic_counter_buffers;
  int max_atomic_counter_buffer_size; int max_transform_feedback_buffers; int max_transform_feedback_interleaved_components; int max_cull_distances; int max_combined_clip_and_cull_distances; int max_samples;
  int max_mesh_output_vertices_nv; int max_mesh_output_primitives_nv; int max_mesh_work_group_size_x_nv; int max_mesh_work_group_size_y_nv; int max_mesh_work_group_size_z_nv; int max_task_work_group_size_x_nv; int max_task_work_group_size_y_nv; int max_task_work_group_size_z_nv; int max_mesh_view_count_nv;
  int max_mesh_output_vertices_ext; int max_mesh_output_primitives_ext; int max_mesh_work_group_size_x_ext; int max_mesh_work_group_size_y_ext; int max_mesh_work_group_size_z_ext; int max_task_work_group_size_x_ext; int max_task_work_group_size_y_ext; int max_task_work_group_size_z_ext; int max_mesh_view_count_ext; int max_dual_source_draw_buffers_ext;
  glslang_limits_t limits;
} glslang_resource_t;
static inline const glslang_resource_t* glslang_default_resource(void){ static glslang_resource_t r; return &r; }
#endif
H
cat > "$ZINC/stdbool.h" <<'H'
#ifndef _STDBOOL_H
#define _STDBOOL_H
#ifndef __cplusplus
typedef unsigned char bool;
#define true 1
#define false 0
#endif
#define __bool_true_false_are_defined 1
#endif
H
cat > "$ZINC/inttypes.h" <<'H'
#ifndef _INTTYPES_H
#define _INTTYPES_H
#include <stdint.h>
#endif
H
# glslang stub for MSVC compile probe (link will still need real libs)
mkdir -p "$ZINC/glslang/Include" "$ZINC/glslang/Public"
cat > "$ZINC/glslang/Include/glslang_c_interface.h" <<'H'
#ifndef GLSLANG_C_IFACE_STUB_H
#define GLSLANG_C_IFACE_STUB_H
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "glslang/Public/resource_limits_c.h"
typedef struct glslang_shader_s glslang_shader_t;
typedef struct glslang_program_s glslang_program_t;
typedef enum { GLSLANG_STAGE_VERTEX=0, GLSLANG_STAGE_TESSCONTROL=1, GLSLANG_STAGE_TESSEVALUATION=2, GLSLANG_STAGE_GEOMETRY=3, GLSLANG_STAGE_FRAGMENT=4, GLSLANG_STAGE_COMPUTE=5 } glslang_stage_t;
typedef enum { GLSLANG_SOURCE_NONE=0, GLSLANG_SOURCE_GLSL=1, GLSLANG_SOURCE_HLSL=2 } glslang_source_t;
typedef enum { GLSLANG_CLIENT_NONE=0, GLSLANG_CLIENT_VULKAN=1, GLSLANG_CLIENT_OPENGL=2 } glslang_client_t;
typedef enum { GLSLANG_TARGET_VULKAN_1_0 = (1<<22), GLSLANG_TARGET_VULKAN_1_3 = (1<<22)|3 } glslang_target_client_version_t;
typedef enum { GLSLANG_TARGET_NONE=0, GLSLANG_TARGET_SPV_1_0 = (1<<16), GLSLANG_TARGET_SPV_1_6 = (1<<16)|6 } glslang_target_language_t;
#define GLSLANG_TARGET_SPV GLSLANG_TARGET_SPV_1_0
typedef glslang_target_language_t glslang_target_language_version_t;
typedef enum { GLSLANG_MSG_DEFAULT_BIT=0, GLSLANG_MSG_RELAXED_ERRORS_BIT=(1<<0), GLSLANG_MSG_SUPPRESS_WARNINGS_BIT=(1<<1), GLSLANG_MSG_AST_BIT=(1<<2), GLSLANG_MSG_SPV_RULES_BIT=(1<<3), GLSLANG_MSG_VULKAN_RULES_BIT=(1<<4), GLSLANG_MSG_READ_HLSL_BIT=(1<<8), GLSLANG_MSG_HLSL_LEGALIZATION_BIT=(1<<14), GLSLANG_MSG_HLSL_DX9_COMPATIBLE_BIT=(1<<16), GLSLANG_MSG_ONLY_PREPROCESSOR_BIT=(1<<20) } glslang_messages_t;
typedef enum { GLSLANG_NO_PROFILE=0, GLSLANG_CORE_PROFILE=1, GLSLANG_COMPATIBILITY_PROFILE=2, GLSLANG_ES_PROFILE=3 } glslang_profile_t;
typedef struct {
  glslang_source_t language;
  glslang_stage_t stage;
  glslang_client_t client;
  glslang_target_client_version_t client_version;
  glslang_target_language_t target_language;
  glslang_target_language_version_t target_language_version;
  const char** strings;
  int strings_count;
  const char* code;
  const char* entrypoint;
  const char* source_entrypoint;
  int default_version;
  glslang_profile_t default_profile;
  int force_default_version_and_profile;
  int forward_compatible;
  glslang_messages_t messages;
  const glslang_resource_t* resource;
} glslang_input_t;
typedef struct { int generate_debug_info; int strip_debug_info; int disable_optimizer; int optimize_size; int disassemble; int validate; int emit_nonsemantic_shader_debug_info; int emit_nonsemantic_shader_debug_source; int compile_only; int optimize_performance; } glslang_spv_options_t;
typedef struct { int major; int minor; int patch; const char* flavor; } glslang_version_t;
static inline int glslang_initialize_process(void){return 1;}
static inline void glslang_finalize_process(void){}
static inline void glslang_get_version(glslang_version_t* v){ if(v){ v->major=0; v->minor=0; v->patch=0; v->flavor="stub"; } }
static inline glslang_shader_t* glslang_shader_create(const glslang_input_t* i){(void)i;return (glslang_shader_t*)1;}
static inline void glslang_shader_delete(glslang_shader_t* s){(void)s;}
static inline void glslang_shader_set_entry_point(glslang_shader_t* s,const char* p){(void)s;(void)p;}
static inline void glslang_shader_set_source_entry_point(glslang_shader_t* s, const char* p){(void)s;(void)p;}
static inline int glslang_shader_preprocess(glslang_shader_t* s,const glslang_input_t* i){(void)s;(void)i;return 1;}
static inline int glslang_shader_parse(glslang_shader_t* s,const glslang_input_t* i){(void)s;(void)i;return 1;}
static inline const char* glslang_shader_get_info_log(glslang_shader_t* s){(void)s;return "";}
static inline const char* glslang_shader_get_preprocessed_code(glslang_shader_t* s){(void)s;return "";}
static inline glslang_program_t* glslang_program_create(void){return (glslang_program_t*)1;}
static inline void glslang_program_delete(glslang_program_t* p){(void)p;}
static inline void glslang_program_add_shader(glslang_program_t* p, glslang_shader_t* s){(void)p;(void)s;}
static inline int glslang_program_link(glslang_program_t* p,int m){(void)p;(void)m;return 1;}
static inline void glslang_program_SPIRV_generate_with_options(glslang_program_t* p, glslang_stage_t st, glslang_spv_options_t* o){(void)p;(void)st;(void)o;}
static inline size_t glslang_program_SPIRV_get_size(glslang_program_t* p){(void)p;return 0;}
static inline void glslang_program_SPIRV_get(glslang_program_t* p, unsigned int* out){(void)p;(void)out;}
static inline const char* glslang_program_get_info_log(glslang_program_t* p){(void)p;return "";}
static inline const char* glslang_program_SPIRV_get_messages(glslang_program_t* p){(void)p;return "";}
#endif
H
cat > "$ZINC/glslang/Public/resource_limits_c.h" <<'H'
#ifndef RESOURCE_LIMITS_C_STUB_H
#define RESOURCE_LIMITS_C_STUB_H
typedef struct glslang_limits_s { int non_inductive_for_loops; int while_loops; int do_while_loops; int general_uniform_indexing; int general_attribute_matrix_vector_indexing; int general_varying_indexing; int general_sampler_indexing; int general_variable_indexing; int general_constant_matrix_vector_indexing; } glslang_limits_t;
typedef struct glslang_resource_s {
  int max_lights; int max_clip_planes; int max_texture_units; int max_texture_coords; int max_vertex_attribs;
  int max_vertex_uniform_components; int max_varying_floats; int max_vertex_texture_image_units; int max_combined_texture_image_units;
  int max_texture_image_units; int max_fragment_uniform_components; int max_draw_buffers; int max_vertex_uniform_vectors;
  int max_varying_vectors; int max_fragment_uniform_vectors; int max_vertex_output_vectors; int max_fragment_input_vectors;
  int min_program_texel_offset; int max_program_texel_offset; int max_clip_distances; int max_compute_work_group_count_x;
  int max_compute_work_group_count_y; int max_compute_work_group_count_z; int max_compute_work_group_size_x; int max_compute_work_group_size_y;
  int max_compute_work_group_size_z; int max_compute_uniform_components; int max_compute_texture_image_units; int max_compute_image_uniforms;
  int max_compute_atomic_counters; int max_compute_atomic_counter_buffers; int max_varying_components; int max_vertex_output_components;
  int max_geometry_input_components; int max_geometry_output_components; int max_fragment_input_components; int max_image_units;
  int max_combined_image_units_and_fragment_outputs; int max_combined_shader_output_resources; int max_image_samples; int max_vertex_image_uniforms;
  int max_fragment_image_uniforms; int max_combined_image_uniforms; int max_geometry_texture_image_units; int max_geometry_output_vertices;
  int max_geometry_total_output_components; int max_geometry_uniform_components; int max_geometry_varying_components; int max_tess_control_input_components;
  int max_tess_control_output_components; int max_tess_control_texture_image_units; int max_tess_control_uniform_components; int max_tess_control_total_output_components;
  int max_tess_evaluation_input_components; int max_tess_evaluation_output_components; int max_tess_evaluation_texture_image_units; int max_tess_evaluation_uniform_components;
  int max_tess_patch_components; int max_patch_vertices; int max_tess_gen_level; int max_viewports;
  int max_vertex_atomic_counters; int max_tess_control_atomic_counters; int max_tess_evaluation_atomic_counters; int max_geometry_atomic_counters; int max_fragment_atomic_counters; int max_combined_atomic_counters;
  int max_atomic_counter_bindings; int max_vertex_atomic_counter_buffers; int max_tess_control_atomic_counter_buffers; int max_tess_evaluation_atomic_counter_buffers; int max_geometry_atomic_counter_buffers; int max_fragment_atomic_counter_buffers; int max_combined_atomic_counter_buffers;
  int max_atomic_counter_buffer_size; int max_transform_feedback_buffers; int max_transform_feedback_interleaved_components; int max_cull_distances; int max_combined_clip_and_cull_distances; int max_samples;
  int max_mesh_output_vertices_nv; int max_mesh_output_primitives_nv; int max_mesh_work_group_size_x_nv; int max_mesh_work_group_size_y_nv; int max_mesh_work_group_size_z_nv; int max_task_work_group_size_x_nv; int max_task_work_group_size_y_nv; int max_task_work_group_size_z_nv; int max_mesh_view_count_nv;
  int max_mesh_output_vertices_ext; int max_mesh_output_primitives_ext; int max_mesh_work_group_size_x_ext; int max_mesh_work_group_size_y_ext; int max_mesh_work_group_size_z_ext; int max_task_work_group_size_x_ext; int max_task_work_group_size_y_ext; int max_task_work_group_size_z_ext; int max_mesh_view_count_ext; int max_dual_source_draw_buffers_ext;
  glslang_limits_t limits;
} glslang_resource_t;
static inline const glslang_resource_t* glslang_default_resource(void){ static glslang_resource_t r; return &r; }
#endif
H
# Prefer real glslang 16.7.0 headers (matching shipped glslang.dll) over the stub.
# The stub's glslang_input_t layout differs (code offset 40 vs real 24) which makes
# the real DLL read code=NULL => "produces no code" at runtime (AO3 root cause).
for _gl_inc in \
  "$SCRATCH/glslangpkg/mingw64/include" \
  "$SCRATCH/vulkansdk/Include" \
  "$ROOT_DIR/build/pc-linux/release/_deps/glslang-src" \
  "$SCRATCH/glslang"; do
  if [ -f "$_gl_inc/glslang/Include/glslang_c_interface.h" ]; then
    mkdir -p "$ZINC/glslang/Include" "$ZINC/glslang/Public" "$ZINC/glslang/MachineIndependent"
    # copy full glslang include surface (c_interface pulls in c_shader_types etc.)
    for _d in Include Public MachineIndependent; do
      if [ -d "$_gl_inc/glslang/$_d" ]; then
        mkdir -p "$ZINC/glslang/$_d"
        cp -f "$_gl_inc/glslang/$_d/"*.h "$ZINC/glslang/$_d/" 2>/dev/null || true
      fi
    done
    log "glslang headers: real ($_gl_inc)"
    _gl_real=1
    break
  fi
done
if [ "${_gl_real:-0}" != "1" ]; then
  log "ERROR: real glslang 16.7.0 headers not found; refusing to build with zinc stub (WRONG glslang_input_t layout => runtime compile produces no code, AO3). Provide glslang/Include/glslang_c_interface.h under one of: \$SCRATCH/glslangpkg/mingw64/include \$SCRATCH/vulkansdk/Include build/pc-linux/release/_deps/glslang-src \$SCRATCH/glslang"
  exit 1
fi

# some code uses strings.h
cat > "$ZINC/strings.h" <<'H'
#ifndef _STRINGS_H
#define _STRINGS_H
#include <string.h>
#endif
H
cat > "$ZINC/msvc_compat.h" <<'H'
/* MSVC portability shim for Open-GTR2 build probe. */
#ifndef OPENGTR2_MSVC_COMPAT_H
#define OPENGTR2_MSVC_COMPAT_H
#ifdef _MSC_VER
#ifndef __attribute__
#define __attribute__(x)
#endif
#ifndef __restrict
#define __restrict __restrict
#endif
#ifndef NAN
#define NAN (-(float)(((float)(1e+300 * 1e+300)) * 0.0F))
#endif
#ifndef INFINITY
#define INFINITY ((float)(1e+300 * 1e+300))
#endif
#ifndef __ATOMIC_RELAXED
#define __ATOMIC_RELAXED 0
#define __ATOMIC_ACQUIRE 2
#define __ATOMIC_RELEASE 3
#define __ATOMIC_ACQ_REL 4
#define __ATOMIC_SEQ_CST 5
#define __atomic_load_n(ptr, order) (*(ptr))
#define __atomic_store_n(ptr, val, order) ((void)(*(ptr) = (val)))
static __inline long long __msvc_atomic_exchange_n_ll(volatile long long *p, long long v){ long long o=*p; *p=v; return o; }
static __inline int __msvc_atomic_exchange_n_i(volatile int *p, int v){ int o=*p; *p=v; return o; }
#define __atomic_exchange_n(ptr, val, order) ((sizeof(*(ptr))==8) ? __msvc_atomic_exchange_n_ll((volatile long long*)(void*)(ptr),(long long)(val)) : __msvc_atomic_exchange_n_i((volatile int*)(void*)(ptr),(int)(val)))
#define __atomic_fetch_add(ptr, val, order) ((*(ptr)) += (val), (*(ptr)) - (val))
#define __atomic_add_fetch(ptr, val, order) ((*(ptr)) += (val))
#define __atomic_fetch_sub(ptr, val, order) ((*(ptr)) -= (val), (*(ptr)) + (val))
#endif

#ifndef va_copy
#define va_copy(dest, src) ((dest) = (src))
#endif
/* strtok_r is POSIX and no header of this toolchain declares it (MSVC's <string.h> has strtok_s only),
   so C would assume it returns int: the token pointer is then truncated and sign-extended, and
   ter_commit()'s strchr(tok, '=') walks a bogus address (RF1 smoke: access violation inside strchr,
   found from the crash minidump, 2026-12-12). The implementation is the stdio shim's; this is only
   the prototype. This whole header is force-included and inside #ifdef _MSC_VER, so a toolchain that
   does declare strtok_r never sees it. */
char *strtok_r(char *str, const char *delim, char **saveptr);
#ifndef __sync_synchronize
#define __sync_synchronize() _ReadWriteBarrier()
#endif
#ifndef __builtin_popcountll
#define __builtin_popcountll __builtin_popcountll
static __inline int __builtin_popcountll(unsigned __int64 x) {
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    return (int)((((x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL) * 0x0101010101010101ULL) >> 56);
}
#endif


/* MSVC probe math fallbacks */
#include <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
/* MSVC+old-SDK/msvcrt link mode: strtof may resolve incorrectly in this probe.
   Default on (evidence: strtof("166.0") returned 0 in this link mode, causing bad
   physics parse/NaN state). Disable with OPENGTR2_MSVC_NO_STRTOD_SHIM=1 for A/B. */
#ifndef OPENGTR2_MSVC_NO_STRTOD_SHIM
#ifndef strtof
#define strtof(nptr,endptr) ((float)strtod((nptr),(endptr)))
#endif
#endif
/* MSVC C compat: some code uses _Static_assert; provide fallback for probe toolchain. */
#ifndef static_assert
#define static_assert _Static_assert
#endif
#ifndef _Static_assert
#define _Static_assert(expr, msg) typedef char _static_assert_##__COUNTER__[(expr)?1:-1]
#endif

#endif
#endif
H
cat > "$ZINC/fenv.h" <<'H'
#ifndef _FENV_H
#define _FENV_H
#define FE_INVALID 0
#define FE_DIVBYZERO 0
#define FE_OVERFLOW 0
#define FE_UNDERFLOW 0
#define FE_INEXACT 0
#define FE_ALL_EXCEPT 0
#define FE_TONEAREST 0
#define FE_UPWARD 0
#define FE_DOWNWARD 0
#define FE_TOWARDZERO 0
static inline int feclearexcept(int e){(void)e;return 0;}
static inline int fetestexcept(int e){(void)e;return 0;}
static inline int fesetround(int e){(void)e;return 0;}
#endif
H
# stubs for intrinsics headers missing from VS2010 include set
cat > "$ZINC/ammintrin.h" <<'H'
#ifndef _AMMINTRIN_H_INCLUDED
#define _AMMINTRIN_H_INCLUDED
#endif
H
cat > "$ZINC/immintrin.h" <<'H'
#ifndef _IMMINTRIN_H_INCLUDED
#define _IMMINTRIN_H_INCLUDED
#endif
H
cat > "$ZINC/nmmintrin.h" <<'H'
#ifndef _NMMINTRIN_H_INCLUDED
#define _NMMINTRIN_H_INCLUDED
#endif
H

# J1: bounded parallel compile pool. Each job writes its compiler output to its own log
# ($TMP/objlogs/<label>.log) and one tab-separated result line to $POOL_RES (small O_APPEND
# writes are atomic), so the main log never interleaves and the summary sorts deterministically.
# The first failure sets $POOL_ABORT: jobs not yet started SKIP, the build fails before linking.
CL_BASE=(/nologo /c /O2 /W2 /wd4996 /wd4244 /wd4267 /wd4018 /wd4090 /wd4146 /wd4334 /wd5105
  /D_CRT_SECURE_NO_WARNINGS /DWIN32 /D_WINDOWS /DWIN64 /DNDEBUG /DRFV_RESIM_COPY /DPHYS_DOUBLE
  /DMB_DOUBLE /DAI_EVAL_DOUBLE /Dinline=__inline /Drestrict= /D__restrict__= /Dstrdup=_strdup
  /D_USE_MATH_DEFINES /D_CRT_NONSTDC_NO_DEPRECATE "/D__func__=__FUNCTION__" /Dstrcasecmp=_stricmp
  /Dstrncasecmp=_strnicmp)
if [ -n "${EXTRA_CFLAGS:-}" ]; then read -r -a _ecf <<< "$EXTRA_CFLAGS"; CL_BASE+=("${_ecf[@]}"); fi
# S3 (the strtof A/B): the shim is a `#ifndef` in the generated msvc_compat.h, so the C preprocessor has to
# be TOLD the macro is off. Setting the environment variable alone reaches this shell and never cl.exe -
# which is why the first A/B produced two byte-identical exes (2026-12-12, evidence/s3_strtof_ab.txt).
if [ -n "${OPENGTR2_MSVC_NO_STRTOD_SHIM:-}" ]; then
  CL_BASE+=(/DOPENGTR2_MSVC_NO_STRTOD_SHIM)
  log "strtof shim OFF (OPENGTR2_MSVC_NO_STRTOD_SHIM=$OPENGTR2_MSVC_NO_STRTOD_SHIM)"
fi
CL_BASE+=("/FI$(z "$ZINC/msvc_compat.h")")
cl_invoke(){ local obj="$1"; shift; "${PRIO[@]}" "$WINE" "$CL" "${CL_BASE[@]}" "$@" "/Fo$(z "$obj")"; }
POOL_RES="$TMP/pool_results.txt"; POOL_ABORT="$TMP/pool_abort"; POOL_TOTAL=0; POOL_NEXT_LOG=0
pool_begin(){ : > "$POOL_RES"; rm -f "$POOL_ABORT"; POOL_TOTAL="$1"; POOL_NEXT_LOG=0; }
pool_job(){ # <label> <obj> <cl args...>: schedule one compile under the --jobs cap
  local label="$1" obj="$2"; shift 2
  if [ -f "$POOL_ABORT" ]; then printf 'SKIP\t%s\n' "$label" >> "$POOL_RES"; return 0; fi
  while [ "$(jobs -rp | wc -l)" -ge "$JOBS" ]; do wait -n || true; done
  mkdir -p "$(dirname "$obj")" "$TMP/objlogs/$(dirname "$label")"
  if [ "$SECONDS" -ge "$POOL_NEXT_LOG" ]; then
    log "progress: running=$(jobs -rp | wc -l) scheduled=$(( $(wc -l < "$POOL_RES") ))/$POOL_TOTAL"
    POOL_NEXT_LOG=$((SECONDS + 1))
  fi
  (
    if cl_invoke "$obj" "$@" > "$TMP/objlogs/$label.log" 2>&1; then
      printf 'OK\t%s\n' "$label" >> "$POOL_RES"
    else
      rc=$?
      printf 'FAIL\t%s\trc=%s\n' "$label" "$rc" >> "$POOL_RES"
      : > "$POOL_ABORT"
    fi
  ) &
}
pool_finish(){ # <stage>: drain, print a deterministic summary, fail the build on any FAIL
  wait || true
  local ok fail skip
  ok=$(grep -c '^OK' "$POOL_RES" || true); fail=$(grep -c '^FAIL' "$POOL_RES" || true); skip=$(grep -c '^SKIP' "$POOL_RES" || true)
  if [ "${skip:-0}" -gt 0 ]; then log "compile objects ($1): ok=$ok fail=$fail skip=$skip"
  else log "compile objects ($1): ok=$ok fail=$fail"; fi
  if [ "${fail:-0}" -gt 0 ]; then
    while IFS=$'\t' read -r _ lbl rcmsg; do
      log "FAIL $lbl ($rcmsg)"
      tail -n 25 "$TMP/objlogs/$lbl.log" 2>/dev/null | sed 's/^/    /' | tee -a "$LOG" || true
    done < <(grep '^FAIL' "$POOL_RES" | sort)
    log "build failed: object(s) did not compile (per-object logs under $TMP/objlogs/); not linking"
    exit 1
  fi
}

log "== build zlib (MSVC) =="
ZLIB_SRC="$ROOT_DIR/build/pc-linux/release/_deps/zlib-src"
ZLIB_OBJS=()
if [ -d "$ZLIB_SRC" ]; then
  ZLIB_LIST=()
  for src in adler32.c compress.c crc32.c deflate.c gzclose.c gzlib.c gzread.c gzwrite.c infback.c inffast.c inflate.c inftrees.c trees.c uncompr.c zutil.c; do
    if [ -f "$ZLIB_SRC/$src" ]; then
      ZLIB_LIST+=("$src")
      ZLIB_OBJS+=("$(z "$TMP/obj/zlib/${src%.c}.obj")")
    fi
  done
  pool_begin "${#ZLIB_LIST[@]}"
  for src in "${ZLIB_LIST[@]}"; do
    pool_job "zlib/$src" "$TMP/obj/zlib/${src%.c}.obj" "/I$(z "$ZLIB_SRC")" "/I$(z "$ZINC")" "$(z "$ZLIB_SRC/$src")"
  done
  pool_finish "zlib"
  run "$WINE" "$LIBEXE" /nologo "/OUT:$(z "$TMP/lib/zlib.lib")" "${ZLIB_OBJS[@]}"
  log "PASS zlib.lib"
else
  log "BLOCKER: zlib source not found at $ZLIB_SRC"
fi

log "== build lua (MSVC) =="
LUA_SRC="$ROOT_DIR/build/pc-linux/release/_deps/lua-src/src"
LUA_OBJS=()
if [ -d "$LUA_SRC" ]; then
  LUA_LIST=()
  for src in lapi.c lcode.c lctype.c ldebug.c ldo.c ldump.c lfunc.c lgc.c llex.c lmem.c lobject.c lopcodes.c lparser.c lstate.c lstring.c ltable.c ltm.c lundump.c lvm.c lzio.c lauxlib.c lbaselib.c lcorolib.c ldblib.c liolib.c lmathlib.c loadlib.c loslib.c lstrlib.c ltablib.c lutf8lib.c linit.c; do
    if [ -f "$LUA_SRC/$src" ]; then
      LUA_LIST+=("$src")
      LUA_OBJS+=("$(z "$TMP/obj/lua/${src%.c}.obj")")
    fi
  done
  pool_begin "${#LUA_LIST[@]}"
  for src in "${LUA_LIST[@]}"; do
    pool_job "lua/$src" "$TMP/obj/lua/${src%.c}.obj" "/I$(z "$LUA_SRC")" "$(z "$LUA_SRC/$src")"
  done
  pool_finish "lua"
  if [ ${#LUA_OBJS[@]} -gt 0 ]; then
    run "$WINE" "$LIBEXE" /nologo "/OUT:$(z "$TMP/lib/lua.lib")" "${LUA_OBJS[@]}"
    log "PASS lua.lib (${#LUA_OBJS[@]} objs)"
  fi
else
  log "BLOCKER: lua source not found at $LUA_SRC"
fi

if [[ "$MODE" == "quick" ]]; then log "quick mode done"; exit 0; fi

# provide generated build_id.h if missing
if [ ! -f "$ZINC/build_id.h" ]; then
  if [ -f "$ROOT_DIR/build/pc-linux/release/gen/build_id.h" ]; then
    cp "$ROOT_DIR/build/pc-linux/release/gen/build_id.h" "$ZINC/build_id.h"
  else
    cat > "$ZINC/build_id.h" <<'H'
#pragma once
#define ORF_SOURCE_VERSION "0.8.0"
#define ORF_BUILD_ID "msvc-probe"
H
  fi
fi

# I8: generate orf_version.h (the same three defines platforms/pc/cmake/version.cmake writes for
# the zig/cmake build) so the MSVC exe embeds "0.8.0 (<short-sha>)" and release provenance can
# prove which sources it was built from instead of recording a vacuous exe_matches_head.
VER_NUM="0.0.0"
if [ -f "$ROOT_DIR/VERSION" ]; then
  _v=$(head -n 1 "$ROOT_DIR/VERSION" | tr -d '\r')
  case "$_v" in [0-9]*.[0-9]*.[0-9]*) VER_NUM="$_v";; esac
fi
VER_REV=""
if [ -d "$ROOT_DIR/.git" ] && command -v git >/dev/null 2>&1; then
  VER_REV=$(git -C "$ROOT_DIR" rev-parse --short HEAD 2>/dev/null || true)
fi
VER_TEXT="$VER_NUM"
[ -n "$VER_REV" ] && VER_TEXT="$VER_NUM ($VER_REV)"
cat > "$ZINC/orf_version.h" <<H
#define ORF_VERSION_NUMBER "$VER_NUM"
#define ORF_VERSION_TAG "v$VER_NUM"
#define ORF_VERSION_TEXT "$VER_TEXT"
H
log "orf_version.h: ORF_VERSION_TEXT=\"$VER_TEXT\""

log "== compile rfpc game/platform C sources (MSVC) =="
# collect sources (same as ninja)
GAME_SRCS=()
while IFS= read -r f; do
  # avoid linking both bink implementations
  if [ ! -f "$TMP/lib/avcodec.lib" ]; then
    # MSVC probe without ffmpeg libs: use bink_none
    if [ "$f" = "game/bink.c" ]; then continue; fi
  else
    if [ "$f" = "game/bink_none.c" ] && [ -f "$ROOT_DIR/game/bink.c" ]; then continue; fi
  fi
  GAME_SRCS+=("$f")
done < <(cd "$ROOT_DIR" && ls game/*.c game/third_party/*.c game/third_party/monocypher/*.c game/third_party/lzma/*.c 2>/dev/null)
PLAT_SRCS=(
  # Mirrors platforms/pc/CMakeLists.txt's rfpc_platform: the platform layer, the renderers and the
  # Vulkan frame's split files (P3 of the 0.8.1 rebase re-added upstream's new files here; the list
  # had been left at the 0.8.0 shape and its link failed with 160 unresolved externals).
  platforms/pc/src/platform/plat_pc.c
  platforms/pc/src/platform/plat_pc_crash.c
  platforms/pc/src/platform/plat_pc_vklayers.c
  platforms/pc/src/platform/plat_pc_sample.c
  platforms/pc/src/platform/plat_pc_fs.c
  platforms/pc/src/platform/plat_pc_input.c
  platforms/pc/src/platform/plat_pc_dinput.c
  platforms/pc/src/platform/plat_pc_xinput.c
  platforms/pc/src/platform/plat_pc_vidmode.c
  platforms/pc/src/platform/plat_pc_net.c
  platforms/pc/shared/orf_vidmode.c
  platforms/pc/shared/orf_config.c
  platforms/pc/shared/orf_wheels.c
  platforms/pc/src/gfx/gfx_pc.c
  platforms/pc/src/gfx/gfx_null.c
  platforms/pc/src/vulkan/vk_core.c
  platforms/pc/src/vulkan/vk_core_start.c
  platforms/pc/src/vulkan/vk_mem.c
  platforms/pc/src/vulkan/vk_frame.c
  platforms/pc/src/vulkan/vk_frame_checkpoints.c
  platforms/pc/src/vulkan/vk_frame_copies.c
  platforms/pc/src/vulkan/vk_frame_draw.c
  platforms/pc/src/vulkan/vk_frame_prepass.c
  platforms/pc/src/vulkan/vk_frame_rain.c
  platforms/pc/src/vulkan/vk_frame_record.c
  platforms/pc/src/vulkan/vk_frame_shadows.c
  platforms/pc/src/vulkan/vk_frame_targets.c
  platforms/pc/src/vulkan/vk_tex.c
  platforms/pc/src/vulkan/vk_prog.c
  platforms/pc/src/vulkan/vk_prog_glsl.c
  platforms/pc/src/vulkan/vk_hlsl.c
  platforms/pc/src/vulkan/vk_tone.c
  platforms/pc/src/vulkan/vk_post.c
  platforms/pc/src/vulkan/vk_rain.c
  platforms/pc/src/vulkan/vk_glass.c
)
# excludes? keep same set roughly
RFPC_LIST=()
for src in "${GAME_SRCS[@]}" "${PLAT_SRCS[@]}"; do
  [ -f "$ROOT_DIR/$src" ] && RFPC_LIST+=("$src")
done
pool_begin "${#RFPC_LIST[@]}"
for src in "${RFPC_LIST[@]}"; do
  obj="$TMP/obj/rfpc/${src%.c}.obj"
  # per-source includes
  INC=( "/I$(z "$ROOT_DIR/game")" "/I$(z "$ROOT_DIR/platforms/pc/src")" "/I$(z "$ROOT_DIR/platforms/pc/src/platform")" "/I$(z "$ROOT_DIR/platforms/pc/src/gfx")" "/I$(z "$ROOT_DIR/platforms/pc/src/vulkan")" "/I$(z "$ROOT_DIR/platforms/pc/shared")" "/I$(z "$ROOT_DIR/shared")" "/I$(z "$ROOT_DIR/game/third_party")" "/I$(z "$ROOT_DIR/game/third_party/monocypher")" "/I$(z "$ROOT_DIR/game/third_party/lzma")" "/I$(z "$ZINC")" "/I$(z "$LUA_SRC")" )
  # SDL3/ffmpeg/glslang includes if present
  [ -d "$ROOT_DIR/build/pc-linux/release/_deps/sdl3-src/include" ] && INC+=( "/I$(z "$ROOT_DIR/build/pc-linux/release/_deps/sdl3-src/include")" )
  [ -d "$ROOT_DIR/build/pc-linux/release/_deps/ffmpeg-src" ] && INC+=( "/I$(z "$ROOT_DIR/build/pc-linux/release/_deps/ffmpeg-src")" )
  [ -d "$ROOT_DIR/build/pc-linux/release/_deps/rfv_ffmpeg-src" ] && INC+=( "/I$(z "$ROOT_DIR/build/pc-linux/release/_deps/rfv_ffmpeg-src")" )
  [ -d "$ROOT_DIR/build/pc-linux/release/ffmpeg/include" ] && INC+=( "/I$(z "$ROOT_DIR/build/pc-linux/release/ffmpeg/include")" )
  [ -d "$ROOT_DIR/build/pc-linux/release/_deps/glslang-src" ] && INC+=( "/I$(z "$ROOT_DIR/build/pc-linux/release/_deps/glslang-src")" )
  [ -d "$ROOT_DIR/build/pc-linux/release/_deps/sdl3-src/src/video/khronos" ] && INC+=( "/I$(z "$ROOT_DIR/build/pc-linux/release/_deps/sdl3-src/src/video/khronos")" )
  EXTRA=()
  case "$src" in
    game/third_party/dr_mp3.c) EXTRA+=(/DDR_MP3_NO_SIMD) ;;
    game/third_party/lzma/CpuArch.c) EXTRA+=(/DZ7_NO_SHA_STUB) ;;
    # Avoid MSVC x64 vector-call helpers (__vdecl_floorf4/__vdecl_fmod2) in probe link.
    game/rainfx_glass.c|game/sky.c) EXTRA+=(/Od) ;;
  esac
  pool_job "$src" "$obj" "${EXTRA[@]}" "${INC[@]}" "$(z "$ROOT_DIR/$src")"
done
pool_finish "rfpc"

# generate minimal DirectX import libs if missing (x64)
mkdir -p "$TMP/lib"
# prefer real x64 SDK libs when available (avoid x86 libs)
for lib in dinput8.lib dxguid.lib bcrypt.lib; do
  if [ ! -f "$TMP/lib/$lib" ]; then
    for cand in "$VS2010_ROOT/sdk7.1/Lib/x64/$lib" "$SDK7_X64_LIBS/$lib"; do
      if [ -f "$cand" ]; then cp "$cand" "$TMP/lib/$lib"; break; fi
    done
  fi
done
if [ ! -f "$TMP/lib/dinput8.lib" ]; then
  cat > "$TMP/dinput8.def" <<'DEF'
LIBRARY dinput8.dll
EXPORTS
DirectInput8Create
DEF
  "$WINE" "$LIBEXE" /nologo /def:"$(z "$TMP/dinput8.def")" /out:"$(z "$TMP/lib/dinput8.lib")" /machine:x64 >>"$LOG" 2>&1 || true
fi
if [ ! -f "$TMP/lib/dxguid.lib" ]; then
  # Build a local dxguid-like static lib defining DirectInput GUIDs/data formats.
  # Avoids importing dxguid.dll (not present in Wine) and missing c_dfDI* symbols.
  cat > "$TMP/dxguid_shim.c" <<'C'
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <initguid.h>
#include <dinput.h>

static DIOBJECTDATAFORMAT g_kbd_fmt[1];
static DIOBJECTDATAFORMAT g_joy_fmt[1];
const DIDATAFORMAT c_dfDIKeyboard = { sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_RELAXIS, 256, 0, g_kbd_fmt };
const DIDATAFORMAT c_dfDIJoystick = { sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_ABSAXIS, 80, 0, g_joy_fmt };
const DIDATAFORMAT c_dfDIJoystick2 = { sizeof(DIDATAFORMAT), sizeof(DIOBJECTDATAFORMAT), DIDF_ABSAXIS, 80, 0, g_joy_fmt };
C
  "${PRIO[@]}" "$WINE" "$CL" /nologo /c /O2 /W2 /D_CRT_SECURE_NO_WARNINGS "$(z "$TMP/dxguid_shim.c")" "/Fo$(z "$TMP/obj/dxguid_shim.obj")" >>"$LOG" 2>&1 || true
  if [ -f "$TMP/obj/dxguid_shim.obj" ]; then
    "$WINE" "$LIBEXE" /nologo "/OUT:$(z "$TMP/lib/dxguid.lib")" "$(z "$TMP/obj/dxguid_shim.obj")" >>"$LOG" 2>&1 || true
  fi
fi

if [ ! -f "$TMP/lib/bcrypt.lib" ]; then
  cat > "$TMP/bcrypt.def" <<'DEF'
LIBRARY bcrypt.dll
EXPORTS
BCryptGenRandom
DEF
  "$WINE" "$LIBEXE" /nologo /def:"$(z "$TMP/bcrypt.def")" /out:"$(z "$TMP/lib/bcrypt.lib")" /machine:x64 >>"$LOG" 2>&1 || true
fi

# SDL3 import lib (from known DLL locations) for MSVC link probe
if [ ! -f "$TMP/lib/SDL3.lib" ]; then
  SDL3_DLL=""
  # R1 (publication): the middle candidate used to `find` through ANOTHER account's home directory - it named
  # that account in the repository, and it took over two minutes when the first candidate was missing. It is
  # now a file under $SCRATCH/sdl3/ (copied there from wherever this machine's SDL3.dll lives; a
  # different machine points its own copy at the same place).
  for cand in \
    "$ROOT_DIR/build/pc-linux/release/_deps/sdl3-build/SDL3.dll" \
    "$SCRATCH/sdl3/SDL3.dll" \
    "$(find /usr -name 'SDL3.dll' 2>/dev/null | head -1)"; do
    [ -n "$cand" ] && [ -f "$cand" ] && SDL3_DLL="$cand" && break
  done
  if [ -n "$SDL3_DLL" ]; then
    objdump -p "$SDL3_DLL" | python3 -c "
import sys
exports=[]; in_table=False
for line in sys.stdin:
    line=line.rstrip()
    if '[Ordinal/Name Pointer] Table' in line:
        in_table=True; continue
    if in_table:
        s=line.strip()
        if not s:
            if exports: break
            continue
        if s.startswith('[') and ']' in s:
            name=s.split(']',1)[1].strip()
            if name: exports.append(name)
        else:
            if exports: break
print('LIBRARY SDL3.dll')
print('EXPORTS')
for e in exports: print(e)
" > "$TMP/SDL3.def" 2>>"$LOG" || true
    if [ -s "$TMP/SDL3.def" ]; then
      "$WINE" "$LIBEXE" /nologo /def:"$(z "$TMP/SDL3.def")" /out:"$(z "$TMP/lib/SDL3.lib")" /machine:x64 >>"$LOG" 2>&1 || true
      log "SDL3 import lib generated from $SDL3_DLL"
    fi
  else
    log "BLOCKER missing dep lib: SDL3.lib (no SDL3.dll found for import-lib generation)"
  fi
fi

# Vulkan loader import lib (for link probe)
if [ ! -f "$TMP/lib/vulkan-1.lib" ]; then
  cat > "$TMP/vulkan-1.def" <<'DEF'
LIBRARY vulkan-1.dll
EXPORTS
vkGetInstanceProcAddr
vkCreateInstance
vkEnumerateInstanceVersion
vkEnumerateInstanceLayerProperties
vkEnumerateInstanceExtensionProperties
DEF
  "$WINE" "$LIBEXE" /nologo /def:"$(z "$TMP/vulkan-1.def")" /out:"$(z "$TMP/lib/vulkan-1.lib")" /machine:x64 >>"$LOG" 2>&1 || true
fi
# UCRT import lib for mixed MSVC14 toolchain objects (prefer Wine ucrtbase.dll exports).
if [ ! -f "$TMP/lib/ucrtbase.lib" ]; then
  # J7: the Wine tree comes from $WINE itself (or WINE_ROOT), not from a machine-local path;
  # UCRT_SEARCH_ROOT widens the fallback when the tree lives elsewhere.
  if [ -z "${WINE_ROOT:-}" ]; then
    WINE_ROOT=$(CDPATH='' cd -- "$(dirname -- "$WINE")/.." 2>/dev/null && pwd) || WINE_ROOT=""
  fi
  UCRT_SEARCH_ROOT="${UCRT_SEARCH_ROOT:-${WINE_ROOT:-$HOME}}"
  UCRT_DLL=""
  for cand in \
    "$WINE_ROOT/lib/wine/x86_64-windows/ucrtbase.dll" \
    "$(find /usr -name 'ucrtbase.dll' -path '*x86_64*windows*' 2>/dev/null | head -1)" \
    "$(find "$UCRT_SEARCH_ROOT" -name 'ucrtbase.dll' -path '*x86_64*windows*' 2>/dev/null | head -1)"; do
    [ -n "$cand" ] && [ -f "$cand" ] && UCRT_DLL="$cand" && break
  done
  if [ -n "$UCRT_DLL" ]; then
    objdump -p "$UCRT_DLL" | python3 -c "
import sys
exports=[]; in_table=False
for line in sys.stdin:
    line=line.rstrip()
    if '[Ordinal/Name Pointer] Table' in line:
        in_table=True; continue
    if in_table:
        s=line.strip()
        if not s:
            if exports: break
            continue
        if s.startswith('[') and ']' in s:
            name=s.split(']',1)[1].strip()
            if name: exports.append(name)
        else:
            if exports: break
print('LIBRARY ucrtbase.dll')
print('EXPORTS')
for e in exports: print(e)
" > "$TMP/ucrtbase.def" 2>>"$LOG" || true
    if [ -s "$TMP/ucrtbase.def" ]; then
      "$WINE" "$LIBEXE" /nologo /def:"$(z "$TMP/ucrtbase.def")" /out:"$(z "$TMP/lib/ucrtbase.lib")" /machine:x64 >>"$LOG" 2>&1 || true
      log "ucrtbase import lib generated from $UCRT_DLL"
    fi
  fi
fi
for stub in ucrt libucrt; do
  if [ ! -f "$TMP/lib/${stub}.lib" ] && [ -f "$TMP/lib/ucrtbase.lib" ]; then
    cp "$TMP/lib/ucrtbase.lib" "$TMP/lib/${stub}.lib"
  fi
done
# fallback to msvcrt import lib only when ucrtbase is unavailable
for stub in ucrt libucrt; do
  if [ ! -f "$TMP/lib/${stub}.lib" ] && [ -f "$VS2010_ROOT/VC/lib/amd64/msvcrt.lib" ]; then
    cp "$VS2010_ROOT/VC/lib/amd64/msvcrt.lib" "$TMP/lib/${stub}.lib"
  fi
done
LIB="$(z "$TMP/lib");$WIN_LIB"
export LIB


log "== link attempt =="
# compile small compat shim (math/CRT gaps) for probe link.
cat > "$TMP/stdio_shim.c" <<'C'
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>
#pragma function(floor, ceil, floorf, ceilf)
int __cdecl _vsnprintf(char*, size_t, const char*, va_list);
int __cdecl _vscprintf(const char*, va_list);
int __cdecl vsnprintf(char *buf, size_t size, const char *fmt, va_list ap) {
    va_list ap2;
    int n;
    ap2 = ap;
    n = _vsnprintf(buf, size, fmt, ap2);
    if (n < 0) {
        ap2 = ap;
        n = _vscprintf(fmt, ap2);
    }
    if (buf && size > 0 && n >= (int)size) buf[size - 1] = '\0';
    return n;
}
int __cdecl snprintf(char *buf, size_t size, const char *fmt, ...) {
    va_list ap; int n;
    va_start(ap, fmt);
    n = vsnprintf(buf, size, fmt, ap);
    va_end(ap);
    return n;
}
char *strtok_r(char *str, const char *delim, char **saveptr) {
    char *p, *start;
    if (str) *saveptr = str;
    if (!*saveptr) return NULL;
    p = *saveptr;
    while (*p && strchr(delim, (unsigned char)*p)) p++;
    if (!*p) { *saveptr = p; return NULL; }
    start = p;
    while (*p && !strchr(delim, (unsigned char)*p)) p++;
    if (*p) { *p++ = '\0'; }
    *saveptr = p;
    return start;
}
float __cdecl strtof(const char *nptr, char **endptr) { return (float)strtod(nptr, endptr); }
long lrint(double x) { return (long)((x >= 0.0) ? floor(x + 0.5) : ceil(x - 0.5)); }
long lrintf(float x) { return (long)((x >= 0.0f) ? floorf(x + 0.5f) : ceilf(x - 0.5f)); }
float rintf(float x) { return (float)((x >= 0.0f) ? floorf(x + 0.5f) : ceilf(x - 0.5f)); }
double rint(double x) { return (x >= 0.0) ? floor(x + 0.5) : ceil(x - 0.5); }
float roundf(float x) { return (x >= 0.0f) ? floorf(x + 0.5f) : ceilf(x - 0.5f); }
double round(double x) { return (x >= 0.0) ? floor(x + 0.5) : ceil(x - 0.5); }
float nearbyintf(float x) { return rintf(x); }
double nearbyint(double x) { return rint(x); }
double nextafter(double x, double y) { (void)x; return y; }
float nextafterf(float x, float y) { (void)x; return y; }
double lgamma(double x) { (void)x; return 0.0; }
float exp2f(float x) { return powf(2.0f, x); }
double exp2(double x) { return pow(2.0, x); }
long lround(double x) { return lrint(x); }
long lroundf(float x) { return lrintf(x); }
float log2f(float x) { return logf(x) / 0.6931471805599453f; }
double log2(double x) { return log(x) / 0.6931471805599453; }
float truncf(float x) { return x >= 0 ? floorf(x) : ceilf(x); }
double trunc(double x) { return x >= 0 ? floor(x) : ceil(x); }
double cbrt(double x) { return pow(x, 1.0/3.0); }
float cbrtf(float x) { return powf(x, 1.0f/3.0f); }
long long atoll(const char *s) { return _atoi64(s); }
int __cdecl __isnanf(float x) { volatile float v=x; return v!=v; }
int __cdecl __isnan(double x) { volatile double v=x; return v!=v; }
int __cdecl isnan(double x) { volatile double v=x; return v!=v; }
int __cdecl isfinite(double x) { return _finite(x); }
int __cdecl signbit(double x) { return (x < 0.0); }
double __cdecl fmax(double a, double b){ return (a>b)?a:b; }
double __cdecl fmin(double a, double b){ return (a<b)?a:b; }
float __cdecl fmaxf(float a, float b){ return (a>b)?a:b; }
float __cdecl fminf(float a, float b){ return (a<b)?a:b; }
/* fabsf/fabs are macros in this CRT's math.h: undefined before defining the functions. */
#ifdef fabsf
#undef fabsf
#endif
#ifdef fabs
#undef fabs
#endif
float __cdecl fabsf(float x){ return x < 0.0f ? -x : x; }
double __cdecl fabs(double x){ return x < 0.0 ? -x : x; }
void __cdecl __report_rangecheckfailure(void) { }
/* For MSVC14-compiled objects using UCRT headers, stdout/stderr/stdin macros
   resolve to __acrt_iob_func(idx). When linking against legacy msvcrt.dll,
   provide __acrt_iob_func that maps into msvcrt's __iob_func() table.
   Do NOT provide a fake __iob_func here: let msvcrt.lib supply the real one.
   msvcrt x64 FILE layout is 48 bytes. */
struct _msvcrt_iobuf { char *_ptr; int _cnt; char *_base; int _flag; int _file; int _charbuf; int _bufsiz; char *_tmpfname; char _pad[8]; };
void *__cdecl __iob_func(void);
void *__cdecl __acrt_iob_func(unsigned idx) { return ((struct _msvcrt_iobuf *)__iob_func()) + idx; }
C
"${PRIO[@]}" "$WINE" "$CL" /nologo /c /O2 /Oi- /W2 /wd4996 /D_CRT_SECURE_NO_WARNINGS "$(z "$TMP/stdio_shim.c")" "/Fo$(z "$TMP/obj/stdio_shim.obj")" >>"$LOG" 2>&1 || true

OBJS=()
while IFS= read -r o; do OBJS+=("$(z "$o")"); done < <(find "$TMP/obj/rfpc" -name '*.obj' -type f | sort)
[ -f "$TMP/obj/stdio_shim.obj" ] && OBJS+=("$(z "$TMP/obj/stdio_shim.obj")")
# Also generate a dedicated math shim for symbols absent from msvcrt.dll in this probe mode.
cat > "$TMP/math_shim.c" <<'C'
#ifdef fabsf
#undef fabsf
#endif
float __cdecl fabsf(float x){ return x < 0.0f ? -x : x; }
C
"${PRIO[@]}" "$WINE" "$CL" /nologo /c /O2 /W2 /wd4996 /D_CRT_SECURE_NO_WARNINGS "$(z "$TMP/math_shim.c")" "/Fo$(z "$TMP/obj/math_shim.obj")" >>"$LOG" 2>&1 || true
[ -f "$TMP/obj/math_shim.obj" ] && OBJS+=("$(z "$TMP/obj/math_shim.obj")")
[ -f "$TMP/obj/dxguid_shim.obj" ] && OBJS+=("$(z "$TMP/obj/dxguid_shim.obj")")
if [ ${#OBJS[@]} -eq 0 ]; then log "BLOCKER: no objects to link"; exit 1; fi
LIBS=()
[ -f "$TMP/lib/zlib.lib" ] && LIBS+=("$(z "$TMP/lib/zlib.lib")")
[ -f "$TMP/lib/lua.lib" ] && LIBS+=("$(z "$TMP/lib/lua.lib")")
[ -f "$TMP/lib/SDL3.lib" ] && LIBS+=("$(z "$TMP/lib/SDL3.lib")")
for need in avformat.lib avcodec.lib avutil.lib glslang.lib; do
  [ -f "$TMP/lib/$need" ] || log "BLOCKER missing dep lib: $need (needs MSVC build or prebuilt MSVC import lib)"
done
set +e
# Static CRT (libcmt/libcpmt): the objects are compiled /MT (their /DEFAULTLIB is LIBCMT), so the exe needs no
# MSVCR100.dll on the target. Linking msvcrt.lib instead pulled in the VC++ 2010 DLL CRT.
SYSLIBS=(kernel32.lib user32.lib gdi32.lib winspool.lib shell32.lib ole32.lib oleaut32.lib uuid.lib comdlg32.lib advapi32.lib winmm.lib ws2_32.lib iphlpapi.lib setupapi.lib version.lib imm32.lib dinput8.lib vulkan-1.lib bcrypt.lib oldnames.lib libcmt.lib libcpmt.lib)
# /MAP on by default (T1): a crash's stack can only be read back through the map of **the same objects in this
# script's order** - a naive `find | sort` relink gives a different layout and useless symbols, and without a
# map at all the technique lived only as prose (knowledge/topics/msvc-probe-build.md). The map is written next
# to the build, not staged into --out: it is a build record, not something the package ships, and it does not
# change the exe (the byte-reproducibility step below still applies).
LINK_MAP="$TMP/rfpc_msvc.map"
run "$WINE" "$LINK" /nologo /FORCE:MULTIPLE /SUBSYSTEM:CONSOLE /ENTRY:mainCRTStartup "/OUT:$(z "$TMP/rfpc_msvc.exe")" "/MAP:$(z "$LINK_MAP")" "${OBJS[@]}" "${LIBS[@]}" "${SYSLIBS[@]}" 
LINK_RC=$?
set -e
log "link_exit=$LINK_RC"
[ -f "$LINK_MAP" ] && log "map=$LINK_MAP ($(wc -c <"$LINK_MAP") bytes; symbolise a crash with tools/minidump_bt.py <crash.dmp> $LINK_MAP)"
if [ $LINK_RC -eq 0 ]; then log "PASS: $TMP/rfpc_msvc.exe"; else log "BLOCKER: link failed (see log). Likely missing MSVC-built SDL3/ffmpeg/glslang/spirv-tools libs."; fi
# I7: VS2010's link.exe stamps the image with the wall clock - the PE header's TimeDateStamp and
# the same u32 once more inside .rdata - so two builds of identical sources differ by exactly
# those bytes (measured: 4 bytes, 2 occurrences, 843 s apart). Windows never reads the field, so
# zero every 4-byte-aligned copy of the value: the exe, and with it the package, becomes
# byte-reproducible. The zig cross-build needs no such step: its stamp is a fixed constant.
if [ "$LINK_RC" -eq 0 ]; then
  python3 - "$TMP/rfpc_msvc.exe" <<'PYEOF'
import struct, sys
p = sys.argv[1]
d = bytearray(open(p, 'rb').read())
e = struct.unpack_from('<I', d, 0x3c)[0]
if bytes(d[e:e + 4]) != b'PE\0\0':
    sys.exit('not a PE file: %s' % p)
off = e + 8
stamp = bytes(d[off:off + 4])
if stamp == b'\0\0\0\0':
    print('  pe_stamp: already zero')
    sys.exit(0)
hits, i = [], 0
while True:
    i = d.find(stamp, i)
    if i < 0:
        break
    if i % 4 == 0:                      # only aligned copies: a stray match in code would not be this field
        hits.append(i)
    i += 4
for i in hits:
    d[i:i + 4] = b'\0\0\0\0'
open(p, 'wb').write(d)
print('  pe_stamp: %d -> 0, zeroed %d aligned occurrence(s) (%s)' % (
    struct.unpack('<I', stamp)[0], len(hits), ', '.join(str(h) for h in hits)))
PYEOF
fi

# J3: --out stages a runnable dist from the timestamped build dir (no manual cp): the exe,
# the runtime DLLs (explicit allowlist — keeps zig-only stragglers such as SPIRV.dll, task L4,
# out of this dist), the content packs, and the generic shader cache; never runtime state or
# stale probe exes.
if [ -n "$OUT" ] && [ "$LINK_RC" -eq 0 ]; then
  mkdir -p "$OUT"
  cp "$TMP/rfpc_msvc.exe" "$OUT/rfpc.exe"
  rm -f "$OUT"/rfpc_fix*.exe
  if [ -d "$OUT/run" ]; then # runtime state never belongs in a stage: keep only the shader cache
    SPIRV_KEEP="$TMP/stage_spirv_keep"; rm -rf "$SPIRV_KEEP"
    [ -d "$OUT/run/cache/spirv" ] && cp -r "$OUT/run/cache/spirv" "$SPIRV_KEEP"
    rm -rf "$OUT/run"
    if [ -d "$SPIRV_KEEP" ]; then mkdir -p "$OUT/run/cache"; cp -r "$SPIRV_KEEP" "$OUT/run/cache/spirv"; fi
  fi
  DLLS=(SDL3.dll glslang.dll libglslang-default-resource-limits.dll libSPIRV-Tools.dll libSPIRV-Tools-opt.dll libSPIRV-Tools-shared.dll libstdc++-6.dll libgcc_s_seh-1.dll libwinpthread-1.dll)
  DLL_MISSING=()
  for d in "${DLLS[@]}"; do
    srcdll=""
    for cand in "$ROOT_DIR/dist/rfpc_msvc/$d" "$ROOT_DIR/dist/rfpc/$d" "$ROOT_DIR/build/pc-linux/release/$d"; do
      [ -f "$cand" ] && { srcdll="$cand"; break; }
    done
    # The first candidate is this very stage when --out dist/rfpc_msvc: copying it onto itself
    # makes cp fail ("are the same file") and set -e aborts before the packs are staged (I9).
    if [ -n "$srcdll" ]; then
      if [ ! "$srcdll" -ef "$OUT/$d" ]; then cp -f "$srcdll" "$OUT/$d"; fi
    else
      DLL_MISSING+=("$d")
    fi
  done
  if [ ${#DLL_MISSING[@]} -gt 0 ]; then log "stage warning: runtime DLLs not found: ${DLL_MISSING[*]}"; fi
  # L6: the licences of those DLLs, kept in the repository (packs/licenses) so a standalone MSVC
  # build ships them too. Missing files only: the pack loop below skips licenses/ as a whole.
  if [ -d "$ROOT_DIR/packs/licenses" ]; then
    mkdir -p "$OUT/licenses"
    for f in "$ROOT_DIR"/packs/licenses/*; do
      [ -f "$f" ] || continue
      [ -f "$OUT/licenses/$(basename "$f")" ] || cp "$f" "$OUT/licenses/" || true
    done
  fi
  for d in licenses pitcrew steeringpack themes weather wheels; do # packs are data: copy when missing
    if [ ! -d "$OUT/$d" ]; then
      for cand in "$ROOT_DIR/dist/rfpc_msvc/$d" "$ROOT_DIR/dist/rfpc/$d"; do
        [ -d "$cand" ] && { cp -r "$cand" "$OUT/$d"; break; }
      done
    fi
  done
  if [ ! -d "$OUT/run/cache/spirv" ]; then # generic compiled-shader cache (Wine needs it to run)
    for cand in "$ROOT_DIR/dist/rfpc_msvc/run/cache/spirv" "$ROOT_DIR/dist/rfpc/run/cache/spirv"; do
      if [ -d "$cand" ]; then mkdir -p "$OUT/run/cache"; cp -r "$cand" "$OUT/run/cache/spirv"; break; fi
    done
  fi
  if [ ! -d "$OUT/run/cache/spirv" ]; then log "stage warning: run/cache/spirv missing (package_msvc_release.sh needs it)"; fi
  log "staged: $OUT/rfpc.exe ($(wc -c < "$OUT/rfpc.exe" | tr -d ' ') bytes); smoke with: scripts/smoke_{rf1,gtr2}_wine.sh --dist $OUT"
fi
log "log=$LOG"
# A link that did not produce an executable is a failed build. The script used to end on `log`
# and so returned 0 whatever LINK_RC was: in the 0.8.1 rebase a link with 160 unresolved
# externals still read as a green MSVC build (found 2026-12-11).
if [ -n "${LINK_RC:-}" ] && [ "$LINK_RC" -ne 0 ]; then
  log "FAILED: the MSVC link produced no executable (link_exit=$LINK_RC)"
  exit 1
fi
# W14: prune old work dirs on success. They had accumulated to 100 dirs / 14 GB (cleaned
# manually 2026-12-14); keep the newest KEEP by mtime, --keep -1 disables.
if [ "$KEEP" -ge 0 ]; then
  n=0; kept=0; pruned=0
  while IFS= read -r d; do
    n=$((n + 1))
    if [ "$n" -le "$KEEP" ]; then kept=$((kept + 1)); else rm -rf "$d"; pruned=$((pruned + 1)); fi
  done < <(ls -1dt "$(dirname "$TMP")"/msvc-full.* 2>/dev/null)
  log "work dirs: kept $kept, pruned $pruned (keep=$KEEP)"
fi
exit 0
