#!/usr/bin/env python3
"""Exercise production settings load/save with path observation seams."""
import os
import pathlib
import subprocess
import tempfile
repo = pathlib.Path(__file__).resolve().parent.parent
source = (repo / 'tests/test_options_migration_failure.c').read_text()

def replace_function(text, signature, replacement):
    start = text.index(signature)
    brace = text.index('{', start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == '{': depth += 1
        elif text[i] == '}':
            depth -= 1
            if not depth: return text[:start] + replacement + text[i + 1:]
    raise ValueError(signature)

source = source[:source.index('int main(')]
source = source.replace('static int fail_profile, profile_failures;', 'static int fail_profile, profile_failures, lookups, reads, removes; static char last_read[512];')
source = replace_function(source, 'int __wrap_find_ci(', 'int __wrap_find_ci(const char *dir,const char *name,char *out,size_t cap) {(void)dir;(void)name;(void)out;(void)cap;lookups++;return 0;}')
source = replace_function(source, 'int __wrap_read_file(', 'int __wrap_read_file(const char *p,uint8_t **out,size_t *size) {(void)out;(void)size;reads++;snprintf(last_read,sizeof(last_read),"%s",p);return 0;}')
source = replace_function(source, 'int plat_remove(', 'int plat_remove(const char *p) {(void)p;removes++;return 0;}')
source += r'''
int main(void) {
 char root[600]; size_t n=511-strlen("/UserData/a/rfvita_options.ini");
 memset(root,'r',n);root[n]=0;
 settings_load(root,"a");
 if(lookups!=2 || reads!=1 || strlen(last_read)!=511) {fprintf(stderr,"FAIL exact fit %d %d %zu\n",lookups,reads,strlen(last_read));return 1;}
 root[n]='r';root[n+1]=0;lookups=reads=removes=0;
 settings_load(root,"a");settings_save();
 if(lookups||reads||removes) {fprintf(stderr,"FAIL options overflow %d %d %d\n",lookups,reads,removes);return 1;}
 memset(root,'r',511);root[511]=0;lookups=reads=removes=0;
 settings_load(root,"a");settings_save();
 if(lookups||reads||removes) {fprintf(stderr,"FAIL directory overflow %d %d %d\n",lookups,reads,removes);return 1;}
 lookups=reads=removes=0;settings_load("root","alice");
 if(lookups!=2||reads!=1||strcmp(last_read,"root/UserData/alice/rfvita_options.ini")) {fputs("FAIL normal path\n",stderr);return 1;}
 puts("PASS settings path truncation");return 0;
}
'''
with tempfile.TemporaryDirectory(prefix='settings-path.') as tmp:
    root = pathlib.Path(tmp)
    fixture = root / 'test.c'; fixture.write_text(source)
    exe = root / 'test'
    settings = os.environ.get('SETTINGS_SOURCE', str(repo / 'game/settings.c'))
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),str(fixture),settings,str(repo/'game/profile.c'),str(repo/'game/fsutil.c'),str(repo/'game/common.c'),'-Wl,--gc-sections','-Wl,--wrap=find_ci','-Wl,--wrap=read_file','-lm','-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
