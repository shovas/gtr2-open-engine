#!/usr/bin/env python3
"""Synthetic input and stop controls for the aggregate-only corpus adapter."""
import json,pathlib,subprocess,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='checked-corpus-test.') as d:
 p=pathlib.Path(d);a=p/'g';b=p/'r';a.mkdir();b.mkdir()
 (a/'a.car').write_bytes(b'Classes="FULL"\nClasses="NO_AI"\n')
 (a/'b.car').write_bytes(b'Classes="FULL,NO_AI"\n')
 (a/'c.car').write_bytes(b'Other=missing\n')
 (a/'skip.car').symlink_to(a/'a.car')
 (b/'a.veh').write_bytes(b'Classes="ordinary"\n')
 cmd=['python3',str(root/'tools/checked_matcher_corpus_cost.py'),'--gtr2-root',str(a),'--rf1-root',str(b)]
 r=subprocess.run(cmd,capture_output=True,text=True,timeout=30,check=True)
 meta=json.loads(r.stdout.splitlines()[0][len('METADATA '):])
 assert meta['gtr2']['files']==3 and meta['gtr2']['symlinks_skipped']==1
 assert 'SELFTEST first_missing_duplicate=pass 48_49=pass no_ai=pass malformed=pass checked_error=pass' in r.stdout
 assert 'VERDICT root=0 excluded_noai=1 legacy0_checked0=1 legacy0_checked1=0 legacy1_checked0=0 legacy1_checked1=1 checked_errors=0' in r.stdout
 assert all(x not in r.stdout for x in ('FULL','ordinary','a.car'))
 for content in (b'Classes="broken\n',b'Classes=bad\0x\n',b'\x0f\xb1\xff\xff'+b'\0'*20):
  (a/'bad.car').write_bytes(content);r=subprocess.run(cmd,capture_output=True,text=True,timeout=30)
  assert r.returncode!=0 and not r.stdout and r.stderr.startswith('STOP ') and 'bad.car' not in r.stderr
 (a/'bad.car').unlink()
 print('PASS synthetic first/missing/duplicate, term boundaries, NO_AI, checked error and sanitized stop cases')
