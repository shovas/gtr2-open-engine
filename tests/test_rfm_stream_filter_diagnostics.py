#!/usr/bin/env python3
"""Synthetic-only failure/redaction controls for the staged corpus wrapper."""
import contextlib
import importlib.util
import io
import pathlib
import subprocess
import tempfile

root=pathlib.Path(__file__).resolve().parent.parent
spec=importlib.util.spec_from_file_location('stream_corpus_diagnostic',root/'tests/test_rfm_stream_filter_corpus.py')
m=importlib.util.module_from_spec(spec);spec.loader.exec_module(m)
secret='PRIVATE_PATH_SECRET_ASSET_BYTES_FILTER_TEXT_TRACEBACK'

def capture(fn):
    out,err=io.StringIO(),io.StringIO()
    with contextlib.redirect_stdout(out),contextlib.redirect_stderr(err): rc=fn()
    assert secret not in out.getvalue() and secret not in err.getvalue()
    return rc,out.getvalue(),err.getvalue()

def stopped(fn, phase, reason, child='NO'):
    rc,out,err=capture(lambda:m.entry([],run_fn=lambda _argv,state:fn(state)))
    assert rc==2 and not out and err=='STOP phase=%s reason=%s child_started=%s\n'%(phase,reason,child), (rc,out,err)

def raises(exc):
    def op(): raise exc
    return op

# Every publicly reportable phase/reason is fixed, never derived from input text.
for phase in m.PHASES:
    for reason in m.REASONS:
        stopped(lambda _s,p=phase,r=reason:m.fail(p,r),phase,reason)
stopped(lambda _s:m.call('SOURCE_PIN',raises(RuntimeError(secret))),'SOURCE_PIN','UNKNOWN')
stopped(lambda _s:m.call('COMPILE',raises(subprocess.TimeoutExpired(secret,1))),'COMPILE','TIMEOUT')
stopped(lambda _s:m.call('COMPILE',raises(subprocess.CalledProcessError(1,secret,output=secret,stderr=secret))),'COMPILE','NONZERO')
stopped(lambda _s:m.call('SOURCE_PIN',raises(OSError(secret))),'SOURCE_PIN','IO')
stopped(lambda _s:(_ for _ in ()).throw(SystemExit(secret)),'UNKNOWN','UNKNOWN')
rc,out,err=capture(lambda:m.entry(['--malicious-'+secret]))
assert rc==2 and not out and err=='STOP phase=ARGS reason=INVALID child_started=NO\n'
for phase in ('GTR2_COLLECT','RF1_COLLECT'):
    for message,reason in m.COLLECT_ERRORS.items():
        stopped(lambda _s,p=phase,x=message:m.call(p,raises(RuntimeError(x))),phase,reason)
    stopped(lambda _s,p=phase:m.call(p,raises(RuntimeError(secret))),phase,'UNKNOWN')
# Framing errors and embedded NUL carry no bytes into diagnostics.
for phase in ('GTR2_FRAME','RF1_FRAME'):
    m.validate_frames(m.frame(b'A'),1,phase)
    stopped(lambda _s,p=phase:m.validate_frames(b'\xff',1,p),phase,'FRAME')
    stopped(lambda _s,p=phase:m.validate_frames(m.frame(b'A\0B'),1,p),phase,'NUL')
    stopped(lambda _s,p=phase:m.validate_frames(m.frame(b'A')+b'x',1,p),phase,'FRAME')

def valid_output():
    lines=['SELFTEST first_missing_duplicate=pass 48_49=pass no_ai=pass malformed=pass allocator_fault=pass']
    for r in (0,1):
        lines.append('DIST root=%d files=1 len_0=0 len_1_63=1 len_64_255=0 len_256plus=0 len_max=1 terms_0=0 terms_1_16=1 terms_17_48=0 terms_49plus=0 terms_max=1'%r)
    lines.append('PARSE_SECONDS 0.000001')
    for r in (0,1):
        lines.append('VERDICT root=%d excluded_noai=0 legacy0_candidate0=1 legacy0_candidate1=0 legacy1_candidate0=0 legacy1_candidate1=0'%r)
        for b in range(5):
            for mode in ('legacy','candidate'):
                lines.append('BATCH root=%d batch=%d mode=%s seconds=0.000001 repeats=100'%(r,b,mode))
    lines.append('MAXRSS_KIB 100')
    return ('\n'.join(lines)+'\n').encode('ascii')
