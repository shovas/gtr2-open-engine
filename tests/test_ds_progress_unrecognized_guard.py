#!/usr/bin/env python3
"""Compile extracted school-progress bodies against synthetic stream storage."""
import argparse
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser()
parser.add_argument('--baseline', help='optional pre-fix git revision')
args = parser.parse_args()
source = (subprocess.check_output(['git', 'show', f'{args.baseline}:game/drivingschool.c'], text=True)
          if args.baseline else (repo / 'game/drivingschool.c').read_text())
a = source.index('static char *trim_line(')
b = source.index('\nstatic int split_kv(', a)
c = source.index('typedef struct DsProgress {')
d = source.index('\nint ds_best_grade(', c)
with tempfile.TemporaryDirectory(prefix='ds-progress-unrecognized.') as tmp:
    path = pathlib.Path(tmp)
    (path / 'bodies.inc').write_text(source[a:b] + '\n' + source[c:d])
    exe = path / 'test'
    command = ['cc', '-std=c99', '-O0', '-I', str(path)]
    if args.baseline:
        command.append('-DUNRECOGNIZED_BASELINE')
    command += [str(repo / 'tests/test_ds_progress_unrecognized_guard.c'), '-o', str(exe)]
    subprocess.run(command, check=True)
    subprocess.run([str(exe)], check=True)
