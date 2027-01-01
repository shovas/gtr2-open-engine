#!/usr/bin/env python3
"""Run isolated matcher comparisons with a 30 s/64 MiB execution guard."""
import os, pathlib, resource, statistics, subprocess, tempfile, time
root = pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='rfm-prototype.') as tmp:
    exe = pathlib.Path(tmp)/'fixture'
    subprocess.run(['cc','-O2','-std=c99','-ffunction-sections','-fdata-sections','-I'+str(root/'game'),str(root/'tests/test_rfm_uncapped_prototype.c'),str(root/'tests/rfm_uncapped_prototype.c'),str(root/'game/rfm.c'),str(root/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=30)
    def limits():
        resource.setrlimit(resource.RLIMIT_AS, (64*1024*1024,64*1024*1024))
    env=os.environ.copy(); env['LC_ALL']='C'
    start=time.monotonic()
    result=subprocess.run([str(exe)],check=True,timeout=30,preexec_fn=limits,env=env,text=True,capture_output=True)
    elapsed=time.monotonic()-start
    print(result.stdout,end='')
    samples={'baseline':[], 'prototype':[]}; rss=None
    for line in result.stdout.splitlines():
        fields=line.split()
        if fields and fields[0]=='SMALL':
            values=dict(x.split('=',1) for x in fields[1:])
            samples[values['mode']].append(float(values['seconds']))
        if fields and fields[0]=='MAXRSS_KIB': rss=int(fields[1])
    if any(len(x)!=3 for x in samples.values()) or rss is None: raise RuntimeError('incomplete benchmark output')
    ratio=statistics.median(samples['prototype'])/statistics.median(samples['baseline'])
    print(f'GUARDS elapsed_seconds={elapsed:.6f} maxrss_kib={rss} small_median_ratio={ratio:.4f}')
    if elapsed>30 or rss>65536 or ratio>3: raise RuntimeError('pre-registered threshold exceeded')
