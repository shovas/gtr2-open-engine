#!/usr/bin/env python3
"""Build production spinner body + production profile.c with POSIX seams."""
import os, pathlib, subprocess, tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
source=pathlib.Path(os.environ.get('PROFILE_SPINNER_SOURCE', repo/'game/apps_widgets.c')).read_text()
start=source.index('static void profile_spin_step(const char *kind, int dir) {')
end=source.index('\n}\n',start)+3
shim=r'''
#define _DEFAULT_SOURCE
#include "plat.h"
#include <dirent.h>
#include <string.h>
#include <stdio.h>
static DIR *dirs[64];
int plat_dir_open(const char *p) {int i;for(i=0;i<64&&dirs[i];i++);if(i==64)return -1;dirs[i]=opendir(p);return dirs[i]?i:-1;}
int plat_dir_read(int fd,PlatDirEntry *out) {struct dirent *e;if(fd<0||fd>=64||!dirs[fd])return -1;e=readdir(dirs[fd]);if(!e)return 0;memset(out,0,sizeof(*out));snprintf(out->name,sizeof(out->name),"%s",e->d_name);out->st.is_dir=e->d_type==DT_DIR;return 1;}
int plat_dir_close(int fd) {int r=closedir(dirs[fd]);dirs[fd]=0;return r;}
'''
with tempfile.TemporaryDirectory(prefix='profile-spinner.') as td:
    root=pathlib.Path(td);(root/'profile_spin_body.inc').write_text(source[start:end]);(root/'dir_shim.c').write_text(shim)
    exe=root/'test'
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),'-I'+str(root),str(repo/'tests/test_profile_spinner.c'),str(repo/'game/profile.c'),str(repo/'game/common.c'),str(repo/'tests/opponent_filter_file_shim.c'),str(root/'dir_shim.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
    for length in (48,55,59):
        longname='b'+'q'*(length-1)
        for mode,names in [('many',['a',longname,'z']),('single',[longname]),('empty',[])]:
            fixture=root/(mode+str(length))
            (fixture/'UserData').mkdir(parents=True)
            expected={}
            for name in names:
                d=fixture/'UserData'/name;d.mkdir();p=d/(name+'.plr');p.write_text('[ DRIVER ]\nValue="fixture"\n');expected[p]=p.read_bytes()
            subprocess.run([str(exe),str(fixture),mode,str(length)],check=True)
            assert all(p.read_bytes()==data for p,data in expected.items())
