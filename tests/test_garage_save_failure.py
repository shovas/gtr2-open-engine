#!/usr/bin/env python3
"""Exercise production garage save handlers with controlled storage and UI seams."""
import os
import pathlib
import subprocess
import tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
source=pathlib.Path(os.environ.get('GARAGE_SOURCE',repo/'game/garage_monitor.c')).read_text()
def extract(anchor):
    start=source.index(anchor);brace=source.index('{',start);depth=0
    for i in range(brace,len(source)):
        if source[i]=='{':depth+=1
        elif source[i]=='}':
            depth-=1
            if not depth:return source[start:i+1]
    raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='garage-save.') as tmp:
    folder=pathlib.Path(tmp)
    prefix='static int save_to(' if 'static int save_to(' in source else 'static void save_to('
    (folder/'garage_save_bodies.inc').write_text('\n'.join(extract(n) for n in ('static int save_path(',prefix,'int garage_button(')))
    exe=folder/'test'
    subprocess.run(['cc','-std=c99','-O0','-I'+str(folder),str(repo/'tests/test_garage_save_failure.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
