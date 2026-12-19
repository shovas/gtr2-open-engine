#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "glslang/Include/glslang_c_interface.h"

typedef glslang_shader_t* (*p_create)(const glslang_input_t*);
typedef void (*p_delete_shader)(glslang_shader_t*);
typedef int (*p_preprocess)(glslang_shader_t*, const glslang_input_t*);
typedef int (*p_parse)(glslang_shader_t*, const glslang_input_t*);
typedef const char* (*p_shader_log)(glslang_shader_t*);
typedef glslang_program_t* (*p_prog_create)(void);
typedef void (*p_prog_delete)(glslang_program_t*);
typedef void (*p_add_shader)(glslang_program_t*, glslang_shader_t*);
typedef int (*p_link)(glslang_program_t*, glslang_messages_t);
typedef const char* (*p_prog_log)(glslang_program_t*);
typedef void (*p_gen_spv)(glslang_program_t*, glslang_stage_t, glslang_spv_options_t*);
typedef size_t (*p_spv_size)(glslang_program_t*);
typedef void (*p_spv_get)(glslang_program_t*, unsigned int*);
typedef int (*p_init)(void);
typedef void (*p_set_entry)(glslang_shader_t*, const char*);
typedef void (*p_set_src_entry)(glslang_shader_t*, const char*);

static void fill_res(glslang_resource_t *r) {
    memset(r,0,sizeof(*r));
    r->max_lights=32; r->max_clip_planes=6; r->max_texture_units=32; r->max_texture_coords=32;
    r->max_vertex_attribs=64; r->max_vertex_uniform_components=4096; r->max_varying_floats=64;
    r->max_vertex_texture_image_units=32; r->max_combined_texture_image_units=80;
    r->max_texture_image_units=32; r->max_fragment_uniform_components=4096;
    r->max_draw_buffers=32; r->max_vertex_uniform_vectors=128; r->max_varying_vectors=8;
    r->max_fragment_uniform_vectors=16; r->max_vertex_output_vectors=16; r->max_fragment_input_vectors=15;
    r->min_program_texel_offset=-8; r->max_program_texel_offset=7;
    r->max_clip_distances=8; r->max_compute_work_group_count_x=65535; r->max_compute_work_group_count_y=65535; r->max_compute_work_group_count_z=65535;
    r->max_compute_work_group_size_x=1024; r->max_compute_work_group_size_y=1024; r->max_compute_work_group_size_z=64;
    r->max_compute_uniform_components=1024; r->max_compute_texture_image_units=16;
    r->max_compute_image_uniforms=8; r->max_compute_atomic_counters=8; r->max_compute_atomic_counter_buffers=1;
    r->max_varying_components=60; r->max_vertex_output_components=64; r->max_geometry_input_components=64;
    r->max_geometry_output_components=128; r->max_fragment_input_components=128;
    r->max_image_units=8; r->max_combined_image_units_and_fragment_outputs=8; r->max_combined_shader_output_resources=8;
    r->max_geometry_texture_image_units=16; r->max_geometry_output_vertices=256; r->max_geometry_total_output_components=1024;
    r->max_geometry_uniform_components=1024; r->max_geometry_varying_components=64;
    r->max_tess_control_input_components=128; r->max_tess_control_output_components=128; r->max_tess_control_texture_image_units=16;
    r->max_tess_control_uniform_components=1024; r->max_tess_control_total_output_components=4096;
    r->max_tess_evaluation_input_components=128; r->max_tess_evaluation_output_components=128; r->max_tess_evaluation_texture_image_units=16;
    r->max_tess_evaluation_uniform_components=1024; r->max_tess_patch_components=120; r->max_patch_vertices=32;
    r->max_tess_gen_level=64; r->max_viewports=16; r->max_fragment_atomic_counters=8;
    r->max_combined_atomic_counters=8; r->max_atomic_counter_bindings=1;
    r->max_fragment_atomic_counter_buffers=1; r->max_combined_atomic_counter_buffers=1; r->max_atomic_counter_buffer_size=16384;
    r->max_transform_feedback_buffers=4; r->max_transform_feedback_interleaved_components=64;
    r->max_cull_distances=8; r->max_combined_clip_and_cull_distances=8; r->max_samples=4;
    r->limits.non_inductive_for_loops=1; r->limits.while_loops=1; r->limits.do_while_loops=1;
    r->limits.general_uniform_indexing=1; r->limits.general_attribute_matrix_vector_indexing=1;
    r->limits.general_varying_indexing=1; r->limits.general_sampler_indexing=1;
    r->limits.general_variable_indexing=1; r->limits.general_constant_matrix_vector_indexing=1;
}

