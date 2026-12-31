#!/usr/bin/env python3
"""Exercise the production telemetry opener with fake filesystem calls."""
import os
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('AI_WALK_SOURCE', repo / 'game/ai_walk.c')).read_text()
a = source.index('static void telem_put(')
b = source.index('\nvoid telem_row(', a)
with tempfile.TemporaryDirectory(prefix='ai-telem-slots.') as tmp:
    folder = pathlib.Path(tmp)
    (folder / 'telem_open.inc').write_text(source[a:b])
    exe = folder / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(folder), '-I' + str(repo / 'game'), str(repo / 'tests/test_ai_telemetry_slots.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
