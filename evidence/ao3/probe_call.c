#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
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
typedef void (*p_ver)(glslang_version_t*);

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
    r->max_image_samples=0; r->max_vertex_image_uniforms=0; r->max_tess_control_image_uniforms=0; r->max_tess_evaluation_image_uniforms=0;
    r->max_geometry_image_uniforms=0; r->max_fragment_image_uniforms=8; r->max_combined_image_uniforms=8;
    r->max_geometry_texture_image_units=16; r->max_geometry_output_vertices=256; r->max_geometry_total_output_components=1024;
    r->max_geometry_uniform_components=1024; r->max_geometry_varying_components=64;
    r->max_tess_control_input_components=128; r->max_tess_control_output_components=128; r->max_tess_control_texture_image_units=16;
    r->max_tess_control_uniform_components=1024; r->max_tess_control_total_output_components=4096;
    r->max_tess_evaluation_input_components=128; r->max_tess_evaluation_output_components=128; r->max_tess_evaluation_texture_image_units=16;
    r->max_tess_evaluation_uniform_components=1024; r->max_tess_patch_components=120; r->max_patch_vertices=32;
    r->max_tess_gen_level=64; r->max_viewports=16; r->max_vertex_atomic_counters=0; r->max_tess_control_atomic_counters=0;
    r->max_tess_evaluation_atomic_counters=0; r->max_geometry_atomic_counters=0; r->max_fragment_atomic_counters=8;
    r->max_combined_atomic_counters=8; r->max_atomic_counter_bindings=1; r->max_vertex_atomic_counter_buffers=0;
    r->max_tess_control_atomic_counter_buffers=0; r->max_tess_evaluation_atomic_counter_buffers=0; r->max_geometry_atomic_counter_buffers=0;
    r->max_fragment_atomic_counter_buffers=1; r->max_combined_atomic_counter_buffers=1; r->max_atomic_counter_buffer_size=16384;
    r->max_transform_feedback_buffers=4; r->max_transform_feedback_interleaved_components=64;
    r->max_cull_distances=8; r->max_combined_clip_and_cull_distances=8; r->max_samples=4;
    r->limits.non_inductive_for_loops=1; r->limits.while_loops=1; r->limits.do_while_loops=1;
    r->limits.general_uniform_indexing=1; r->limits.general_attribute_matrix_vector_indexing=1;
    r->limits.general_varying_indexing=1; r->limits.general_sampler_indexing=1;
    r->limits.general_variable_indexing=1; r->limits.general_constant_matrix_vector_indexing=1;
}

