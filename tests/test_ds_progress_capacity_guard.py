#!/usr/bin/env python3
"""Exercise production progress capacity via the existing synthetic libc stream seam."""
import argparse
import pathlib
import re
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
assert re.search(r'^#define DS_MAX_ENTRIES\s+256\s*$',
                 (repo / 'game/drivingschool.h').read_text(), re.MULTILINE), 'fixture capacity drift'
parser = argparse.ArgumentParser()
parser.add_argument('--baseline', help='optional git revision containing the pre-fix source')
args = parser.parse_args()
source = (subprocess.check_output(['git', 'show', f'{args.baseline}:game/drivingschool.c'], text=True)
          if args.baseline else (repo / 'game/drivingschool.c').read_text())
a = source.index('static char *trim_line(')
b = source.index('\nstatic int split_kv(', a)
c = source.index('typedef struct DsProgress {')
d = source.index('\nint ds_best_grade(', c)
with tempfile.TemporaryDirectory(prefix='ds-progress-capacity.') as tmp:
    path = pathlib.Path(tmp)
    (path / 'bodies.inc').write_text(source[a:b] + '\n' + source[c:d])
    exe = path / 'test'
    command = ['cc', '-std=c99', '-O0', '-I', str(path)]
    if args.baseline:
        command += ['-DCAPACITY_BASELINE']
    command += [str(repo / 'tests/test_ds_progress_capacity_guard.c'), '-o', str(exe)]
    subprocess.run(command, check=True)
    subprocess.run([str(exe)], check=True)