raw=valid_output(); lines,samples=m.validate_output(raw,0,(1,1)); assert len(lines)==27 and len(samples[0]['legacy'])==5
stopped(lambda _s:m.validate_output(raw+secret.encode(),0,(1,1)),'OUTPUT','FORMAT')
stopped(lambda _s:m.validate_output(b'x'*m.MAX_OUTPUT,0,(1,1)),'OUTPUT','CAP')
stopped(lambda _s:m.validate_output(raw,m.MAX_OUTPUT,(1,1)),'OUTPUT','CAP')
stopped(lambda _s:m.validate_output(raw.replace(b'MAXRSS_KIB 100',b'MAXRSS_KIB 65537'),0,(1,1)),'RSS','CAP')
stopped(lambda _s:m.validate_output(raw.replace(b'VERDICT root=1',b'VERDICT root=0'),0,(1,1)),'OUTPUT','COUNT')
stopped(lambda _s:m.validate_output(raw.replace(b'legacy0_candidate0=1',b'legacy0_candidate0=2',1),0,(1,1)),'OUTPUT','COUNT')

# Exercise benchmark ownership and child-state behavior with fake Popen only.
class FakeProc:
    def __init__(self, mode, **kwargs):
        self.mode=mode; self.returncode=1 if mode=='nonzero' else 0; self.killed=False; self.calls=0
        if mode=='cap': kwargs['stdout'].write(b'X'*m.MAX_OUTPUT); kwargs['stdout'].flush()
    def communicate(self, input=None, timeout=None):
        self.calls+=1
        if self.mode=='timeout' and self.calls==1: raise subprocess.TimeoutExpired(secret,timeout,output=secret,stderr=secret)
        return None,None
    def kill(self): self.killed=True

with tempfile.TemporaryDirectory(prefix='synthetic-stream-diagnostic.') as d:
    def do(mode,state):
        holder=[]
        def popen(*args,**kwargs):
            if mode=='launch': raise OSError(secret)
            obj=FakeProc(mode,**kwargs); holder.append(obj); return obj
        try: return m.benchmark('unused',b'',pathlib.Path(d),state,popen=popen)
        finally:
            if mode=='timeout' and holder: assert holder[0].killed and holder[0].calls==2
    for mode,phase,reason,child in [('launch','CHILD','IO','UNKNOWN'),('timeout','CHILD','TIMEOUT','YES'),('nonzero','CHILD','NONZERO','YES'),('cap','OUTPUT','CAP','YES')]:
        stopped(lambda s,mode=mode:do(mode,s),phase,reason,child)
print('PASS synthetic phase/reason redaction, parser, collector mapping, frames, output caps, child timeout/nonzero/launch, RSS and counters')

# Exercise the real run() orchestration using a fully synthetic repository and
# injected collector/compiler/benchmark. No user library or corpus is accessed.
import hashlib
import types
from unittest import mock

