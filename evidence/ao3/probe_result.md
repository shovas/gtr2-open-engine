# AO3 — MSVC runtime shader compilation probe (2026-12-18)

## Symptom (from MISSION / prior evidence)
- MSVC-built exe loads `glslang 16.7.0` but produces no code, making shipped SPIR-V cache mandatory.

## Probe (no full rebuild)
- Minimal C probe (`/tmp/open-gtr2/ao3/probe.c`, C89) loads `glslang.dll` by path, calls glslang_initialize_process/get_version/shader_create/preprocess/parse/program_link/SPIRV_generate/get_size/get, compiles a trivial `#version 460` vertex shader.
- DLL: `dist/rfpc/glslang.dll` (16.7.0) + deps (libSPIRV-Tools*.dll, libstdc++-6.dll, libwinpthread-1.dll, libgcc_s_seh-1.dll) copied alongside.

### Results
- **zig cross-compiled probe** (`zig cc -target x86_64-windows-gnu`): SUCCESS — version=16.7.0, preprocess=1 parse=1 link=1, `spv_words=170`, magic=0x07230203.
- **VS2010 MSVC-compiled probe** (`cl.exe` x86_amd64, VS2010+SDK7.1): SUCCESS — version=16.7.0, preprocess=1 parse=1 link=1, `spv_words=512`, magic=0x07230203.

## Interpretation (bounded)
- The glslang DLL and its C interface work correctly when called from both a zig-compiled and a VS2010-compiled exe. The failure is specific to the **modern MSVC 14.52**-built rfpc.exe (the build that produced 469 compilation units per MISSION notes), not to the DLL or to "MSVC" in general.
- This isolates the boundary to: MSVC14-compiled rfpc object code / ABI vs glslang C interface (struct layout/packing, calling convention, or enum/int size) or to the MSVC14 runtime/CRT mix — NOT a glslang DLL issue.

## Next probe (not yet run)
- Compile the same probe with MSVC 14.52 using the same include/lib/patch setup as `scripts/build_pc_msvc_full.sh` (needs UCRT+patched SDK headers). If MSVC14 probe fails => toolchain/ABI issue in the call; if it succeeds => issue is in rfpc's use (resource struct, options, or code path) under MSVC14.
- Also compare `sizeof(glslang_input_t)`, `sizeof(glslang_resource_t)`, `offsetof` key fields under zig vs MSVC14.

## MSVC14-compiled probe (hybrid link) — 2026-12-18 20:15 host
- Compiled `probe_call.c` (same GLSL compile path + sizeof/offsetof) with MSVC 14.52 (`cl.exe /O2 /GS- /Zl /MD`, VS2010+SDK7.1 headers, patched as build_pc_msvc_full.sh) into an obj; linked with zig cc into an exe.
- Result: **SUCCESS** — same SPIR-V output (512 words, magic 0x07230203).
- Layout (MSVC14): sizeof(glslang_input_t)=96, sizeof(glslang_resource_t)=444, sizeof(glslang_spv_options_t)=80, sizeof(glslang_version_t)=24; key offsets match expected (language=0,stage=4,client=8,client_version=12,target_language=16,target_language_version=20,code=24,default_version=32,default_profile=36,messages=48,resource=56,limits=408).

## HLSL probe (rfpc-like flags) — MSVC14-compiled
- `probe_hlsl2.c`: HLSL DX9-compat messages (SPV_RULES|VULKAN_RULES|READ_HLSL|HLSL_DX9_COMPATIBLE|HLSL_LEGALIZATION), real entry points (`PS_Main`/`VS_Main`), tex2D/mul/matrix, same as rfpc uses.
- zig-compiled: ok (ps 599 words, vs 869 words).
- MSVC14-compiled obj (hybrid link): ok (ps 599 words, vs 869 words). Identical output.

## Conclusion (narrowed)
- MSVC14 compiler/codegen/ABI/struct-layout is NOT the cause. The glslang C interface works from MSVC14-compiled code for both GLSL and HLSL with rfpc's flags.
- The real symptom (dist/rfpc_msvc rfpc.exe: "glslang 16.7.0 loaded" then many "does not compile:" with empty info-log; see `/tmp/open-gtr2/evidence/rfpc_msvc_rf1_stdout2.txt`) is therefore in rfpc's integration when built as that binary: suspect (a) corrupted/NULL shader text or entry pointer at call site, (b) g_res not initialized, or (c) a build-specific UB in vk_prog.c. The log shows empty `glslang_shader_get_info_log` on preprocess/parse failure.
- **Not yet root-caused to a single line.** Next concrete step: instrument vk_prog.c (log text ptr/len/entry/messages/resource ptr on failure) and run a zig-built exe to confirm no repro, then rebuild/reproduce with the MSVC14 toolchain to capture the bad value — or run the existing MSVC dist under a debugger/wine trace. No full rebuild done.

