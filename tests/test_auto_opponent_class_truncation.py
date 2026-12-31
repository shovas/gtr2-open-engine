#!/usr/bin/env python3
"""Exercise production auto-opponent selection and rFm matcher with fake catalogue I/O."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('FIELD_SOURCE',repo/'game/apps_field.c')).read_text()
start=source.index('static int filter_count(')
end=source.index('\n/* The rFm season',start)
with tempfile.TemporaryDirectory(prefix='auto-opponents.') as tmp:
    folder=pathlib.Path(tmp)
    (folder/'auto_opponent_body.inc').write_text(source[start:end])
    exe=folder/'test'
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(folder),'-I'+str(repo/'game'),str(repo/'tests/test_auto_opponent_class_truncation.c'),str(repo/'game/rfm.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
