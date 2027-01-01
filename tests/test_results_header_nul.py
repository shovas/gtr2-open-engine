#!/usr/bin/env python3
"""Verify binary GTR2 results header and the M3 consumer with synthetic data."""
import os
import pathlib
import runpy
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='results-header-nul.') as tmp:
    out = pathlib.Path(tmp)
    exe = out/'test'
    cmd=['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I',str(repo/'game'),'-Wl,--gc-sections']
    if os.environ.get('RESULTS_SOURCE'):
        cmd.append('-DRESULTS_SOURCE="'+os.environ['RESULTS_SOURCE']+'"')
    subprocess.run(cmd+[str(repo/'tests/test_results_dotted_path.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
    subprocess.run([str(exe),'zero-null'],check=True)
    raw = subprocess.check_output([str(exe),'--dump'])
    prefix = b'//[[gMa1.000f (c)2004    ]] [[' + bytes(12) + b']]\r\n[Header]\r\n'
    assert raw.startswith(prefix) and raw.count(bytes(1)) == 12
    assert b'Scene=GAMEDATA\\LOCATIONS\\IMOLA\\4IMOL.TRK\r\n' in raw
    assert b'AIDB=GAMEDATA\\LOCATIONS\\IMOLA\\4IMOL.AIW\r\n' in raw
    assert b'[Slot000]\r\nDriver=Synthetic Driver\r\n' in raw and raw.endswith(b'\r\n[END]\r\n')
    (out/'raceresults.txt').write_bytes(raw)
    checker = runpy.run_path(str(repo/'scripts/m3_journey_check.py'))
    reasons=[]
    parsed=checker['check_ini'](out,reasons)
    assert not reasons, reasons
    assert len(parsed['slots']) == 1 and parsed['slots'][0]['Driver'] == 'Synthetic Driver'
    print('PASS: 12 NUL result header, byte-length output and M3 INI checker')
