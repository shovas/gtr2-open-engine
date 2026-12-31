#!/usr/bin/env python3
"""Exercise production files_scan path bounds using controlled filesystem fakes."""
import os,pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
s=pathlib.Path(os.environ.get('GARAGE_SOURCE',repo/'game/garage_setups.c')).read_text()
a=s.index('void files_scan(');b=s.index('\nint garage_folder_count(',a)
with tempfile.TemporaryDirectory(prefix='garage-preview-bounds.') as d:
 p=pathlib.Path(d);(p/'files_scan.inc').write_text(s[a:b]);exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-I'+str(p),str(repo/'tests/test_garage_preview_bounds.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
