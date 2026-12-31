#!/usr/bin/env python3
"""Run production profile path checks with non-mutating filesystem seams."""
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='profile-path.') as tmp:
    exe = pathlib.Path(tmp) / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-ffunction-sections', '-fdata-sections',
                    '-I' + str(repo / 'game'), str(repo / 'tests/test_profile_path_truncation.c'),
                    str(repo / 'game/profile.c'), str(repo / 'game/common.c'),
                    '-Wl,--gc-sections', '-lm', '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
