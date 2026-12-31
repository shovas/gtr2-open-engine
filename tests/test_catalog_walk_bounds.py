#!/usr/bin/env python3
"""Exercise the production catalog walk with reused listing buffers."""
import os,pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=pathlib.Path(os.environ.get('VEHREFS_SOURCE',repo/'game/vehrefs.c')).read_text()
a=s.index('int vref_name_order(');b=s.index('\nvoid vref_with_ext(',a)
with tempfile.TemporaryDirectory(prefix='catalog-walk.') as d:
 p=pathlib.Path(d);(p/'walk.inc').write_text(s[a:b]);exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-I'+str(p),'-I'+str(repo/'game'),str(repo/'tests/test_catalog_walk_bounds.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
