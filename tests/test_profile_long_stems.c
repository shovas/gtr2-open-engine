/* SPDX-License-Identifier: MPL-2.0 */
/* Real profile scan/open against a disposable POSIX fixture. */
#include "profile.h"
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
extern int profile_test_scans, profile_test_writes;

static void name_of(char *out, char c, size_t n) { memset(out, c, n); out[n]=0; }
static int present(const char *root, const char *name, const char *ext) {
    char path[1024]; int idx=profile_find(name);
    snprintf(path,sizeof(path),"%s/UserData/%s/%s%s",root,name,name,ext);
    if(idx<0 || strcmp(profile_name(idx),name) || strcmp(profile_path(idx),path)) {
        fprintf(stderr,"FAIL scan name length=%zu\n",strlen(name)); return 0;
    }
    if(!profile_open(root,name) || strcmp(profile_current(),name) || strcmp(profile_current_path(),path)) {
        fprintf(stderr,"FAIL open name length=%zu\n",strlen(name)); return 0;
    }
    return 1;
}
int main(int argc,char **argv) {
    char n59[64],n60[64],n63[64],n64[65],prefix[64];int i,j;
    if(argc!=2)return 2;
    name_of(n59,'b',59);name_of(n60,'c',60);name_of(n63,'d',63);name_of(n64,'x',64);name_of(prefix,'x',63);
    profile_scan(argv[1]);
    for(i=0;i<profile_count();i++)for(j=i+1;j<profile_count();j++)
        if(!strcasecmp(profile_name(i),profile_name(j))) {fputs("STOP ambiguous profile names\n",stderr);return 2;}
    if(!present(argv[1],"alex",".plr") || !present(argv[1],n59,".plr") ||
       !present(argv[1],n60,".PlR") || !present(argv[1],n63,".PLR"))return 1;
    if(profile_count()!=4) {fprintf(stderr,"FAIL expected 4 supported profiles, got %d\n",profile_count());return 1;}
    if(profile_find(prefix)>=0 || profile_find(n64)>=0 || profile_find("DedicatedServer")>=0 || profile_open(argv[1],n64) || profile_current()[0] || profile_current_path()[0]) {
        fputs("FAIL unsupported or dedicated name exposed\n",stderr);return 1;
    }
    {
        char invalid[65],valid[64],path[1024]; struct stat st;
        name_of(invalid,'y',64);name_of(valid,'e',63);
        profile_test_scans=profile_test_writes=0;
        if(profile_create(argv[1],invalid,"","","") != PROFILE_FAILED || profile_test_scans || profile_test_writes) {
            fputs("FAIL unsupported create performed scan or write\n",stderr);return 1;
        }
        snprintf(path,sizeof(path),"%s/UserData/%s",argv[1],invalid);
        if(stat(path,&st)==0) {fputs("FAIL unsupported create made directory\n",stderr);return 1;}
        if(profile_create(argv[1],valid,"","","") != PROFILE_CREATED || !profile_test_writes || !present(argv[1],valid,".PLR")) {
            fputs("FAIL supported 63-byte profile creation\n",stderr);return 1;
        }
        if(profile_create(argv[1],"newshort","","","") != PROFILE_CREATED || !present(argv[1],"newshort",".PLR")) {
            fputs("FAIL supported short profile creation\n",stderr);return 1;
        }
    }
    puts("PASS profile long stems and creation");return 0;
}
