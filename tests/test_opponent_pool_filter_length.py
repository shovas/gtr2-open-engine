#!/usr/bin/env python3
"""Production pool and rFm matcher with bounded synthetic catalogues."""
import os
import pathlib
import subprocess
import tempfile

root = pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='opp-pool.') as tmp:
    exe = pathlib.Path(tmp) / 'test'
    cmd = ['cc', '-std=c99', '-O0', '-ffunction-sections', '-fdata-sections', '-I'+str(root/'game')]
    if 'FIELD_SOURCE' in os.environ:
        cmd.append('-DFIELD_SOURCE="'+os.environ['FIELD_SOURCE']+'"')
    cmd += [str(root/'tests/test_opponent_pool_filter_length.c'), str(root/'game/rfm.c'), str(root/'game/common.c'), '-Wl,--gc-sections', '-lm', '-o', str(exe)]
    subprocess.run(cmd, check=True)
    subprocess.run([str(exe)], check=True)