with tempfile.TemporaryDirectory(prefix='synthetic-stream-workflow.') as d:
    base=pathlib.Path(d)
    for name,text in [('game/content.c','content'),('game/apps_field.c','field')]:
        path=base/name;path.parent.mkdir(parents=True,exist_ok=True);path.write_text(text)
    tokens=['A'*407]+['X']*71+['2009','NotAI']
    synthetic_filter='|'.join(tokens)
    assert len(synthetic_filter)==560 and len(tokens)==74
    evidence=base/'evidence/an2/player_pit_request_input_20261231.md';evidence.parent.mkdir(parents=True)
    evidence.write_text('-CURNT Allowed Vehicles="'+synthetic_filter+'"\n')
    payload=b'Classes=synthetic\n'; framed=m.frame(payload); digest='a'*64
    source_names=['game/content.c','game/apps_field.c','evidence/an2/player_pit_request_input_20261231.md']
    state={'failure':None}
    def collect(path,suffix):
        if state['failure']==('collect',path): raise RuntimeError('entry changed before read')
        if state['failure']==('malicious',path): raise RuntimeError(secret)
        if state['failure']==('frame',path): return m.frame(b'A\0B'),1,0,len(payload),digest
        if state['failure']==('pin',path): return framed,2,0,len(payload),digest
        return framed,1,0,len(payload),digest
    guard=types.SimpleNamespace(collect=collect,extract=lambda text,marker:'/* synthetic */')
    def compile_ok(*args,**kwargs): return None
    def fake_benchmark(exe,body,folder,child):
        child[0]='YES'
        if state['failure']=='child_timeout': m.fail('CHILD','TIMEOUT')
        if state['failure']=='child_nonzero': m.fail('CHILD','NONZERO')
        if state['failure']=='output': return raw+secret.encode(),0
        if state['failure']=='rss': return raw.replace(b'MAXRSS_KIB 100',b'MAXRSS_KIB 65537'),0
        return raw,0
    args=['--gtr2-root','root_g','--rf1-root','root_r']
    expected={'gtr2':(1,len(payload),digest),'rf1':(1,len(payload),digest)}
    digest_filter=hashlib.sha256((synthetic_filter+' !NO_AI').encode('ascii')).hexdigest()
    with mock.patch.object(m,'ROOT',base), mock.patch.object(m,'SOURCES',source_names), \
         mock.patch.object(m,'EXPECTED',expected), mock.patch.object(m,'FILTER_HASH',digest_filter), \
         mock.patch.object(m.importlib,'import_module',return_value=guard), \
         mock.patch.object(m.subprocess,'run',side_effect=compile_ok), \
         mock.patch.object(m,'benchmark',side_effect=fake_benchmark):
        rc,out,err=capture(lambda:m.entry(args))
        assert rc==0 and not err and out.startswith('METADATA ') and 'SUMMARY root=1' in out
        for failure,phase,reason,child in [
            (('collect','root_g'),'GTR2_COLLECT','CHANGED','NO'),
            (('malicious','root_g'),'GTR2_COLLECT','UNKNOWN','NO'),
            (('pin','root_g'),'GTR2_PIN','MISMATCH','NO'),
            (('frame','root_g'),'GTR2_FRAME','NUL','NO'),
            (('collect','root_r'),'RF1_COLLECT','CHANGED','NO'),
            (('pin','root_r'),'RF1_PIN','MISMATCH','NO'),
            (('frame','root_r'),'RF1_FRAME','NUL','NO'),
            ('child_timeout','CHILD','TIMEOUT','YES'),
            ('child_nonzero','CHILD','NONZERO','YES'),
            ('output','OUTPUT','FORMAT','YES'),
            ('rss','RSS','CAP','YES')]:
            state['failure']=failure
            rc,out,err=capture(lambda:m.entry(args))
            assert rc==2 and not out and err=='STOP phase=%s reason=%s child_started=%s\n'%(phase,reason,child), (failure,rc,out,err)
        state['failure']=None
        with mock.patch.object(m,'FILTER_HASH','0'*64):
            rc,out,err=capture(lambda:m.entry(args))
            assert rc==2 and not out and err=='STOP phase=FILTER_PIN reason=MISMATCH child_started=NO\n'
        with mock.patch.object(m.subprocess,'run',side_effect=subprocess.CalledProcessError(1,secret,stderr=secret)):
            rc,out,err=capture(lambda:m.entry(args))
            assert rc==2 and not out and err=='STOP phase=COMPILE reason=NONZERO child_started=NO\n'
        real_digest=m.digest_sources; calls=[0]
        def drifting():
            calls[0]+=1
            value=real_digest()
            if calls[0]>1:value['game/content.c']='0'*64
            return value
        with mock.patch.object(m,'digest_sources',side_effect=drifting):
            rc,out,err=capture(lambda:m.entry(args))
            assert rc==2 and not out and err=='STOP phase=SOURCE_RECHECK reason=MISMATCH child_started=YES\n'
print('PASS synthetic end-to-end stage, pin, framing, timeout, RSS, output and source-drift routing; no corpus access')

