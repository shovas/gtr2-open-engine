#!/usr/bin/env python3
"""Production settings/profile/shared writer with POSIX failure injection."""
import pathlib,subprocess,tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
with tempfile.TemporaryDirectory(prefix='options-migration.') as tmp:
    root=pathlib.Path(tmp)
    exe=root/'test'
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),str(repo/'tests/test_options_migration_failure.c'),str(repo/'game/settings.c'),str(repo/'game/profile.c'),str(repo/'game/fsutil.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-Wl,--wrap=find_ci','-Wl,--wrap=read_file','-lm','-o',str(exe)],check=True)
    for case,initial in (('port','failure-retry'),('empty','failure-retry'),('port','normal'),('empty','normal')):
        fixture=root/(case+'-'+initial);d=fixture/'UserData'/'alice';d.mkdir(parents=True)
        (d/'alice.plr').write_text('[ DRIVER ]\nFoo="1"\n')
        (d/'rfvita_options.ini').write_text('Foo="2"\n'+('~Occlusion Culling="0"\n' if case=='port' else ''))
        subprocess.run([str(exe),str(fixture),initial,case],check=True)
        subprocess.run([str(exe),str(fixture),'reopen',case],check=True)
