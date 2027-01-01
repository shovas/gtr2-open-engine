#!/usr/bin/env python3
"""Build actual whole-track parser with audited generated link stubs."""
import hashlib, importlib.util, pathlib, re, subprocess, tempfile
r=pathlib.Path(__file__).resolve().parent.parent
def extract(src, anchor):
 i=src.index(anchor); b=src.index('{',i); depth=0
 for j in range(b,len(src)):
  if src[j]=='{': depth+=1
  elif src[j]=='}':
   depth-=1
   if not depth:return src[i:j+1]
 raise ValueError(anchor)
def adapt(text,name):
 for old,new in [('track_read_scene_text',name),('sibling','fixture_sibling'),('read_file','fixture_read_file'),('plat_stat','fixture_plat_stat')]:
  text=re.sub(r'\b'+old+r'\b',new,text)
 return text
current=extract((r/'game/track.c').read_text(),'static int track_read_scene_text(')
baseline=(r/'tests/fixtures/track_read_scene_99df_baseline.inc').read_text()
spec=importlib.util.spec_from_file_location('fuzz_build',r/'tools/filefuzz/build.py')
b=importlib.util.module_from_spec(spec);spec.loader.exec_module(b)
if hashlib.sha256((r/'tools/filefuzz/stubs.c').read_bytes()).hexdigest() != '120277fa7c7bccb3d2ce6d38b309b2cda42277892dbc847f560331c548cd3ead': raise RuntimeError('filefuzz stubs changed; audit required')
with tempfile.TemporaryDirectory(prefix='scene-request.') as d:
 p=pathlib.Path(d);stub=p/'whole_stubs.c';stub.write_text('/* none */\n');exe=p/'test'
 (p/'selectors.inc').write_text(adapt(baseline,'baseline_select')+'\n'+adapt(current,'current_select'))
 cmd=['cc','-std=gnu11','-O0','-ffunction-sections','-fdata-sections','-I'+str(r/'game'),'-I'+str(p),str(r/'tests/test_trk_indented_scene_integration.c'),str(r/'tools/filefuzz/stubs.c'),str(r/'game/common.c'),str(stub),'-Wl,--gc-sections','-lm','-o',str(exe)]
 for attempt in range(3):
  result=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
  if result.returncode==0:break
  names=b.undefined(result.stdout)
  if not names or attempt==2: raise RuntimeError(result.stdout[-6000:])
  missing=b.write_stubs(str(stub),names)
  if missing: raise RuntimeError('untyped missing stubs: '+', '.join(missing))
 digest=hashlib.sha256(stub.read_bytes()).hexdigest()
 if digest != '72248085d24f93d96ca451e495bd7748005d2f9bf07420e1918c5eced15a86fe': raise RuntimeError('generated stub set changed: '+digest)
 print('generated stub sha256:',digest)
 print('stub source bytes:',stub.stat().st_size)
 subprocess.run([str(exe)],check=True)
