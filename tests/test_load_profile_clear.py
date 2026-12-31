#!/usr/bin/env python3
"""Compile the exact app transition against production profile.c and host seams."""
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
source = (repo / 'game/apps.c').read_text()
start = source.index('void load_profile(const char *name) {')
end = source.index('\n}\n', start) + 3
body = source[start:end]
with tempfile.TemporaryDirectory(prefix='load-profile-clear.') as tmp:
    root = pathlib.Path(tmp)
    (root / 'load_profile_body.inc').write_text(body)
    for name in ('alice', 'bob'):
        d = root / 'UserData' / name
        d.mkdir(parents=True)
        (d / (name + '.plr')).write_text('[ DRIVER ]\nValue="fixture"\n')
    binary = root / 'test'
    cmd = ['cc', '-std=c99', '-O0', '-ffunction-sections', '-fdata-sections',
           '-I'+str(repo/'game'), '-I'+str(root),
           str(repo/'tests/test_load_profile_clear.c'), str(repo/'game/profile.c'),
           str(repo/'game/common.c'), str(repo/'tests/opponent_filter_file_shim.c'),
           '-Wl,--gc-sections', '-lm', '-o', str(binary)]
    subprocess.run(cmd, check=True)
    subprocess.run([str(binary), str(root)], check=True)
