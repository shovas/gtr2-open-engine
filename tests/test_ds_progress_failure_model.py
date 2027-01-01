#!/usr/bin/env python3
"""Exercise production school-progress bodies using libc error-reporting cookie streams."""
import pathlib
import subprocess
import tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=(repo/'game/drivingschool.c').read_text()
a=s.index('static char *trim_line(');b=s.index('\nstatic int split_kv(',a)
c=s.index('typedef struct DsProgress {');d=s.index('\nint ds_best_grade(',c)
with tempfile.TemporaryDirectory(prefix='ds-progress-failure.') as tmp:
 p=pathlib.Path(tmp);(p/'bodies.inc').write_text(s[a:b]+'\n'+s[c:d]);exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-I',str(p),str(repo/'tests/test_ds_progress_failure_model.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
