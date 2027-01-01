#!/usr/bin/env python3
"""Test-only staged pool with actual admission and checked matcher bodies."""
import pathlib,re,subprocess,sys,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0,str(root/'tools'))
from veh_guard_census import extract
src=(root/'game/content.c').read_text();fs=(root/'game/fsutil.c').read_text()
source=(root/'evidence/an2/player_pit_request_input_20261231.md').read_text()
m=re.search(r'-CURNT Allowed Vehicles="([^"\r\n]+)"',source)
if not m:raise RuntimeError('retained input not found')
words=[x for x in m.group(1).split('|') if x]
if len(words)!=74 or words[-2:]!=['2009','NotAI']:raise RuntimeError('retained input differs')
markers=['static int under(', 'int content_vehicle_accepted(', 'static unsigned name_hash(', 'static void accept_vehicles(']
with tempfile.TemporaryDirectory(prefix='checked-pool-model.') as tmp:
 p=pathlib.Path(tmp);(p/'admission.inc').write_text(extract(fs,'const char *path_base(')+'\n'+'\n'.join(extract(src,x) for x in markers));exe=p/'test'
 subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(root/'game'),'-I'+str(p),str(root/'tests/test_checked_pool_transition_model.c'),str(root/'game/rfm.c'),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=20)
 subprocess.run([str(exe)],input=m.group(1)+'\n',text=True,check=True,timeout=10)
