#!/usr/bin/env python3
"""Exercise the production vehicle-reference resolver with fake filesystem calls."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('FSUTIL_SOURCE', repo / 'game/fsutil.c')).read_text()
a = source.index('int veh_ref_find(')
b = source.index('\nint dir_list(', a)
with tempfile.TemporaryDirectory(prefix='veh-ref-bounds.') as tmp:
    folder = pathlib.Path(tmp)
    (folder / 'veh_ref_body.inc').write_text(source[a:b])
    exe = folder / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(folder), '-I' + str(repo / 'game'), str(repo / 'tests/test_veh_reference_name_bounds.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
