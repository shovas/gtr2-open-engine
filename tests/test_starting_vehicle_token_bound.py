#!/usr/bin/env python3
"""Run production starting-vehicle selection with synthetic content and fake ownership."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = pathlib.Path(os.environ.get('CAREER_SOURCE', repo/'game/career.c')).read_text()
start = source.index('static void grant_starting_vehicles(')
end = source.index('\nstatic void parse_pair(', start)
with tempfile.TemporaryDirectory(prefix='starting-vehicle.') as tmp:
    folder = pathlib.Path(tmp)
    (folder/'starting_vehicle_body.inc').write_text(source[start:end])
    exe = folder/'test'
    subprocess.run(['cc','-std=c99','-O0','-I'+str(repo/'game'),'-I'+str(folder),str(repo/'tests/test_starting_vehicle_token_bound.c'),'-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
