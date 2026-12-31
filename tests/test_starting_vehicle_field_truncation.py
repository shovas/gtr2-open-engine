#!/usr/bin/env python3
"""Exercise production rFm parser and career starting-vehicle selection."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
rfm = pathlib.Path(os.environ.get('RFM_SOURCE', repo/'game/rfm.c')).read_text()
career = (repo/'game/career.c').read_text()
start = career.index('static void grant_starting_vehicles(')
end = career.index('\nstatic void parse_pair(', start)
with tempfile.TemporaryDirectory(prefix='rfm-starting-field.') as tmp:
    folder=pathlib.Path(tmp)
    (folder/'rfm_source.inc').write_text(rfm)
    (folder/'career_select.inc').write_text(career[start:end])
    exe=folder/'test'
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),'-I'+str(folder),str(repo/'tests/test_starting_vehicle_field_truncation.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
