#!/usr/bin/env python3
"""Compare pinned/current actual pool bodies with synthetic catalogues."""
import pathlib, subprocess, tempfile
root=pathlib.Path(__file__).resolve().parent.parent
source=(root/'game/apps_field.c').read_text()
start=source.index('void pool_make(');brace=source.index('{',start);depth=0
for end in range(brace,len(source)):
 if source[end]=='{':depth+=1
 elif source[end]=='}':
  depth-=1
  if not depth:break
baseline=(root/'tests/fixtures/pool_make_99di_baseline.inc').read_text().rstrip()
with tempfile.TemporaryDirectory(prefix='no-rfm-no-ai.') as tmp:
 p=pathlib.Path(tmp)
 for old in (True,False):
  field=p/'field.c'; field.write_text(source[:start]+baseline+source[end+1:] if old else source)
  exe=p/'test'
  cmd=['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(root/'game'),'-I'+str(p),'-DFIELD_SOURCE="'+str(field)+'"']
  if old:cmd+=['-DPINNED_BASELINE']
  cmd += [str(root/'tests/test_no_rfm_fallback_no_ai.c'),str(root/'game/rfm.c'),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)]
  subprocess.run(cmd,check=True,timeout=20);subprocess.run([str(exe)],check=True,timeout=10)
