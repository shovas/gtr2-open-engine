#!/usr/bin/env python3
"""Exercise real KV reader and head-physics reference setup."""
import os
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent

def extract(text, marker):
    start = text.index(marker)
    brace = text.index('{', start)
    depth, quote, escaped, block, line = 0, None, False, False, False
    i = brace
    while i < len(text):
        c = text[i]
        nxt = text[i + 1] if i + 1 < len(text) else ''
        if block:
            if c == '*' and nxt == '/': block = False; i += 1
        elif line:
            if c == '\n': line = False
        elif quote:
            if escaped: escaped = False
            elif c == '\\': escaped = True
            elif c == quote: quote = None
        elif c == '/' and nxt == '*': block = True; i += 1
        elif c == '/' and nxt == '/': line = True; i += 1
        elif c in ('"', "'"): quote = c
        elif c == '{': depth += 1
        elif c == '}':
            depth -= 1
            if not depth: return text[start:i + 1]
        i += 1
    raise ValueError(marker)

phys = (repo/'game/physics_files.c').read_text()
head = pathlib.Path(os.environ.get('PHYS_HEAD_SOURCE',repo/'game/physics_head.c')).read_text()
hdr = (repo/'game/physics_internal.h').read_text()
types = hdr[hdr.index('typedef struct Kv {'):hdr.index('} Kv;')+len('} Kv;')]
types += '\n' + hdr[hdr.index('typedef struct KvParseObservation {'):hdr.index('} KvParseObservation;')+len('} KvParseObservation;')]
functions = [(phys, x) for x in ('void strip_comment(', 'static int parse_tuple(', 'static float kv_apply(', 'static int kv_match(', 'int parse_kv_observed(', 'int parse_kv(', 'int read_kv_observed(', 'int read_kv(', 'const Kv *kv_find(')]
types += '\n#define HEAD_SPRINGS 12\n' + hdr[hdr.index('typedef struct HeadSpring {'):hdr.index('} Head;')+len('} Head;')]
functions += [(head, 'void phys_head_setup(')]
with tempfile.TemporaryDirectory(prefix='headphysics-reference.') as tmp:
    p = pathlib.Path(tmp)
    (p/'types.inc').write_text(types)
    (p/'bodies.inc').write_text('\n'.join(extract(t, m) for t,m in functions))
    exe = p/'test'
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I',str(repo/'game'),'-I',str(p),str(repo/'tests/test_headphysics_reference_bounds.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
