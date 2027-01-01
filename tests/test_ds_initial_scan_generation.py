#!/usr/bin/env python3
"""Actual Driving School scanner with controlled directory/category seams."""
import pathlib, subprocess, tempfile
r=pathlib.Path(__file__).resolve().parent.parent
s=(r/'game/drivingschool.c').read_text()
def extract(src, anchor):
 i=src.index(anchor);b=src.index('{',i);depth=0
 for j in range(b,len(src)):
  if src[j]=='{':depth+=1
  elif src[j]=='}':
   depth-=1
   if not depth:return src[i:j+1]
 raise ValueError(anchor)
current=extract(s,'int ds_scan(')
baseline=(r/'tests/fixtures/ds_scan_99dk_baseline.inc').read_text()
with tempfile.TemporaryDirectory(prefix='ds-scan-gen.') as d:
 p=pathlib.Path(d)
 for old in (True,False):
  (p/'body.inc').write_text((extract(s,'static int ds_stem(')+'\n' if not old else '')+(baseline if old else current)+'\n'+'\n'.join(extract(s,x) for x in ('int ds_count(', 'int ds_categories(', 'const DsEntry *ds_entry(', 'int ds_pick(', 'void ds_set_pick(')))
  exe=p/'test';cmd=['cc','-std=c99','-O0','-Wall','-Wextra','-I'+str(p)]
  if old:cmd.append('-DPINNED_BASELINE')
  cmd += [str(r/'tests/test_ds_initial_scan_generation.c'),'-o',str(exe)]
  subprocess.run(cmd,check=True,timeout=20);subprocess.run([str(exe)],check=True,timeout=10)
