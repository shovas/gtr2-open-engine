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
