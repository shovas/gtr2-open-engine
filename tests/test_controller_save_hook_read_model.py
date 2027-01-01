#!/usr/bin/env python3
"""Controlled production-body settings save / controller writer seam."""
import pathlib, subprocess, tempfile
r = pathlib.Path(__file__).resolve().parent.parent
c = (r/'game/controls.c').read_text()
s = (r/'game/settings.c').read_text()
def get(src, anchor):
    i = src.index(anchor); b = src.index('{', i); d = 0
    for j in range(b, len(src)):
        if src[j] == '{': d += 1
        elif src[j] == '}':
            d -= 1
            if not d: return src[i:j+1]
    raise ValueError(anchor)
# Pin Card99dd's historical writer; shared helper bodies remain from the tree.
writer = (r/'tests/fixtures/controller_write_ctrl_file_99dd_baseline.inc').read_text()
needle = 'if (fresh || !read_file(path, &text, &size)) size = 0;'
assert writer.count(needle) == 1
candidate = writer.replace('static int write_ctrl_file(', 'static int guarded_write_ctrl_file(', 1).replace(needle, 'if (fresh) size = 0; else if (!read_file(path, &text, &size)) return 0;')
hook = get(c, 'static int ctrl_keys_hook(')
guarded_hook = hook.replace('static int ctrl_keys_hook(', 'static int guarded_ctrl_keys_hook(', 1).replace('write_ctrl_file(', 'guarded_write_ctrl_file(')
settings_parts = [s[s.index('typedef struct Value {'):s.index('static const char k_aid4')], s[s.rindex('static const struct {',0,s.index('} k_season[SEASON_KEYS]')):s.index('};',s.index('} k_season[SEASON_KEYS]'))+2], *[get(s,a) for a in ('static int season_index(', 'static void number_text(', 'static int controller_key(', 'static int ctrl_value(', 'static int plr_key(', 'static const char *text_section(', 'int settings_controller_next(', 'void settings_save(')]]
controls_parts = [c[c.index('typedef struct Binding {'):c.index('_Static_assert(CTL_COUNT')],c[c.index('static const char *const k_sections[]'):c.index('/* The keys the game writes as whole numbers')], *[get(c,a) for a in ('static int key_is_int(', 'static void format_value(', 'static size_t controls_line_key(', 'static int blank_line(')], c[c.index('typedef struct AddLine {'):c.index('static void out_put(')], *[get(c,a) for a in ('static void out_put(', 'static void out_eol_before(', 'static void out_adds(')], '#define SECTIONS ((int)(sizeof(k_sections) / sizeof(k_sections[0])))', *[get(c,a) for a in ('static int section_rank(', 'static void out_new_section(', 'static char *with_additions(', 'static void line_with_value(')], writer, candidate, get(c,'static void slots_save('), hook, guarded_hook]
with tempfile.TemporaryDirectory(prefix='controller-hook.') as d:
    p=pathlib.Path(d)
    (p/'settings_decl.inc').write_text(settings_parts[0])
    (p/'settings_body.inc').write_text('\n'.join(settings_parts[1:]))
    (p/'controls_decl.inc').write_text(controls_parts[0])
    (p/'controls.inc').write_text('\n'.join(controls_parts[1:]))
    exe=p/'test'
    subprocess.run(['cc','-std=c11','-O0','-Wall','-Wextra','-I'+str(p),'-I'+str(r/'game'),str(r/'tests/test_controller_save_hook_read_model.c'),'-lm','-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
