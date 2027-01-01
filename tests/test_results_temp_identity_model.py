#!/usr/bin/env python3
"""Run the production writer and a no-replace candidate against in-memory identities."""
import pathlib
import subprocess
import tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
source=(repo/'game/fsutil.c').read_text()
start=source.index('int write_file(');end=source.index('\nvoid make_dirs(',start)
writer=source[start:end]
old='if (plat_rename(tmp, path) >= 0) return 1;'
assert writer.count(old)==1
candidate=writer.replace('int write_file(', 'static int candidate_write(',1).replace(old,'if (model_move_noreplace(tmp, path) == PLAT_MOVE_OK) return 1;',1)
with tempfile.TemporaryDirectory(prefix='results-temp-identity.') as tmp:
 p=pathlib.Path(tmp);(p/'writer.inc').write_text(writer+'\n'+candidate);exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-I',str(repo/'game'),'-I',str(p),str(repo/'tests/test_results_temp_identity_model.c'),'-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
