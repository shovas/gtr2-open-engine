#!/usr/bin/env python3
"""Compile current caller bodies with isolated fake side effects."""
import pathlib,subprocess,sys,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0,str(root/'tools'))
from veh_guard_census import extract
s=(root/'game/apps_input.c').read_text()
field=(root/'game/apps_field.c').read_text()
with tempfile.TemporaryDirectory(prefix='checked-pool-callers.') as d:
 p=pathlib.Path(d)
 (p/'circuit_body.inc').write_text(extract(s,'static int circuit_select_click('))
 (p/'champ_body.inc').write_text(extract(s,'if (str_eq(kind, "APP_BUTTON_CH_NEWSEASON"))'))
 (p/'weekend_body.inc').write_text(extract(field,'void apps_weekend_field('))
 (p/'add_ai_body.inc').write_text(extract(field,'static void field_add_one('))
 exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-I'+str(p),str(root/'tests/test_checked_pool_callers.c'),'-o',str(exe)],check=True,timeout=20)
 subprocess.run([str(exe)],check=True,timeout=10)
