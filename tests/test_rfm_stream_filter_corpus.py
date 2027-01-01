#!/usr/bin/env python3
"""STOP: do not run on corpus until deadline and output transport are resolved.

Synthetic diagnostics only. A timed-out child's post-kill wait is unbounded,
and a broken stdout transport can expose partial output and a traceback.
"""
import argparse
import hashlib
import importlib
import json
import os
import pathlib
import re
import resource
import statistics
import struct
import subprocess
import sys
import tempfile
import time

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
MAX_READ = 256 * 1024
MAX_OUTPUT = 64 * 1024  # each of stdout and stderr, enforced in benchmark child
MAX_BYTES = 8 * 1024 * 1024
PHASES = {'ARGS', 'SOURCE_PIN', 'FILTER_PIN', 'COMPILE', 'GTR2_COLLECT', 'GTR2_PIN', 'GTR2_FRAME',
          'RF1_COLLECT', 'RF1_PIN', 'RF1_FRAME', 'CHILD', 'OUTPUT', 'RSS', 'SOURCE_RECHECK', 'UNKNOWN'}
REASONS = {'INVALID', 'IO', 'MISMATCH', 'TYPE', 'SIZE', 'CHANGED', 'JCA', 'BUDGET', 'FRAME', 'NUL',
           'TIMEOUT', 'NONZERO', 'CAP', 'FORMAT', 'COUNT', 'UNAVAILABLE', 'UNKNOWN'}
COLLECT_ERRORS = {'root is not a directory': 'TYPE', 'directory type changed': 'CHANGED',
                  'eligible entry is not regular': 'TYPE', 'per-file read budget exceeded': 'SIZE',
                  'entry changed before read': 'CHANGED', 'file changed or short read': 'CHANGED',
                  'JCA encoded file needs a real decoder': 'JCA', 'aggregate read budget exceeded': 'BUDGET'}
SOURCES = ['game/content.c','game/content.h','game/apps_field.c','game/rfm.c','game/rfm.h',
           'game/common.c','game/common.h','tools/veh_guard_census.py',
           'evidence/an2/player_pit_request_input_20261231.md','tests/rfm_stream_filter_prototype.c',
           'tests/rfm_stream_filter_corpus.c','tests/test_rfm_stream_filter_corpus.py']
EXPECTED = {'gtr2': (145,283173,'9b0e69d2e450cf819d4748f32deab023ede99f08c03d68cdf52e974f862f07f2'),
            'rf1': (272,504750,'11f80142db5bef6e4dfe3d5e0fa21c4c0c86c48518de51c4ddb80fcd76b6f59')}
FILTER_HASH = '2319b1a02fa892011fbc2c15cf8996426b03dc1f244c309a481db1cc28745e0d'

class Stop(Exception):
    def __init__(self, phase, reason):
        self.phase = phase if phase in PHASES else 'UNKNOWN'
        self.reason = reason if reason in REASONS else 'UNKNOWN'
        super().__init__()

class SafeParser(argparse.ArgumentParser):
    def error(self, message):
        raise Stop('ARGS', 'INVALID')

def fail(phase, reason):
    raise Stop(phase, reason)

def call(phase, operation):
    try:
        return operation()
    except Stop:
        raise
    except subprocess.TimeoutExpired:
        fail(phase, 'TIMEOUT')
    except subprocess.CalledProcessError:
        fail(phase, 'NONZERO')
    except OSError:
        fail(phase, 'IO')
    except RuntimeError as exc:
        # Compare only to constant collector messages; never emit str(exc).
        reason = COLLECT_ERRORS.get(str(exc), 'UNKNOWN') if phase.endswith('_COLLECT') else 'UNKNOWN'
        fail(phase, reason)
    except Exception:
        fail(phase, 'UNKNOWN')

def frame(data):
    return struct.pack('<I', len(data)) + data

def validate_frames(frames, count, phase):
    at = 0
    for _ in range(count):
        if at + 4 > len(frames): fail(phase, 'FRAME')
        n = struct.unpack_from('<I', frames, at)[0]; at += 4
        if not n or n > MAX_READ or at + n > len(frames): fail(phase, 'FRAME')
        if b'\0' in frames[at:at+n]: fail(phase, 'NUL')
        at += n
    if at != len(frames): fail(phase, 'FRAME')

