#!/usr/bin/env python3
"""Exercise the production track sibling lookup with fake path operations."""
import os,pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=pathlib.Path(os.environ.get('TRACK_AIW_SOURCE',repo/'game/track_aiw.c')).read_text()
a=s.index('int sibling(');b=s.index('\nint track_line_count(',a)
with tempfile.TemporaryDirectory(prefix='track-sibling.') as d:
 p=pathlib.Path(d);(p/'sibling.inc').write_text(s[a:b]);exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-I'+str(p),'-I'+str(repo/'game'),str(repo/'tests/test_track_sibling_bounds.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
