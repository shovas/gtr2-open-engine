#!/usr/bin/env python3
"""Compare diagnostic and legacy config readers using the production parser and fake file I/O."""
import pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='config-value-diagnostic.') as d:
 p=pathlib.Path(d);(p/'rfm_source.inc').write_text((repo/'game/rfm.c').read_text());exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),'-I'+str(p),str(repo/'tests/test_config_value_diagnostic.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
