#!/usr/bin/env python3
"""Compile and exercise actual app row/formatter code with host seams."""
import os,pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='standings-time.') as tmp:
 p=pathlib.Path(tmp)
 for name,macro in [('apps_lists.c',None),('apps_career.c','TEST_CAREER')]:
  source=pathlib.Path(os.environ.get('STANDINGS_SOURCE_DIR',str(repo/'game')))/name
  (p/'target.c').write_bytes(source.read_bytes())
  exe=p/'test'
  cmd=['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),'-I'+str(p)]
  if macro:cmd.append('-D'+macro)
  subprocess.run(cmd+[str(repo/'tests/test_standings_time_carry.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
  subprocess.run([str(exe)],check=True)
