#!/usr/bin/env python3
"""Guard pages against the production checked comparator body."""
import pathlib,subprocess,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='rfm-guard.') as d:
 exe=pathlib.Path(d)/'test'
 subprocess.run(['cc','-O2','-std=c99','-ffunction-sections','-fdata-sections','-I'+str(root/'game'),str(root/'tests/test_rfm_fold_guard_actual.c'),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=30)
 subprocess.run([str(exe)],check=True,timeout=10)