## Instrumented MSVC14 rfpc repro (2026-12-18 20:45 host)
- Added failure-path diag in `vk_prog.c` (logs stage/hlsl/pre/parse/entry/text ptr/len/messages/resource/version/profile/spv_target + glslang info log; and early NULL/empty-text guard). Zig build confirmed diag works.
- Zig (no-cache, GTR2/4Monza): compiles shaders; one real failure logged with non-NULL text/real glslang log:
  - `shader compile diag: stage=4 hlsl=0 pre=1 parse=0 entry='main' text=... len=19851 msg=0x18 res=... ver=460/1 spv=67072 log='ERROR: ... 'SSR_STEPS' : undeclared identifier ...'` (only that shader; no mass HLSL failures).
- MSVC14-built rfpc.exe (same source, `scripts/build_pc_msvc_full.sh --mode normal --jobs 4`, no-cache, same GTR2 case): glslang loads, but EVERY shader fails before our parse diag. glslang prints: `Error creating shader: null input(0x...non-null)/input->code` / `input->code = 0000000000000000` (repeated for tone-mapping triangle/table/pass/import and basic program etc.). Our NULL/empty-text guard (fires if `text` arg is NULL/empty) did NOT fire, and the built binary contains the guard string.
- **Root cause (narrowed, evidence-backed):** on the MSVC14 full build, glslang receives `input->code == NULL` even though the caller's `text` argument is non-NULL (guard not taken) and even for static string literals (`k_tri_vs`, tone-mapping triangle). This is not the glslang DLL/ABI/layout (MSVC14 probes pass). It is a **full-MSVC-build codegen/calling/struct-passing corruption** affecting `vk_spirv`'s glslang_input_t handoff (likely interaction with the MSVC shim/link setup: `/FORCE:MULTIPLE`, stdio_shim vsnprintf, or an MSVC14 codegen issue in this TU/build) — the input struct's `code` field is NULL as seen by glslang despite being set from a non-NULL `text`. 
- **Fix/constraint status:** not fixed. Precise next step to resolve: (1) log `&in` and `in.code` value inside vk_spirv (after set, before create) under a debug flag and confirm mismatch on MSVC14 build; (2) compare generated code / disable optimization for vk_prog.c (`/Od`) or remove `/FORCE:MULTIPLE` conflict to isolate; (3) if struct offset mismatch at runtime, force `#pragma pack`/verify header used by full build. Constraint: cannot complete without another instrumented MSVC14 rebuild+run (heavy; /tmp was tight). The zig build is unaffected.

## Root cause (confirmed) + fix (2026-12-18 21:00 host)
- **Root cause (single line/point):** `scripts/build_pc_msvc_full.sh` generated a zinc stub `glslang_c_interface.h` with wrong `glslang_input_t` layout (`code` at offset 40, plus extra `strings/strings_count/entrypoint/source_entrypoint`; real glslang 16.7.0 header has `code` at offset 24). vk_prog.c compiled against that stub, so it wrote `in.code` at offset 40 while the real `glslang.dll` read `code` at offset 24 (NULL). Confirmed by MSVC14 instrumented build: `shader create failed: ... text=0x...non-NULL in.code=0x...same &in=...` but glslang printed `input->code = 0000000000000000` for every shader (including static `k_tri_vs`).
- **Fix:** `build_pc_msvc_full.sh` now prefers the real glslang 16.7.0 headers (`$SCRATCH/glslangpkg/mingw64/include`, vulkansdk, glslang-src) over the stub.
- **Verification (no-cache GTR2/4Monza, MSVC14-built rfpc.exe, dist/rfpc_msvc_ao3):** `glslang 16.7.0 loaded`; no null-input/code failures; shaders compile at runtime. Only remaining failure is the same `the sun's probe fragment` GLSL `SSR_STEPS` undeclared identifier seen on zig build too (valid text ptr len=19851, real glslang log) — not an MSVC/AO3 issue.
