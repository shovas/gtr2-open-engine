#!/usr/bin/env python3
"""Validate census accounting and symlink skipping using synthetic vehicle files."""
import json
import pathlib
import subprocess
import tempfile

repo=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='veh-census-test.') as tmp:
    root=pathlib.Path(tmp);g=root/'g';r=root/'r';other=root/'other'
    g.mkdir();r.mkdir();other.mkdir()
    (g/'one.CAR').write_bytes(b'HDVehicle=good\nHeadPhysics=good\n//'+b'x'*256+b'\n\0hidden')
    (g/'two.car').write_bytes(b'Upgrades='+b'x'*64+b'\n')
    (r/'one.VEH').write_bytes(b'HDVehicle=good\nHeadPhysics=good\nUpgrades=good\n')
    (other/'notread.car').write_bytes(b'HDVehicle=bad\n')
    (g/'alias').symlink_to(other,target_is_directory=True)
    (g/'alias.car').symlink_to(other/'notread.car')
    p=subprocess.run(['python3',str(repo/'tools/veh_guard_census.py'),'--gtr2-root',str(g),'--rf1-root',str(r)],stdout=subprocess.PIPE,check=True,text=True)
    result=json.loads(p.stdout);a=result['gtr2'];b=result['rf1']
    assert a['files']==2 and a['symlinks_skipped']==2 and b['files']==1
    assert a['cap768']['line_clipped']==1 and a['cap768']['embedded_nul']==1
    assert a['cap768']['upgrades_value_clipped']==1 and a['cap768']['upgrades_missing']==1
    assert a['legacy_precondition_suppressed']=={'hdv_768':1,'upgrade_768':1,'head_256':1}
    assert not any(b['legacy_precondition_suppressed'].values())
    print('vehicle guard census: synthetic accounting ok')
