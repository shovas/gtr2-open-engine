#!/usr/bin/env python3
"""Exercise production garage scan and deletion against fake directory entries."""
import os
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('GARAGE_SOURCE', repo / 'game/garage_setups.c')).read_text()
def extract(anchor):
    start = source.index(anchor)
    brace = source.index('{', start)
    depth = 0
    for i in range(brace, len(source)):
        if source[i] == '{': depth += 1
        elif source[i] == '}':
            depth -= 1
            if depth == 0: return source[start:i + 1]
    raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='garage-filename-fit.') as tmp:
    folder = pathlib.Path(tmp)
    (folder / 'garage_filename_bodies.inc').write_text('\n'.join(extract(a) for a in ('void files_scan(', 'int picked_path(', 'int garage_drop_delete(')))
    exe = folder / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(folder), str(repo / 'tests/test_garage_filename_fit.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
