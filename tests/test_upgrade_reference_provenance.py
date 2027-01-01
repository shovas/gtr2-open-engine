#!/usr/bin/env python3
"""Trace production catalogue and physics upgrade path with controlled dependencies."""
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent

def extract(text, marker):
    start = text.index(marker)
    brace = text.index('{', start)
    depth = 0
    quote = None
    escape = False
    for i in range(brace, len(text)):
        c = text[i]
        if quote:
            if escape: escape = False
            elif c == '\\': escape = True
            elif c == quote: quote = None
        elif c in ('"', "'"): quote = c
        elif c == '{': depth += 1
        elif c == '}':
            depth -= 1
            if not depth: return text[start:i + 1]
    raise ValueError(marker)

content = (repo / 'game/content.c').read_text()
physics = (repo / 'game/physics_files.c').read_text()
loader = (repo / 'game/physics_load.c').read_text()
fsutil = (repo / 'game/fsutil.c').read_text()
apps = (repo / 'game/apps.c').read_text()
header = (repo / 'game/physics_internal.h').read_text()
keys = content[content.index('static const char *const k_vehicle_keys[]'):content.index('typedef char content_keys_fit')]
kv = header[header.index('typedef struct Kv {'):header.index('} Kv;') + len('} Kv;')]
kv += '\n' + header[header.index('typedef struct KvParseObservation {'):header.index('} KvParseObservation;') + len('} KvParseObservation;')]
functions = [(content, x) for x in ('static void read_keys(', 'const char *content_field(', 'static void add_vehicle(')]
functions += [(physics, x) for x in ('void strip_comment(', 'static int parse_tuple(', 'static float kv_apply(', 'static int kv_match(', 'int parse_kv_observed(', 'int parse_kv(', 'const Kv *kv_find(')]
functions += [(fsutil, x) for x in ('void parent_of(', 'int veh_ref_find(')]
functions += [(apps, 'void refresh_upgrades('), (loader, 'static void veh_levels_of(')]
with tempfile.TemporaryDirectory(prefix='upgrade-reference-provenance.') as tmp:
    p = pathlib.Path(tmp)
    (p / 'types.inc').write_text(keys + '\n' + kv + '\n')
    (p / 'bodies.inc').write_text('\n'.join(extract(t, m) for t, m in functions))
    common = ['cc', '-std=c99', '-O0', '-ffunction-sections', '-fdata-sections', '-I', str(repo/'game')]
    for name, macro in [('upfile', 'upfile_load=underlying_upfile_load'), ('career', 'upgrades_load=underlying_upgrades_load')]:
        subprocess.run(common + ['-D' + macro, '-c', str(repo / ('game/' + name + '.c')), '-o', str(p / (name + '.o'))], check=True)
    exe = p/'test'
    subprocess.run(common + ['-I', str(p), str(repo/'tests/test_upgrade_reference_provenance.c'), str(repo/'game/common.c'), str(p/'upfile.o'), str(p/'career.o'), '-Wl,--gc-sections', '-lm', '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