/* returns 0 on success, prints diagnostics */
#include <stddef.h>
static void print_layout(void) {
    printf("sizeof(glslang_input_t)=%lu\n", (unsigned long)sizeof(glslang_input_t));
    printf("sizeof(glslang_resource_t)=%lu\n", (unsigned long)sizeof(glslang_resource_t));
    printf("sizeof(glslang_spv_options_t)=%lu\n", (unsigned long)sizeof(glslang_spv_options_t));
    printf("sizeof(glslang_version_t)=%lu\n", (unsigned long)sizeof(glslang_version_t));
    printf("offsetof(input,language)=%lu\n", (unsigned long)offsetof(glslang_input_t,language));
    printf("offsetof(input,stage)=%lu\n", (unsigned long)offsetof(glslang_input_t,stage));
    printf("offsetof(input,client)=%lu\n", (unsigned long)offsetof(glslang_input_t,client));
    printf("offsetof(input,client_version)=%lu\n", (unsigned long)offsetof(glslang_input_t,client_version));
    printf("offsetof(input,target_language)=%lu\n", (unsigned long)offsetof(glslang_input_t,target_language));
    printf("offsetof(input,target_language_version)=%lu\n", (unsigned long)offsetof(glslang_input_t,target_language_version));
    printf("offsetof(input,code)=%lu\n", (unsigned long)offsetof(glslang_input_t,code));
    printf("offsetof(input,default_version)=%lu\n", (unsigned long)offsetof(glslang_input_t,default_version));
    printf("offsetof(input,default_profile)=%lu\n", (unsigned long)offsetof(glslang_input_t,default_profile));
    printf("offsetof(input,messages)=%lu\n", (unsigned long)offsetof(glslang_input_t,messages));
    printf("offsetof(input,resource)=%lu\n", (unsigned long)offsetof(glslang_input_t,resource));
    printf("offsetof(res,max_lights)=%lu\n", (unsigned long)offsetof(glslang_resource_t,max_lights));
    printf("offsetof(res,max_clip_planes)=%lu\n", (unsigned long)offsetof(glslang_resource_t,max_clip_planes));
    printf("offsetof(res,limits)=%lu\n", (unsigned long)offsetof(glslang_resource_t,limits));
}
int ao3_probe_run(const char *dll) {
    HMODULE m;
    p_init fn_init; p_ver fn_ver; p_create fn_create; p_delete_shader fn_delsh;
    p_preprocess fn_pre; p_parse fn_parse; p_shader_log fn_slog;
    p_prog_create fn_pcreate; p_prog_delete fn_pdel; p_add_shader fn_add; p_link fn_link;
    p_prog_log fn_plog; p_gen_spv fn_gen; p_spv_size fn_sz; p_spv_get fn_get;
    glslang_version_t ver; glslang_resource_t res; glslang_input_t in;
    glslang_shader_t *sh; glslang_program_t *prog; glslang_spv_options_t opt;
    const char *src; const char *sl; int pr; int pa; int lk; size_t words; unsigned int *buf;

    print_layout();
    m = LoadLibraryA(dll);
    printf("dll=%s handle=%p err=%lu\n", dll, (void*)m, m?0ul:(unsigned long)GetLastError());
    if (!m) return 2;
    fn_init = (p_init)GetProcAddress(m, "glslang_initialize_process");
    fn_ver = (p_ver)GetProcAddress(m, "glslang_get_version");
    fn_create = (p_create)GetProcAddress(m, "glslang_shader_create");
    fn_delsh = (p_delete_shader)GetProcAddress(m, "glslang_shader_delete");
    fn_pre = (p_preprocess)GetProcAddress(m, "glslang_shader_preprocess");
    fn_parse = (p_parse)GetProcAddress(m, "glslang_shader_parse");
    fn_slog = (p_shader_log)GetProcAddress(m, "glslang_shader_get_info_log");
    fn_pcreate = (p_prog_create)GetProcAddress(m, "glslang_program_create");
    fn_pdel = (p_prog_delete)GetProcAddress(m, "glslang_program_delete");
    fn_add = (p_add_shader)GetProcAddress(m, "glslang_program_add_shader");
    fn_link = (p_link)GetProcAddress(m, "glslang_program_link");
    fn_plog = (p_prog_log)GetProcAddress(m, "glslang_program_get_info_log");
    fn_gen = (p_gen_spv)GetProcAddress(m, "glslang_program_SPIRV_generate_with_options");
    fn_sz = (p_spv_size)GetProcAddress(m, "glslang_program_SPIRV_get_size");
    fn_get = (p_spv_get)GetProcAddress(m, "glslang_program_SPIRV_get");
    printf("procs: init=%p ver=%p create=%p pre=%p parse=%p gen=%p size=%p get=%p\n",
        (void*)fn_init,(void*)fn_ver,(void*)fn_create,(void*)fn_pre,(void*)fn_parse,(void*)fn_gen,(void*)fn_sz,(void*)fn_get);
    if (!fn_init||!fn_ver||!fn_create||!fn_pre||!fn_parse||!fn_pcreate||!fn_add||!fn_link||!fn_gen||!fn_sz||!fn_get) { printf("missing proc\n"); return 3; }
    fn_init();
    memset(&ver,0,sizeof(ver)); fn_ver(&ver);
    printf("version=%d.%d.%d flavor=%s\n", ver.major, ver.minor, ver.patch, ver.flavor?ver.flavor:"(null)");
    fill_res(&res);
    src = "#version 460\nvoid main(){gl_Position=vec4(0.0,0.0,0.0,1.0);}\n";
    memset(&in,0,sizeof(in));
    in.language = GLSLANG_SOURCE_GLSL;
    in.stage = GLSLANG_STAGE_VERTEX;
    in.client = GLSLANG_CLIENT_VULKAN;
    in.client_version = GLSLANG_TARGET_VULKAN_1_3;
    in.target_language = GLSLANG_TARGET_SPV;
    in.target_language_version = GLSLANG_TARGET_SPV_1_6;
    in.code = src;
    in.default_version = 460;
    in.default_profile = GLSLANG_NO_PROFILE;
    in.messages = GLSLANG_MSG_DEFAULT_BIT;
    in.resource = &res;
    sh = fn_create(&in);
    printf("shader=%p\n",(void*)sh);
    if (!sh) return 4;
    pr = fn_pre(sh,&in);
    sl = fn_slog?fn_slog(sh):"(no slog)";
    printf("preprocess=%d log=%s\n", pr, sl?sl:"(null)");
    pa = fn_parse(sh,&in);
    sl = fn_slog?fn_slog(sh):"(no slog)";
    printf("parse=%d log=%s\n", pa, sl?sl:"(null)");
    prog = fn_pcreate();
    fn_add(prog,sh);
    lk = fn_link(prog, GLSLANG_MSG_DEFAULT_BIT);
    printf("link=%d log=%s\n", lk, fn_plog?fn_plog(prog):"(null)");
    memset(&opt,0,sizeof(opt));
    opt.disable_optimizer = 1;
    fn_gen(prog, GLSLANG_STAGE_VERTEX, &opt);
    words = fn_sz(prog);
    printf("spv_words=%lu\n", (unsigned long)words);
    if (words > 0 && words < 100000) {
        buf = (unsigned int*)malloc(words*4);
        if (buf) { fn_get(prog, buf); printf("spv_magic=0x%08x\n", buf[0]); free(buf); }
    }
    fn_pdel(prog); fn_delsh(sh);
    printf("done\n");
    return 0;
}
