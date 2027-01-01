#!/usr/bin/env python3
"""Model actual season lookups with controlled same-path in-memory content."""
import argparse
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser()
parser.add_argument('--baseline', help='optional revision with historical season source')
args = parser.parse_args()
source = (subprocess.check_output(['git', 'show', f'{args.baseline}:game/season.c'], text=True)
          if args.baseline else (repo / 'game/season.c').read_text())
with tempfile.TemporaryDirectory(prefix='season-cache-model.') as tmp:
    path = pathlib.Path(tmp)
    (path / 'season_under_test.c').write_text(source)
    exe = path / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-ffunction-sections', '-fdata-sections',
                    '-I', str(path), '-I', str(repo / 'game'),
                    str(repo / 'tests/test_season_same_path_cache_model.c'),
                    str(repo / 'game/common.c'), '-Wl,--gc-sections', '-lm', '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
