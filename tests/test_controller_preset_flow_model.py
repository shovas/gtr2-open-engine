#!/usr/bin/env python3
"""Synthetic preset-flow model; substitute a valid empty span only in the test."""
import pathlib, subprocess, tempfile
r = pathlib.Path(__file__).resolve().parent.parent
s = (r/'game/controls.c').read_text()
def get(a):
    i=s.index(a); b=s.index('{',i); depth=0
    for j in range(b,len(s)):
        if s[j]=='{': depth+=1
        if s[j]=='}':
            depth-=1
            if depth==0: return s[i:j+1]
    raise ValueError(a)
load=get('static int file_load(')
needle='if (!read_file(g_path, &cur, &ncur)) ncur = 0;'
assert load.count(needle)==1
normalized=load.replace(needle,'if (!read_file(g_path, &cur, &ncur)) { cur = xmalloc(1); cur[0] = 0; ncur = 0; }')
candidate=load.replace('static int file_load(', 'static int candidate_load(',1).replace(needle,'if (!read_file(g_path, &cur, &ncur)) { free(text); return 0; }')
basic=get('void controls_basic(')
candidate_basic=basic.replace('void controls_basic(', 'void candidate_basic(', 1).replace('file_load(', 'candidate_load(')
parts=[s[s.index('static const char *const k_sections[]'):s.index('/* The keys the game writes as whole numbers')], get('static size_t controls_line_key('),get('static int blank_line('),s[s.index('typedef struct AddLine {'):s.index('static void out_put(')],get('static void out_put('),get('static void out_eol_before('),get('static void out_adds('),'#define SECTIONS ((int)(sizeof(k_sections) / sizeof(k_sections[0])))',get('static int section_rank('),get('static void out_new_section('),get('static char *with_additions('),get('static char *merge_over('),normalized,candidate,basic,candidate_basic]
with tempfile.TemporaryDirectory(prefix='preset-flow.') as d:
 p=pathlib.Path(d); (p/'body.inc').write_text('\n'.join(parts)); exe=p/'fixture'
 subprocess.run(['cc','-std=c99','-O0','-Wall','-Wextra','-I'+str(p),'-I'+str(r/'game'),str(r/'tests/test_controller_preset_flow_model.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
