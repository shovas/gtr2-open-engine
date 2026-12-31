#!/usr/bin/env python3
"""Exercise production remembered-player save using synthetic records and fake storage."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('NETFIND_SOURCE', repo / 'game/netfind.c')).read_text()
start = source.index('static void met_save(void) {')
end = source.index('\nvoid netfind_met(', start)
with tempfile.TemporaryDirectory(prefix='met-save.') as tmp:
    folder = pathlib.Path(tmp)
    (folder / 'met_save_body.inc').write_text(source[start:end])
    exe = folder / 'test'
    subprocess.run(['cc','-std=c99','-O0','-I'+str(folder),str(repo/'tests/test_met_save_failure.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
