#!/usr/bin/env python3
"""Exercise the production garage button and picked-path bodies with fake I/O."""
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent

def extract(path, anchor):
    source = (repo / path).read_text()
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

with tempfile.TemporaryDirectory(prefix='garage-delete-') as directory:
    path = pathlib.Path(directory)
    (path / 'garage_delete_bodies.inc').write_text(
        extract('game/garage_setups.c', 'int picked_path(') + '\n' +
        extract('game/garage_monitor.c', 'int garage_button('))
    exe = path / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(path),
                    str(repo / 'tests/test_garage_delete_failure.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