def validate_output(raw, stderr_size, expected_counts):
    if len(raw) >= MAX_OUTPUT or stderr_size >= MAX_OUTPUT: fail('OUTPUT', 'CAP')
    try:
        lines = raw.decode('ascii').splitlines()
    except UnicodeDecodeError:
        fail('OUTPUT', 'FORMAT')
    patterns = [r'SELFTEST first_missing_duplicate=pass 48_49=pass no_ai=pass malformed=pass allocator_fault=pass',
                r'DIST root=[01] files=[0-9]{1,6} len_0=[0-9]{1,6} len_1_63=[0-9]{1,6} len_64_255=[0-9]{1,6} len_256plus=[0-9]{1,6} len_max=[0-9]{1,6} terms_0=[0-9]{1,6} terms_1_16=[0-9]{1,6} terms_17_48=[0-9]{1,6} terms_49plus=[0-9]{1,6} terms_max=[0-9]{1,6}',
                r'PARSE_SECONDS [0-9]{1,3}\.[0-9]{6}',
                r'VERDICT root=[01] excluded_noai=[0-9]{1,6} legacy0_candidate0=[0-9]{1,6} legacy0_candidate1=[0-9]{1,6} legacy1_candidate0=[0-9]{1,6} legacy1_candidate1=[0-9]{1,6}',
                r'BATCH root=[01] batch=[0-4] mode=(?:legacy|candidate) seconds=[0-9]{1,3}\.[0-9]{6} repeats=100',
                r'MAXRSS_KIB [0-9]{1,6}']
    if any(not any(re.fullmatch(p, line) for p in patterns) for line in lines): fail('OUTPUT', 'FORMAT')
    if sum(x.startswith('SELFTEST ') for x in lines) != 1 or sum(x.startswith('DIST ') for x in lines) != 2 or sum(x.startswith('VERDICT ') for x in lines) != 2 or sum(x.startswith('PARSE_SECONDS ') for x in lines) != 1:
        fail('OUTPUT', 'COUNT')
    for prefix, fields in [('DIST', ('len_0','len_1_63','len_64_255','len_256plus')),
                           ('VERDICT', ('excluded_noai','legacy0_candidate0','legacy0_candidate1','legacy1_candidate0','legacy1_candidate1'))]:
        roots = set()
        for line in (x for x in lines if x.startswith(prefix+' ')):
            record = dict(x.split('=',1) for x in line.split()[1:])
            root = int(record['root']); roots.add(root)
            if sum(int(record[k]) for k in fields) != expected_counts[root]: fail('OUTPUT', 'COUNT')
            if prefix == 'DIST':
                if int(record['files']) != expected_counts[root] or sum(int(record[k]) for k in ('terms_0','terms_1_16','terms_17_48','terms_49plus')) != expected_counts[root]: fail('OUTPUT', 'COUNT')
                if int(record['len_max']) > MAX_READ or int(record['terms_max']) > MAX_READ: fail('OUTPUT', 'COUNT')
        if roots != {0,1}: fail('OUTPUT', 'COUNT')
    batches = [x for x in lines if x.startswith('BATCH ')]
    if len(batches) != 20: fail('OUTPUT', 'COUNT')
    samples = {i: {mode: [] for mode in ('legacy','candidate')} for i in (0,1)}
    seen = set()
    for line in batches:
        fields = dict(x.split('=',1) for x in line.split()[1:])
        key = (int(fields['root']), int(fields['batch']), fields['mode'])
        if key in seen: fail('OUTPUT', 'COUNT')
        seen.add(key)
        samples[key[0]][key[2]].append(float(fields['seconds']))
    if len(seen) != 20 or any(len(v) != 5 for group in samples.values() for v in group.values()): fail('OUTPUT', 'COUNT')
    rss = [int(x.split()[1]) for x in lines if x.startswith('MAXRSS_KIB ')]
    if len(rss) != 1: fail('RSS', 'COUNT')
    if rss[0] > 65536: fail('RSS', 'CAP')
    return lines, samples

def digest_sources():
    return {name: hashlib.sha256((ROOT/name).read_bytes()).hexdigest() for name in SOURCES}

def benchmark(exe, payload, folder, child_state, popen=subprocess.Popen):
    def limits():
        resource.setrlimit(resource.RLIMIT_AS, (64*1024*1024, 64*1024*1024))
        resource.setrlimit(resource.RLIMIT_FSIZE, (MAX_OUTPUT, MAX_OUTPUT))
    env = os.environ.copy(); env['LC_ALL'] = 'C'
    # Separate, kernel-size-limited files prevent unbounded in-memory pipe output.
    with tempfile.TemporaryFile(dir=folder) as out, tempfile.TemporaryFile(dir=folder) as err:
        child_state[0] = 'UNKNOWN'
        try:
            proc = popen([str(exe)], stdin=subprocess.PIPE, stdout=out, stderr=err, preexec_fn=limits, env=env)
        except OSError:
            fail('CHILD', 'IO')
        except Exception:
            fail('CHILD', 'UNKNOWN')
        child_state[0] = 'YES'
        try:
            proc.communicate(input=payload, timeout=30)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.communicate()
            fail('CHILD', 'TIMEOUT')
        except BaseException:
            proc.kill()
            proc.communicate()
            raise
        out_size = os.fstat(out.fileno()).st_size
        err_size = os.fstat(err.fileno()).st_size
        if out_size >= MAX_OUTPUT or err_size >= MAX_OUTPUT: fail('OUTPUT', 'CAP')
        if proc.returncode != 0: fail('CHILD', 'NONZERO')
        out.seek(0)
        return out.read(MAX_OUTPUT), err_size

