#!/usr/bin/env python3
"""Production garage folder consumers, with fake filesystem and UI."""
import os, pathlib, subprocess, tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=pathlib.Path(os.environ.get('GARAGE_SETUPS_SOURCE',repo/'game/garage_setups.c')).read_text()
m=pathlib.Path(os.environ.get('GARAGE_MONITOR_SOURCE',repo/'game/garage_monitor.c')).read_text()
def extract(src,anchor):
 start=src.index(anchor);brace=src.index('{',start);depth=0
 for i in range(brace,len(src)):
  if src[i]=='{':depth+=1
  elif src[i]=='}':
   depth-=1
   if not depth:return src[start:i+1]
 raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='garage-folder-identity.') as d:
 p=pathlib.Path(d)
 (p/'folder_bodies.inc').write_text('\n'.join([extract(s,x) for x in ('void files_scan(', 'int picked_path(', 'int garage_drop_folder(', 'int garage_drop_delete(')]+[extract(m,x) for x in ('int garage_click(', 'int garage_button(')]))
 exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-I'+str(p),str(repo/'tests/test_garage_folder_identity.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