# Exercise the existing collector on only secure synthetic temporary files.
# The injected stability changes model races without touching the real corpus.
import sys
sys.path.insert(0,str(root/'tools'))
import veh_guard_census as actual_guard
with tempfile.TemporaryDirectory(prefix='synthetic-guard.') as d:
    folder=pathlib.Path(d); (folder/'a.car').write_bytes(b'Classes=synthetic\n')
    (folder/'link.car').symlink_to(folder/'a.car')
    old_file,old_bytes=actual_guard.MAX_FILE,actual_guard.MAX_BYTES
    actual_guard.MAX_FILE=m.MAX_READ-1;actual_guard.MAX_BYTES=m.MAX_BYTES-m.MAX_READ
    try:
        frames,count,skipped,size,_=actual_guard.collect(folder,'.car')
        assert count==1 and skipped==1 and size==len(b'Classes=synthetic\n')
        m.validate_frames(frames,count,'GTR2_FRAME')
        (folder/'large.car').write_bytes(b'x'*m.MAX_READ)
        stopped(lambda _s:m.call('GTR2_COLLECT',lambda:actual_guard.collect(folder,'.car')),'GTR2_COLLECT','SIZE')
        (folder/'large.car').unlink()
        real_stable=actual_guard.stable; calls=[0]
        def changed(st):
            calls[0]+=1
            result=real_stable(st)
            return result[:-1]+(result[-1]+1,) if calls[0]==2 else result
        with mock.patch.object(actual_guard,'stable',side_effect=changed):
            stopped(lambda _s:m.call('GTR2_COLLECT',lambda:actual_guard.collect(folder,'.car')),'GTR2_COLLECT','CHANGED')
        calls[0]=0
        def changed_after(st):
            calls[0]+=1
            result=real_stable(st)
            return result[:-1]+(result[-1]+1,) if calls[0]==3 else result
        with mock.patch.object(actual_guard,'stable',side_effect=changed_after):
            stopped(lambda _s:m.call('GTR2_COLLECT',lambda:actual_guard.collect(folder,'.car')),'GTR2_COLLECT','CHANGED')
        actual_guard.MAX_BYTES=1
        stopped(lambda _s:m.call('GTR2_COLLECT',lambda:actual_guard.collect(folder,'.car')),'GTR2_COLLECT','BUDGET')
    finally:
        actual_guard.MAX_FILE=old_file;actual_guard.MAX_BYTES=old_bytes

# A disposable real synthetic child writes beyond the cap. Nothing from its
# output is forwarded, and only this owned direct child is started.
with tempfile.TemporaryDirectory(prefix='synthetic-output-cap.') as d:
    folder=pathlib.Path(d); child=folder/'writer'
    child.write_text('#!'+sys.executable+'\nimport os\nos.write(1, b"Z" * 131072)\n')
    child.chmod(0o700)
    stopped(lambda s:m.benchmark(child,b'',folder,s),'OUTPUT','CAP','YES')
print('PASS synthetic no-follow/size/stability/budget controls and real owned output-cap child; no corpus access')

# Negative controls document why the real corpus entry point is disabled.
class PartialBrokenOutput:
    def __init__(self): self.delivered=''
    def write(self, value):
        self.delivered += value[:3]
        raise BrokenPipeError('synthetic transport failure')
    def flush(self): pass
partial=PartialBrokenOutput()
try:
    with contextlib.redirect_stdout(partial):
        m.entry([],run_fn=lambda _args,_state:'AGGREGATE_SYNTHETIC_OUTPUT')
except BrokenPipeError:
    pass
else:
    raise AssertionError('broken transport was unexpectedly handled')
assert partial.delivered == 'AGG'

class WouldBlockAfterKill(Exception): pass
class TimeoutThenUnbounded:
    def __init__(self): self.calls=0;self.killed=False
    def communicate(self,input=None,timeout=None):
        self.calls+=1
        if self.calls==1: raise subprocess.TimeoutExpired('synthetic',timeout)
        assert timeout is None
        raise WouldBlockAfterKill()
    def kill(self): self.killed=True
with tempfile.TemporaryDirectory(prefix='synthetic-unbounded-wait.') as d:
    proc=TimeoutThenUnbounded()
    try: m.benchmark('unused',b'',pathlib.Path(d),['NO'],popen=lambda *a,**kw:proc)
    except WouldBlockAfterKill: pass
    else: raise AssertionError('unbounded follow-up wait was not observed')
    assert proc.killed and proc.calls==2

gate=subprocess.run([sys.executable,str(root/'tests/test_rfm_stream_filter_corpus.py'),
                     '--gtr2-root',secret,'--rf1-root',secret],capture_output=True,text=True,timeout=5)
assert gate.returncode==2 and not gate.stdout
assert gate.stderr=='STOP phase=CHILD reason=UNAVAILABLE child_started=NO\n' and secret not in gate.stderr
print('PASS synthetic negative controls: partial output and unbounded post-kill wait; corpus entry fails closed')