def run(argv, child_state):
    ap = SafeParser(add_help=False)
    ap.add_argument('--gtr2-root', required=True); ap.add_argument('--rf1-root', required=True)
    args = call('ARGS', lambda: ap.parse_args(argv))
    if sys.byteorder != 'little': fail('SOURCE_PIN', 'UNAVAILABLE')
    source_hash = call('SOURCE_PIN', digest_sources)
    guard = call('SOURCE_PIN', lambda: importlib.import_module('veh_guard_census'))
    # collect attempts MAX_FILE+1 bytes, so cap its eligibility conservatively.
    guard.MAX_FILE = MAX_READ - 1
    guard.MAX_BYTES = MAX_BYTES - MAX_READ
    text = call('FILTER_PIN', lambda: (ROOT/'evidence/an2/player_pit_request_input_20261231.md').read_text())
    m = re.search(r'-CURNT Allowed Vehicles="([^"\r\n]+)"', text)
    if not m: fail('FILTER_PIN', 'MISMATCH')
    retained = call('FILTER_PIN', lambda: m.group(1).encode('ascii'))
    words = [x for x in retained.split(b'|') if x]
    if len(retained) != 560 or len(words) != 74 or words[-2:] != [b'2009',b'NotAI']: fail('FILTER_PIN', 'MISMATCH')
    filters = [retained + b' !NO_AI', b'* !NO_AI']
    if hashlib.sha256(filters[0]).hexdigest() != FILTER_HASH: fail('FILTER_PIN', 'MISMATCH')
    def get_bodies():
        content=(ROOT/'game/content.c').read_text(); field=(ROOT/'game/apps_field.c').read_text()
        return guard.extract(content,'static void read_keys(')+'\n'+guard.extract(field,'static int has_no_ai(')
    bodies = call('SOURCE_PIN', get_bodies)
    workdir = call('COMPILE', lambda: tempfile.TemporaryDirectory(prefix='matcher-corpus.'))
    with workdir as d:
        p=pathlib.Path(d); call('COMPILE', lambda: (p/'corpus_bodies.inc').write_text(bodies)); exe=p/'bench'
        call('COMPILE', lambda: subprocess.run(['cc','-std=c99','-O2','-ffunction-sections','-fdata-sections',
             '-I'+str(ROOT/'game'),'-I'+str(p),str(ROOT/'tests/rfm_stream_filter_corpus.c'),
             str(ROOT/'game/common.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True,timeout=30,
             stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL))
        traversal=time.monotonic(); parts=[]; meta={}
        for i,(label,path,suffix) in enumerate([('gtr2',args.gtr2_root,'.car'),('rf1',args.rf1_root,'.veh')]):
            phase=label.upper()
            frames,count,skipped,size,digest = call(phase+'_COLLECT', lambda: guard.collect(path,suffix))
            if (count,size,digest) != EXPECTED[label]: fail(phase+'_PIN', 'MISMATCH')
            validate_frames(frames,count,phase+'_FRAME')
            parts.append(frame(filters[i])+struct.pack('<I',count)+frames)
            meta[label]={'files':count,'bytes':size,'symlinks_skipped':skipped,'reads_failed':0,
                         'relative_paths_and_contents_sha256':digest,'filter_bytes':len(filters[i]),
                         'filter_sha256':hashlib.sha256(filters[i]).hexdigest()}
        traversal_seconds=time.monotonic()-traversal
        start=time.monotonic()
        raw,err_size=call('CHILD',lambda:benchmark(exe,b''.join(parts),p,child_state))
        elapsed=time.monotonic()-start
        lines,samples=call('OUTPUT',lambda:validate_output(raw,err_size,(meta['gtr2']['files'],meta['rf1']['files'])))
        if call('SOURCE_RECHECK',digest_sources) != source_hash: fail('SOURCE_RECHECK','MISMATCH')
        summaries=[]
        for root,groups in samples.items():
            a,b=groups['legacy'],groups['candidate']
            base=statistics.median(a)
            if base <= 0: fail('OUTPUT','FORMAT')
            summaries.append('SUMMARY root=%d legacy_median=%.6f legacy_range=%.6f..%.6f candidate_median=%.6f candidate_range=%.6f..%.6f ratio=%.4f' %
                (root,base,min(a),max(a),statistics.median(b),min(b),max(b),statistics.median(b)/base))
        # Build all output only after every check; failures never expose partial stdout.
        return '\n'.join(['METADATA '+json.dumps(meta,sort_keys=True), 'TRAVERSAL_SECONDS %.6f'%traversal_seconds,
                          'SOURCE_SHA256 '+json.dumps(source_hash,sort_keys=True), *lines,
                          'BENCH_WALL_SECONDS %.6f'%elapsed, *summaries])+'\n'

def entry(argv=None, run_fn=run):
    child_state=['NO']
    try:
        output=run_fn(argv,child_state)
    except Stop as exc:
        print('STOP phase=%s reason=%s child_started=%s' % (exc.phase,exc.reason,child_state[0]), file=sys.stderr)
        return 2
    except BaseException:
        print('STOP phase=UNKNOWN reason=UNKNOWN child_started=%s' % child_state[0], file=sys.stderr)
        return 2
    print(output,end='')
    return 0

if __name__ == '__main__':
    # Explicit fail-closed gate: synthetic tests import functions directly.
    print('STOP phase=CHILD reason=UNAVAILABLE child_started=NO', file=sys.stderr)
    sys.exit(2)
