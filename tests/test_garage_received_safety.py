#!/usr/bin/env python3
"""Exercise received-setup production bodies with controlled I/O."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent

def extract(source, anchor):
    start = source.index(anchor)
    brace = source.index('{', start)
    depth = 0
    for i in range(brace, len(source)):
        if source[i] == '{': depth += 1
        elif source[i] == '}':
            depth -= 1
            if not depth: return source[start:i + 1]
    raise ValueError(anchor)

s = pathlib.Path(os.environ.get('GARAGE_SETUP_SOURCE', repo / 'game/garage_setups.c')).read_text()
m = pathlib.Path(os.environ.get('GARAGE_MONITOR_SOURCE', repo / 'game/garage_monitor.c')).read_text()
n = (repo / 'game/net_race.c').read_text()
with tempfile.TemporaryDirectory(prefix='garage-received-') as directory:
    path = pathlib.Path(directory)
    bodies = [extract(m, 'void garage_set_player(')]
    bodies += [extract(s, a) for a in ('static int received_name(' if 'static int received_name(' in s else 'static void received_name(', 'static int received_dir(', 'int garage_received_save(', 'int garage_received_clear(')]
    bodies += [extract(n, 'static void svm_keep(')]
    (path / 'garage_received_bodies.inc').write_text('\n'.join(bodies))
    exe = path / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-DPHYS_HARNESS', '-I' + str(path), str(repo / 'tests/test_garage_received_safety.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
