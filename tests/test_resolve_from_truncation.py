#!/usr/bin/env python3
"""Test actual resolve_from and parent_of with directory seams."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('FSUTIL_SOURCE', repo / 'game/fsutil.c')).read_text()
start = source.index('void parent_of(')
end = source.index('\nint walk_find(', start)
with tempfile.TemporaryDirectory(prefix='resolve-from.') as tmp:
    folder = pathlib.Path(tmp)
    (folder / 'resolve_from_bodies.inc').write_text(source[start:end])
    exe = folder / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(folder), str(repo / 'tests/test_resolve_from_truncation.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
