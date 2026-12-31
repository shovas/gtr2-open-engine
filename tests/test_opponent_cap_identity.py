#!/usr/bin/env python3
"""Exercise production GDB parser, cap snapshot and draw with fake content I/O."""
import os
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('FIELD_SOURCE', repo / 'game/apps_field.c')).read_text()
a = source.index('static int draw_caps(')
b = source.index('\n/* The lookups', a)
c = source.index('int draw_from_pool(')
d = source.index('\nstatic int g_no_player;', c)
with tempfile.TemporaryDirectory(prefix='opponent-caps.') as tmp:
    folder = pathlib.Path(tmp)
    (folder / 'cap_bodies.inc').write_text(source[a:b] + '\n' + source[c:d])
    exe = folder / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-ffunction-sections', '-fdata-sections', '-I' + str(folder), '-I' + str(repo / 'game'), str(repo / 'tests/test_opponent_cap_identity.c'), str(repo / 'game/season.c'), str(repo / 'game/opponents.c'), str(repo / 'game/common.c'), '-Wl,--gc-sections', '-lm', '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
