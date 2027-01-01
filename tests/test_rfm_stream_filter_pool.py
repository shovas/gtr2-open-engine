#!/usr/bin/env python3
"""Compare actual opponent pool seams using retained filter through stdin only."""
import hashlib,pathlib,re,subprocess,sys,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0,str(root/'tools'))
from veh_guard_census import extract
sources=['game/content.c','game/fsutil.c','game/apps_field.c','game/rfm.c','game/rfm.h','game/common.c','tools/veh_guard_census.py','tests/rfm_stream_filter_prototype.c','tests/test_rfm_stream_filter_pool.c','tests/test_rfm_stream_filter_pool.py']
pins={name:hashlib.sha256((root/name).read_bytes()).hexdigest() for name in sources}
content=(root/'game/content.c').read_text(); fs=(root/'game/fsutil.c').read_text(); field=(root/'game/apps_field.c').read_text()
evidence=root/'evidence/an2/player_pit_request_input_20261231.md'
before=hashlib.sha256(evidence.read_bytes()).hexdigest()
source=evidence.read_text()
m=re.search(r'-CURNT Allowed Vehicles="([^"\r\n]+)"',source)
if not m:raise RuntimeError('retained filter missing')
words=[x for x in m.group(1).split('|') if x]
if len(m.group(1))!=560 or len(words)!=74 or [x.lower() for x in words[-2:]]!=['2009','notai']:raise RuntimeError('retained structure mismatch')
if hashlib.sha256((m.group(1)+' !NO_AI').encode('ascii')).hexdigest()!='2319b1a02fa892011fbc2c15cf8996426b03dc1f244c309a481db1cc28745e0d':raise RuntimeError('retained hash mismatch')
old='return rfm_admits(car) && !has_no_ai(car->classes) && rfm_filter_match(filter, car->classes);'
if field.count(old)!=1:raise RuntimeError('candidate insertion mismatch')
markers=['static int under(', 'int content_vehicle_accepted(', 'static unsigned name_hash(', 'static void accept_vehicles(']
with tempfile.TemporaryDirectory(prefix='stream-pool.') as tmp:
 p=pathlib.Path(tmp)
 (p/'admission.inc').write_text(extract(fs,'const char *path_base(')+'\n'+'\n'.join(extract(content,x) for x in markers))
 for candidate in (False,True):
  (p/'field_under_test.c').write_text(field.replace(old,old.replace('rfm_filter_match(', 'pool_candidate_match(')) if candidate else field)
  exe=p/'test'
  cmd=['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(root/'game'),'-I'+str(p)]
  if candidate:cmd+=['-DSTREAM_CANDIDATE']
  cmd += [str(root/'tests/test_rfm_stream_filter_pool.c'),str(root/'tests/rfm_stream_filter_prototype.c'),str(root/'game/rfm.c'),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)]
  subprocess.run(cmd,check=True,timeout=30)
  subprocess.run([str(exe)],input=m.group(1)+'\n',text=True,check=True,timeout=10)
 if hashlib.sha256(evidence.read_bytes()).hexdigest()!=before:raise RuntimeError('evidence changed')
 if any(hashlib.sha256((root/name).read_bytes()).hexdigest()!=digest for name,digest in pins.items()):raise RuntimeError('source changed')
