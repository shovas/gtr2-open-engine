#!/usr/bin/env python3
"""Exercise production scanner and opener with disposable host files."""
import os, pathlib, subprocess, tempfile
repo=pathlib.Path(__file__).resolve().parent.parent
profile=pathlib.Path(os.environ.get('PROFILE_TEST_SOURCE', repo/'game/profile.c'))
shim=r'''
#define _DEFAULT_SOURCE
#include "plat.h"
#include <dirent.h>
#include <string.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdint.h>
int profile_test_scans;
static DIR *dirs[64];
int plat_dir_open(const char *p) {int i;profile_test_scans++;for(i=0;i<64&&dirs[i];i++);if(i==64)return -1;dirs[i]=opendir(p);return dirs[i]?i:-1;}
int plat_dir_read(int fd,PlatDirEntry *out) {struct dirent *e;if(fd<0||fd>=64||!dirs[fd])return -1;e=readdir(dirs[fd]);if(!e)return 0;memset(out,0,sizeof(*out));snprintf(out->name,sizeof(out->name),"%s",e->d_name);out->st.is_dir=e->d_type==DT_DIR;return 1;}
int plat_dir_close(int fd) {int r=closedir(dirs[fd]);dirs[fd]=0;return r;}
void make_dirs(const char *p) {char b[1024],*q;snprintf(b,sizeof(b),"%s",p);for(q=b+1;*q;q++)if(*q=='/'){*q=0;mkdir(b,0700);*q='/';}mkdir(b,0700);}
uint64_t thread_now_us(void) {return 123;}
'''
with tempfile.TemporaryDirectory(prefix='profile-long-stems.') as td:
    root=pathlib.Path(td);(root/'dir_shim.c').write_text(shim)
    exe=root/'test'
    file_shim=(repo/'tests/opponent_filter_file_shim.c').read_text().replace('FILE *f = fopen(path, "wb");','FILE *f; profile_test_writes++; f = fopen(path, "wb");')
    (root/'file_shim.c').write_text('int profile_test_writes;\n'+file_shim)
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),str(repo/'tests/test_profile_long_stems.c'),str(profile),str(repo/'game/common.c'),str(root/'file_shim.c'),str(root/'dir_shim.c'),'-Wl,--gc-sections','-lm','-o',str(exe)],check=True)
    names=[('alex','.plr'),('b'*59,'.plr'),('c'*60,'.PlR'),('d'*63,'.PLR'),('x'*64,'.plr'),('DedicatedServer','.plr')]
    expected={}
    for name,ext in names:
        d=root/'UserData'/name;d.mkdir(parents=True);p=d/(name+ext);p.write_text('[ DRIVER ]\nValue="fixture"\n');expected[p]=p.read_bytes()
    subprocess.run([str(exe),str(root)],check=True)
    assert all(p.read_bytes()==data for p,data in expected.items())
