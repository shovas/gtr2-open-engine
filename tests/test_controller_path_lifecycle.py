#!/usr/bin/env python3
"""Exercise current controller transition bodies with non-mutating source seams."""
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
source = (repo / 'game/controls.c').read_text()

def extract(anchor):
    start = source.index(anchor)
    opening = source.index('{', start)
    depth = 0
    for index in range(opening, len(source)):
        if source[index] == '{':
            depth += 1
        elif source[index] == '}':
            depth -= 1
            if not depth:
                return source[start:index + 1]
    raise ValueError(anchor)

with tempfile.TemporaryDirectory(prefix='controller-lifecycle.') as tmp:
    folder = pathlib.Path(tmp)
    names = ('static void game_path(', 'static void slots_path(', 'void controls_vita_file(',
             'void controls_load(', 'void controls_set_player(', 'void controls_test_game(')
    (folder / 'controller_lifecycle_bodies.inc').write_text('\n'.join(extract(name) for name in names))
    fs_source = (repo / 'game/fsutil.c').read_text()
    start = fs_source.index('int find_ci(')
    end = fs_source.index('\nvoid parent_of(', start)
    (folder / 'find_ci_body.inc').write_text(fs_source[start:end])
    exe = folder / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(folder),
                    str(repo / 'tests/test_controller_path_lifecycle.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
