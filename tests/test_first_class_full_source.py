#!/usr/bin/env python3
"""First class and player caller using production code and a fake catalogue."""
import os, pathlib, subprocess, tempfile
root=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='first-class.') as tmp:
    exe=pathlib.Path(tmp)/'test'
    cmd=['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(root/'game')]
    if 'FIELD_SOURCE' in os.environ: cmd+=['-DFIELD_SOURCE="'+os.environ['FIELD_SOURCE']+'"']
    cmd += [str(root/'tests/test_first_class_full_source.c'),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)]
    subprocess.run(cmd,check=True);subprocess.run([str(exe)],check=True)
