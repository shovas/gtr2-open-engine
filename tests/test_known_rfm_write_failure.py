#!/usr/bin/env python3
"""Run production known-series and startup choice with fake persistence."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('APPS_SOURCE', repo / 'game/apps.c')).read_text()
start = source.index('static int known_rfms(void) {')
end = source.index('\n/* The circuit of the menu', start)
call = source.index('    fresh = known_rfms();', end)
call_end = source.index('    g_init_ms[0]', call)
with tempfile.TemporaryDirectory(prefix='known-rfm.') as tmp:
    folder = pathlib.Path(tmp)
    (folder / 'known_rfm_body.inc').write_text(source[start:end])
    (folder / 'known_rfm_caller.inc').write_text(source[call:call_end])
    exe = folder / 'test'
    subprocess.run(['cc', '-std=c99', '-O0', '-I' + str(folder), str(repo / 'tests/test_known_rfm_write_failure.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
