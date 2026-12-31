#!/usr/bin/env python3
"""Test the production rFm class matcher with long and ordinary class tokens."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('RFM_SOURCE', repo/'game/rfm.c'))
with tempfile.TemporaryDirectory(prefix='rfm-filter-identity.') as tmp:
    exe=pathlib.Path(tmp)/'test'
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),str(repo/'tests/test_rfm_filter_token_identity.c'),str(source),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
