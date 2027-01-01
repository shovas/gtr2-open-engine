#!/usr/bin/env python3
"""Actual checked matcher fault seams and bounded differential benchmark."""
import os,pathlib,resource,statistics,subprocess,tempfile,time
root=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='rfm-checked.') as d:
 p=pathlib.Path(d);fault=p/'fault';bench=p/'bench'
 base=['cc','-O2','-std=c99','-ffunction-sections','-fdata-sections','-I'+str(root/'game')]
 tail=[str(root/'game/common.c'),'-Wl,--gc-sections','-lm']
 subprocess.run(base+[str(root/'tests/test_rfm_checked_faults.c')]+tail+['-o',str(fault)],check=True,timeout=30)
 subprocess.run([str(fault)],check=True,timeout=10)
 subprocess.run(base+[str(root/'tests/test_rfm_uncapped_prototype.c'),str(root/'tests/rfm_checked_benchmark_adapter.c'),str(root/'game/rfm.c')]+tail+['-o',str(bench)],check=True,timeout=30)
 def limit():resource.setrlimit(resource.RLIMIT_AS,(64*1024*1024,64*1024*1024))
 env=os.environ.copy();env['LC_ALL']='C';start=time.monotonic()
 run=subprocess.run([str(bench)],check=True,timeout=30,preexec_fn=limit,env=env,text=True,capture_output=True)
 elapsed=time.monotonic()-start;print(run.stdout,end='');samples={'baseline':[],'prototype':[]};rss=None
 for line in run.stdout.splitlines():
  f=line.split()
  if f and f[0]=='SMALL':
   dct=dict(x.split('=',1) for x in f[1:]);samples[dct['mode']].append(float(dct['seconds']))
  if f and f[0]=='MAXRSS_KIB':rss=int(f[1])
 if any(len(v)!=3 for v in samples.values()) or rss is None:raise RuntimeError('incomplete benchmark')
 ratio=statistics.median(samples['prototype'])/statistics.median(samples['baseline'])
 print(f'GUARDS elapsed_seconds={elapsed:.6f} maxrss_kib={rss} checked_median_ratio={ratio:.4f}')
 if elapsed>30 or rss>65536 or ratio>3:raise RuntimeError('benchmark limit exceeded')
