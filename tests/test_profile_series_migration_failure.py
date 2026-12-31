#!/usr/bin/env python3
"""Exercise production profile-series migration with fake profile and storage."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('APPS_SOURCE', repo / 'game/apps.c')).read_text()
source = source[source.index('static void quoted_value(const char *text, const char *key, char *out, size_t cap) {'):]
def extract(anchor):
    start = source.index(anchor)
    brace = source.index('{', start)
    depth = 0
    for i in range(brace, len(source)):
        if source[i] == '{': depth += 1
        elif source[i] == '}':
            depth -= 1
            if not depth: return source[start:i + 1]
    raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='profile-series.') as tmp:
    folder = pathlib.Path(tmp)
    names = ['static void quoted_value(', 'static void profile_series(']
    if 'static int legacy_series_value(' in source: names.insert(1, 'static int legacy_series_value(')
    (folder / 'profile_series_bodies.inc').write_text('\n'.join(extract(n) for n in names))
    exe = folder / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(folder), str(repo / 'tests/test_profile_series_migration_failure.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
