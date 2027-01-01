#!/usr/bin/env python3
"""Exercise production pool/reload bodies using isolated host seams."""
import pathlib, subprocess, sys, tempfile
root=pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0,str(root/'tools'))
from veh_guard_census import extract
source=(root/'game/apps_field.c').read_text()
with tempfile.TemporaryDirectory(prefix='pool-reload-missing.') as tmp:
 p=pathlib.Path(tmp)
 for name,marker in [('pool.inc','void pool_make('),('reload.inc','void lists_reload_ex(')]:
  (p/name).write_text(extract(source,marker))
 exe=p/'test'
 subprocess.run(['cc','-std=c99','-Wall','-Wextra','-Werror','-I'+str(p),str(root/'tests/test_pool_reload_missing_series.c'),'-o',str(exe)],check=True,timeout=20)
 subprocess.run([str(exe)],check=True,timeout=10)
