#!/usr/bin/env python3
"""Run production find_ci against deterministic cache and directory seams."""
import os
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('FSUTIL_SOURCE', repo / 'game/fsutil.c')).read_text()
start = source.index('int find_ci(')
end = source.index('\nvoid parent_of(', start)
with tempfile.TemporaryDirectory(prefix='find-ci-fit.') as tmp:
    folder = pathlib.Path(tmp)
    (folder / 'find_ci_body.inc').write_text(source[start:end])
    exe = folder / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(folder),
                    str(repo / 'tests/test_find_ci_exact_fit.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
