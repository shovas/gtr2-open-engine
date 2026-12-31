#!/usr/bin/env python3
"""Compile the exact app transition against production profile.c and host seams."""
import pathlib
import re
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
source = (repo / 'game/apps.c').read_text()
start = source.index('void load_profile(const char *name) {')
end = source.index('\n}\n', start) + 3
body = source[start:end]
capacity = int(re.search(r'char g_player_name\[(\d+)\];', source).group(1))
header = (repo / 'game/apps_internal.h').read_text()
assert int(re.search(r'extern char g_player_name\[(\d+)\];', header).group(1)) == capacity
buttons=(repo/'game/apps_input.c').read_text()
start=buttons.index('static int profile_button(const char *kind) {')
end=buttons.index('\n}\n',start)+3
career_call=next(line for line in source.splitlines() if 'int opened = career_open(&g_career, g_game_root, g_player_name,' in line)
with tempfile.TemporaryDirectory(prefix='load-profile-clear.') as tmp:
    root = pathlib.Path(tmp)
    (root / 'load_profile_body.inc').write_text(body)
    (root / 'career_open_call.inc').write_text(career_call+'\n')
    (root / 'profile_button_body.inc').write_text(buttons[start:end])
    for name in ('alice', 'bob', 'q'*47+'a', 'q'*47+'b'*16):
        d = root / 'UserData' / name
        d.mkdir(parents=True)
        (d / (name + '.plr')).write_text('[ DRIVER ]\nValue="fixture"\n')
    binary = root / 'test'
    cmd = ['cc', '-std=c99', '-O0', '-ffunction-sections', '-fdata-sections',
           '-I'+str(repo/'game'), '-I'+str(root), '-DTEST_PLAYER_CAP='+str(capacity),
           str(repo/'tests/test_load_profile_clear.c'), str(repo/'game/profile.c'),
           str(repo/'game/common.c'), str(repo/'tests/opponent_filter_file_shim.c'),
           '-Wl,--gc-sections', '-Wl,--wrap=profile_create', '-Wl,--wrap=profile_delete', '-lm', '-o', str(binary)]
    subprocess.run(cmd, check=True)
    before={p:p.read_bytes() for p in (root/'UserData').rglob('*.plr')}
    subprocess.run([str(binary), str(root)], check=True)
    assert all(p.read_bytes()==v for p,v in before.items())
    assert not (root/'UserData'/('q'*47)).exists()
