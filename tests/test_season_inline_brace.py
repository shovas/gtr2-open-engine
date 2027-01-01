#!/usr/bin/env python3
"""Compile the production season parser and public lookups with fake input files."""
import argparse
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser()
parser.add_argument('--baseline', help='optional pre-fix git revision')
args = parser.parse_args()
source = (subprocess.check_output(['git', 'show', f'{args.baseline}:game/season.c'], text=True)
          if args.baseline else (repo / 'game/season.c').read_text())
with tempfile.TemporaryDirectory(prefix='season-inline-brace.') as tmp:
    path = pathlib.Path(tmp)
    (path / 'season_under_test.c').write_text(source)
    command = ['cc', '-std=c99', '-O0', '-ffunction-sections', '-fdata-sections',
               '-I', str(path), '-I', str(repo / 'game')]
    if args.baseline:
        command.append('-DBRACE_BASELINE')
    command += [str(repo / 'tests/test_season_inline_brace.c'), str(repo / 'game/common.c'),
                '-Wl,--gc-sections', '-lm', '-o', str(path / 'test')]
    subprocess.run(command, check=True)
    subprocess.run([str(path / 'test')], check=True)
