#!/usr/bin/env python3
"""Round-trip extracted production school-progress writer/reader in a fake store."""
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
with tempfile.TemporaryDirectory(prefix='ds-progress-equals.') as tmp:
    path = pathlib.Path(tmp)
    (path / 'bodies.inc').write_text(source[a:b] + '\n' + source[c:d])
    exe = path / 'test'
    command = ['cc', '-std=c99', '-O0', '-I', str(path)]
    if args.baseline:
        command.append('-DEQUALS_BASELINE')
    command += [str(repo / 'tests/test_ds_progress_equals_title.c'), '-o', str(exe)]
    subprocess.run(command, check=True)
    subprocess.run([str(exe)], check=True)
