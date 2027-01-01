#!/usr/bin/env python3
"""Host-only GAL production-body lifecycle with synthetic stat and storage."""
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
s = (repo / 'game/garage_setups.c').read_text()
g = (repo / 'game/garage.c').read_text()

def extract(src, anchor):
    start = src.index(anchor)
    brace = src.index('{', start)
    depth = 0
    for i in range(brace, len(src)):
        if src[i] == '{': depth += 1
        elif src[i] == '}':
            depth -= 1
            if not depth: return src[start:i + 1]
    raise ValueError(anchor)

find = extract(s, 'int gal_find(')
fixed = extract(s, 'int garage_fixed_setup(')
# Hypothetical oracle: only the injected transient class is retained. This is
# not an implementation of a real OS error classifier.
def candidate(body, old, new):
    return body.replace(old, new, 1).replace('gal_forget(gone);',
        'if (scenario != TRANSIENT) gal_forget(gone);')

parts = [extract(g, 'int file_exists('), extract(s, 'static void gal_write(void) {'),
         extract(s, 'void garage_gal_save('), extract(s, 'void gal_forget('),
         extract(s, 'static int gal_fits('), find, fixed,
         candidate(find, 'int gal_find(', 'int candidate_find('),
         candidate(fixed, 'int garage_fixed_setup(', 'int candidate_fixed('),
         extract(s, 'int garage_drop_delete(').replace('remove(path)', 'fake_remove(path)')]
with tempfile.TemporaryDirectory(prefix='gal-stat-model.') as d:
    p = pathlib.Path(d)
    (p / 'gal_bodies.inc').write_text('\n'.join(parts))
    exe = p / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-Wall', '-Wextra', '-I' + str(p),
                    str(repo / 'tests/test_gal_ambiguous_stat_model.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
