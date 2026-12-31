#!/usr/bin/env python3
"""Exercise production controller migration and later save barriers with fake I/O."""
import pathlib
import os
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('CONTROLS_SOURCE', repo / 'game/controls.c')).read_text()

def extract(anchor):
    start = source.index(anchor)
    brace = source.index('{', start)
    depth = 0
    for i in range(brace, len(source)):
        if source[i] == '{':
            depth += 1
        elif source[i] == '}':
            depth -= 1
            if not depth:
                return source[start:i + 1]
    raise ValueError(anchor)

with tempfile.TemporaryDirectory(prefix='controller-migration.') as tmp:
    directory = pathlib.Path(tmp)
    names = ('static void slots_save(', 'static void game_missing_file(',
             'static void game_load(', 'static int ctrl_keys_hook(', 'void controls_save(')
    # Skip the forward declaration of game_load.
    bodies = []
    for name in names:
        if name == 'static void game_load(':
            start = source.index('static void game_load(const char *player) {')
            tail, source = source, source[start:]
            bodies.append(extract(name))
            source = tail
        else:
            bodies.append(extract(name))
    (directory / 'controller_migration_bodies.inc').write_text('\n'.join(bodies))
    exe = directory / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(directory),
                    str(repo / 'tests/test_controller_migration_failure.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
