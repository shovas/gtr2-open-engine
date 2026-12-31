#!/usr/bin/env python3
"""Exercise production garage drop/copy bodies with in-memory storage seams."""
import os,pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
source=pathlib.Path(os.environ.get('GARAGE_DROP_SOURCE',repo/'game/garage_setups.c')).read_text()
def extract(anchor):
 start=source.index(anchor);brace=source.index('{',start);depth=0
 for i in range(brace,len(source)):
  if source[i]=='{':depth+=1
  elif source[i]=='}':
   depth-=1
   if not depth:return source[start:i+1]
 raise ValueError(anchor)
with tempfile.TemporaryDirectory(prefix='garage-drop-save.') as d:
 p=pathlib.Path(d);(p/'garage_drop_bodies.inc').write_text('\n'.join(extract(x) for x in ('static void copy_file(' if 'static void copy_file(' in source else 'static int copy_file(', 'int picked_path(', 'int garage_drop_folder(')));exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),'-I'+str(p),str(repo/'tests/test_garage_drop_save.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
