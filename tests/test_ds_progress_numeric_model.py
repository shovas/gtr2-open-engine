#!/usr/bin/env python3
"""Synthetic progress storage: actual body vs test-only checked conversion."""
import pathlib, subprocess, tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
source=(repo/'game/drivingschool.c').read_text()
a=source.index('static char *trim_line(');b=source.index('\nstatic int split_kv(',a)
c=source.index('typedef struct DsProgress {');d=source.index('\nint ds_best_grade(',c)
bodies=source[a:b]+'\n'+source[c:d]
needle='''        grade = atoi(eq);
        bt = (float)atof(c2);'''
assert bodies.count(needle)==1
candidate=bodies.replace(needle,'''        if (!checked_progress_numbers(eq, c2, &grade, &bt)) {
            g_ds_prog_read_error = 1;
            continue;
        }''')
with tempfile.TemporaryDirectory(prefix='ds-numeric.') as tmp:
 p=pathlib.Path(tmp)
 for checked in (False,True):
  (p/'bodies.inc').write_text(candidate if checked else bodies)
  exe=p/'test';cmd=['cc','-std=c99','-O0','-Wall','-Wno-unused-function','-I'+str(p)]
  if checked:cmd.append('-DCHECKED_MODEL')
  cmd += [str(repo/'tests/test_ds_progress_numeric_model.c'),'-lm','-o',str(exe)]
  subprocess.run(cmd,check=True,timeout=20);subprocess.run([str(exe)],check=True,timeout=10)
