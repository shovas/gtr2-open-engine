#!/usr/bin/env python3
"""Build production standings/grid and monitor-row code with host seams."""
import os,pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
source=(repo/'game/apps_lists.c').read_text();anchor='static void monitor_row('
i=source.index(anchor);j=source.index('\n}\n',i)+3
with tempfile.TemporaryDirectory(prefix='qual-dq-standings.') as td:
 p=pathlib.Path(td);(p/'monitor_row.inc').write_text(source[i:j]);exe=p/'test'
 cmd=['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),'-I'+str(p),str(repo/'tests/test_qualifying_dq_standings.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)]
 if os.environ.get('RACE_RESULTS_SOURCE'):
  cmd.insert(1,'-DRACE_RESULTS_FILE="'+os.environ['RACE_RESULTS_SOURCE']+'"')
 subprocess.run(cmd,check=True);subprocess.run([str(exe)],check=True)
