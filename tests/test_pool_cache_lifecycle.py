#!/usr/bin/env python3
"""Exercise the unmodified pool_make body with explicit host-only seams."""
import pathlib, subprocess, sys, tempfile
root = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(root / 'tools'))
from veh_guard_census import extract
source = (root / 'game/apps_field.c').read_text()
with tempfile.TemporaryDirectory(prefix='pool-cache-lifecycle.') as tmp:
    p = pathlib.Path(tmp)
    (p / 'pool.inc').write_text(extract(source, 'void pool_make('))
    exe = p / 'test'
    subprocess.run(['cc', '-std=c99', '-Wall', '-Wextra', '-Werror', '-I'+str(p), str(root/'tests/test_pool_cache_lifecycle.c'), '-o', str(exe)], check=True, timeout=20)
    subprocess.run([str(exe)], check=True, timeout=10)
