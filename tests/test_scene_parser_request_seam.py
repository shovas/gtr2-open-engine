#!/usr/bin/env python3
"""Build actual whole-track parser with audited generated link stubs."""
import hashlib, importlib.util, pathlib, subprocess, tempfile
r=pathlib.Path(__file__).resolve().parent.parent
spec=importlib.util.spec_from_file_location('fuzz_build',r/'tools/filefuzz/build.py')
b=importlib.util.module_from_spec(spec);spec.loader.exec_module(b)
if hashlib.sha256((r/'tools/filefuzz/stubs.c').read_bytes()).hexdigest() != '120277fa7c7bccb3d2ce6d38b309b2cda42277892dbc847f560331c548cd3ead': raise RuntimeError('filefuzz stubs changed; audit required')
with tempfile.TemporaryDirectory(prefix='scene-request.') as d:
 p=pathlib.Path(d);stub=p/'whole_stubs.c';stub.write_text('/* none */\n');exe=p/'test'
 cmd=['cc','-std=gnu11','-O0','-ffunction-sections','-fdata-sections','-I'+str(r/'game'),str(r/'tests/test_scene_parser_request_seam.c'),str(r/'tools/filefuzz/stubs.c'),str(r/'game/common.c'),str(stub),'-Wl,--gc-sections','-lm','-o',str(exe)]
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
