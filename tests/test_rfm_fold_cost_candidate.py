#!/usr/bin/env python3
"""Run existing checked fault/semantic tests against candidate source before integration."""
import ast,os,pathlib,resource,subprocess,sys,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0,str(root/'tools'))
from veh_guard_census import extract
module=ast.parse((root/'tests/test_rfm_fold_cost.py').read_text())
candidate=next(ast.literal_eval(n.value) for n in module.body if isinstance(n,ast.Assign) and any(isinstance(t,ast.Name) and t.id=='candidate' for t in n.targets))
src=(root/'game/rfm.c').read_text();old=extract(src,'static int checked_ascii_cmp(')
with tempfile.TemporaryDirectory(prefix='rfm-candidate-fault.') as d:
 p=pathlib.Path(d); version=p/'rfm_candidate.c';version.write_text(src.replace(old,candidate,1))
 common=['cc','-O2','-std=c99','-ffunction-sections','-fdata-sections','-I'+str(root/'game')]
 for name in ('test_rfm_checked_faults.c','test_rfm_checked_ascii_fold.c'):
  test=(root/'tests'/name).read_text().replace('#include "../game/rfm.c"','#include "'+str(version)+'"')
  file=p/name;file.write_text(test);exe=p/(name+'.exe')
  subprocess.run(common+[str(file),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=30)
  subprocess.run([str(exe)],check=True,timeout=15)
 exe=p/'semantic'
 subprocess.run(common+[str(root/'tests/test_rfm_uncapped_prototype.c'),str(root/'tests/rfm_checked_benchmark_adapter.c'),str(version),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=30)
 def limit():resource.setrlimit(resource.RLIMIT_AS,(64*1024*1024,64*1024*1024))
 env=os.environ.copy();env['LC_ALL']='C'
 result=subprocess.run([str(exe)],check=True,text=True,capture_output=True,timeout=30,preexec_fn=limit,env=env)
 print(result.stdout.splitlines()[0]);print('PASS candidate checked matcher legacy differential and boundary suite')
