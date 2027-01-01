#!/usr/bin/env python3
"""Run synthetic matcher comparisons with fixed time/address-space limits."""
import os
import pathlib
import resource
import statistics
import subprocess
import tempfile
import time
root=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='rfm-stream-prototype.') as tmp:
    exe=pathlib.Path(tmp)/'fixture'
    subprocess.run(['cc','-O2','-std=c99','-ffunction-sections','-fdata-sections','-I'+str(root/'game'),
                    str(root/'tests/test_rfm_stream_filter_prototype.c'),str(root/'tests/rfm_stream_filter_prototype.c'),
                    str(root/'game/rfm.c'),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],
                   check=True,timeout=30)
    def limits(): resource.setrlimit(resource.RLIMIT_AS,(64*1024*1024,64*1024*1024))
    env=os.environ.copy();env['LC_ALL']='C';start=time.monotonic()
    result=subprocess.run([str(exe)],check=True,timeout=30,preexec_fn=limits,env=env,text=True,capture_output=True)
    print(result.stdout,end='')
    groups={s:{m:[] for m in ('legacy','candidate')} for s in ('short','adversarial')};rss=None
    for line in result.stdout.splitlines():
        parts=line.split()
        if parts and parts[0]=='BATCH':
            data=dict(x.split('=',1) for x in parts[1:]);groups[data['scenario']][data['mode']].append(float(data['seconds']))
        if parts and parts[0]=='MAXRSS_KIB':rss=int(parts[1])
    if rss is None or rss>65536 or any(len(samples)!=5 for group in groups.values() for samples in group.values()):
        raise RuntimeError('benchmark accounting failure')
    for scenario,group in groups.items():
        legacy=statistics.median(group['legacy']);candidate=statistics.median(group['candidate'])
        print(f'SUMMARY scenario={scenario} legacy_median={legacy:.6f} candidate_median={candidate:.6f} ratio={candidate/legacy:.4f}')
    print(f'GUARDS elapsed_s={time.monotonic()-start:.6f} maxrss_kib={rss}')