static int compile_one(HMODULE m, glslang_resource_t *res, const char *name, const char *src, glslang_stage_t stage, const char *entry) {
    p_create fn_create=(p_create)GetProcAddress(m,"glslang_shader_create");
    p_delete_shader fn_delsh=(p_delete_shader)GetProcAddress(m,"glslang_shader_delete");
    p_preprocess fn_pre=(p_preprocess)GetProcAddress(m,"glslang_shader_preprocess");
    p_parse fn_parse=(p_parse)GetProcAddress(m,"glslang_shader_parse");
    p_shader_log fn_slog=(p_shader_log)GetProcAddress(m,"glslang_shader_get_info_log");
    p_prog_create fn_pcreate=(p_prog_create)GetProcAddress(m,"glslang_program_create");
    p_prog_delete fn_pdel=(p_prog_delete)GetProcAddress(m,"glslang_program_delete");
    p_add_shader fn_add=(p_add_shader)GetProcAddress(m,"glslang_program_add_shader");
    p_link fn_link=(p_link)GetProcAddress(m,"glslang_program_link");
    p_prog_log fn_plog=(p_prog_log)GetProcAddress(m,"glslang_program_get_info_log");
    p_gen_spv fn_gen=(p_gen_spv)GetProcAddress(m,"glslang_program_SPIRV_generate_with_options");
    p_spv_size fn_sz=(p_spv_size)GetProcAddress(m,"glslang_program_SPIRV_get_size");
    p_spv_get fn_get=(p_spv_get)GetProcAddress(m,"glslang_program_SPIRV_get");
    p_set_entry fn_set_entry=(p_set_entry)GetProcAddress(m,"glslang_shader_set_entry_point");
    p_set_src_entry fn_set_src=(p_set_src_entry)GetProcAddress(m,"glslang_shader_set_source_entry_point");
    glslang_input_t in; glslang_shader_t *sh; glslang_program_t *prog; glslang_spv_options_t opt;
    int messages, pr, pa, lk; size_t words; const char *sl; unsigned int *buf;
    memset(&in,0,sizeof(in));
    in.language = GLSLANG_SOURCE_HLSL;
    in.stage = stage;
    in.client = GLSLANG_CLIENT_VULKAN;
    in.client_version = GLSLANG_TARGET_VULKAN_1_3;
    in.target_language = GLSLANG_TARGET_SPV;
    in.target_language_version = GLSLANG_TARGET_SPV_1_6;
    in.code = src;
    in.default_version = 100;
    in.default_profile = GLSLANG_NO_PROFILE;
    messages = GLSLANG_MSG_SPV_RULES_BIT | GLSLANG_MSG_VULKAN_RULES_BIT;
    messages |= GLSLANG_MSG_READ_HLSL_BIT | GLSLANG_MSG_HLSL_DX9_COMPATIBLE_BIT | GLSLANG_MSG_HLSL_LEGALIZATION_BIT;
    in.messages = (glslang_messages_t)messages;
    in.resource = res;
    sh = fn_create(&in);
    if(!sh){ printf("%s: create failed\n", name); return 1; }
    if(fn_set_entry) fn_set_entry(sh,"main");
    if(fn_set_src) fn_set_src(sh,entry);
    pr = fn_pre(sh,&in);
    pa = fn_parse(sh,&in);
    sl = fn_slog?fn_slog(sh):"";
    if(!pr || !pa){
        printf("%s: preprocess=%d parse=%d log=%s\n", name, pr, pa, sl?sl:"(null)");
        fn_delsh(sh); return 2;
    }
    prog = fn_pcreate(); fn_add(prog,sh);
    lk = fn_link(prog, (glslang_messages_t)messages);
    if(!lk){ sl = fn_plog?fn_plog(prog):""; printf("%s: link failed log=%s\n", name, sl?sl:"(null)"); fn_pdel(prog); fn_delsh(sh); return 3; }
    memset(&opt,0,sizeof(opt)); opt.disable_optimizer = 1;
    fn_gen(prog, stage, &opt);
    words = fn_sz(prog);
    printf("%s: ok spv_words=%lu\n", name, (unsigned long)words);
    if(words>0 && words<100000){ buf=(unsigned int*)malloc(words*4); if(buf){ fn_get(prog,buf); printf("%s: magic=0x%08x\n", name, buf[0]); free(buf);} }
    fn_pdel(prog); fn_delsh(sh);
    return 0;
}

int ao3_probe_run(const char *dll) {
    HMODULE m; glslang_resource_t res; p_init fn_init;
    const char *ps, *vs;
    m = LoadLibraryA(dll);
    printf("dll=%s handle=%p err=%lu\n", dll, (void*)m, m?0ul:(unsigned long)GetLastError());
    if(!m) return 2;
    fn_init=(p_init)GetProcAddress(m,"glslang_initialize_process");
    if(fn_init) fn_init();
    fill_res(&res);
    ps = "sampler2D DiffuseMap : register(s0);\n"
         "struct PS_IN { float2 uv : TEXCOORD0; float4 color : COLOR0; };\n"
         "float4 PS_Main(PS_IN i) : SV_Target { float4 c = tex2D(DiffuseMap, i.uv) * i.color; return c; }\n";
    vs = "float4x4 WorldViewProj : register(c0);\n"
         "struct VS_IN { float3 pos : POSITION; float2 uv : TEXCOORD0; float4 color : COLOR0; };\n"
         "struct VS_OUT { float4 pos : POSITION; float2 uv : TEXCOORD0; float4 color : COLOR0; };\n"
         "VS_OUT VS_Main(VS_IN i){ VS_OUT o; o.pos = mul(float4(i.pos,1), WorldViewProj); o.uv=i.uv; o.color=i.color; return o; }\n";
    compile_one(m,&res,"ps_dx9",ps,GLSLANG_STAGE_FRAGMENT,"PS_Main");
    compile_one(m,&res,"vs_dx9",vs,GLSLANG_STAGE_VERTEX,"VS_Main");
    printf("done\n");
    return 0;
}
