#!/usr/bin/env python3
"""Build and run isolated production checked-comparator/locale tests."""
import pathlib,subprocess,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='rfm-ascii.') as d:
 exe=pathlib.Path(d)/'fixture'
 subprocess.run(['cc','-std=c99','-O2','-ffunction-sections','-fdata-sections','-I'+str(root/'game'),str(root/'tests/test_rfm_checked_ascii_fold.c'),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=30)
 subprocess.run([str(exe)],check=True,timeout=15)
