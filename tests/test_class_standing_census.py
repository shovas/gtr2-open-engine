#!/usr/bin/env python3
"""Synthetic collision and parser controls for the private census."""
import json,pathlib,subprocess,tempfile
root=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='class-census-fixture.') as d:
 p=pathlib.Path(d);a=p/'a';b=p/'b';a.mkdir();b.mkdir()
 (a/'one.car').write_bytes(b'Classes = "NO_AI|abcdefghijklmnoONE"\n')
 (a/'two.CAR').write_bytes(b'classes=abcdefghijklmnoTWO // comment\n')
 (a/'three.car').write_bytes(b'Classes="short"\nClasses="ignored"\n')
 (a/'empty.car').write_bytes(b'classes="NO_AI|*"\n')
 (a/'ignored.car').symlink_to(a/'one.car')
 (b/'one.VEH').write_bytes(b'Classes=short\n')
 cmd=['python3',str(root/'tools/class_standing_census.py'),'--gtr2-root',str(a),'--rf1-root',str(b)]
 r=subprocess.run(cmd,check=True,text=True,capture_output=True,timeout=20); data=json.loads(r.stdout)
 assert data['gtr2']['files']==4 and data['gtr2']['symlinks_skipped']==1 and data['gtr2']['empty_selected']==1
 assert data['gtr2']['distinct_nonempty_tokens']==3 and data['gtr2']['collision_group_count']==1
 assert data['gtr2']['collision_groups'][0]['distinct_tokens']==2 and data['gtr2']['collision_groups'][0]['file_count']==2
 assert data['rf1']['files']==1 and data['rf1']['collision_group_count']==0
 assert 'abcdefghijklmno' not in r.stdout and 'one.car' not in r.stdout
 (a/'bad.car').write_bytes(b'\x0f\xb1\xff\xff'+b'\0'*20)
 r=subprocess.run(cmd,text=True,capture_output=True,timeout=20)
 assert r.returncode!=0 and not r.stdout
 print('PASS synthetic class census collision, first-key, flags, symlink, encoded stop')
