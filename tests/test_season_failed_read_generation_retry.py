#!/usr/bin/env python3
"""Exercise production season trees with fake read failures and generations."""
import argparse
import pathlib
import subprocess
import tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
parser=argparse.ArgumentParser()
parser.add_argument('--baseline',help='optional historical revision')
args=parser.parse_args()
source=(subprocess.check_output(['git','show',f'{args.baseline}:game/season.c'],text=True)
        if args.baseline else (repo/'game/season.c').read_text())
with tempfile.TemporaryDirectory(prefix='season-failed-retry.') as tmp:
    path=pathlib.Path(tmp);(path/'season_under_test.c').write_text(source);exe=path/'test'
    cmd=['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I',str(path),'-I',str(repo/'game')]
    if args.baseline:cmd.append('-DFAILED_RETRY_BASELINE')
    cmd += [str(repo/'tests/test_season_failed_read_generation_retry.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)]
    subprocess.run(cmd,check=True,timeout=30)
    subprocess.run([str(exe)],check=True,timeout=10)
