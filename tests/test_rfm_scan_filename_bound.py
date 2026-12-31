#!/usr/bin/env python3
"""Exercise production rFm directory scanner with fake listings and reads."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('RFM_SOURCE', repo / 'game/rfm.c')).read_text()
start = source.index('static void scan_dir(const char *dir, RfmList *list, int depth) {')
end = source.index('\n/* The traces of the scan', start)
with tempfile.TemporaryDirectory(prefix='rfm-scan-bound.') as tmp:
    folder = pathlib.Path(tmp)
    (folder/'rfm_scan_body.inc').write_text(source[start:end])
    exe = folder/'test'
    cmd=['cc','-std=c99','-O0','-I'+str(repo/'game'),'-I'+str(folder),str(repo/'tests/test_rfm_scan_filename_bound.c'),'-o',str(exe)]
    if os.environ.get('RFM_SANITIZE'): cmd[1:1]=['-fsanitize=bounds','-fsanitize-undefined-trap-on-error']
    subprocess.run(cmd,check=True)
    subprocess.run([str(exe)],check=True)
