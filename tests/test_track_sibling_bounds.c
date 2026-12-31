/* SPDX-License-Identifier: MPL-2.0 */
#include "common.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int calls, found;
static char seen_dir[PATH_CAP], seen_name[96];
void str_copy(char *out,size_t cap,const char *s) {if(cap) snprintf(out,cap,"%s",s);}
static void parent_of(const char *path,char *out,size_t cap) {
    const char *slash=strrchr(path,'/');size_t n=slash?(size_t)(slash-path):0;
    assert(n<cap);memmove(out,path,n);out[n]=0;
}
static int find_ci(const char *dir,const char *name,char *out,size_t cap) {
    calls++;snprintf(seen_dir,sizeof(seen_dir),"%s",dir);snprintf(seen_name,sizeof(seen_name),"%s",name);
    if (!found || !cap) return 0;
    snprintf(out,cap,"resolved");return 1;
}
#include "sibling.inc"
static void reset(void) {calls=0;found=1;seen_dir[0]=seen_name[0]=0;}
int main(void) {
    char path[512],out[512],stem[100];
    reset();assert(sibling("tracks/main.gdb",".aiw",out,sizeof(out)));
    assert(calls==1&&!strcmp(seen_dir,"tracks")&&!strcmp(seen_name,"main.aiw"));
    reset();assert(sibling("tracks/main.gdb",".scn",out,sizeof(out))&&!strcmp(seen_name,"main.scn"));
    reset();assert(sibling("tracks/main.gdb",".trk",out,sizeof(out))&&!strcmp(seen_name,"main.trk"));
    reset();assert(sibling("tracks/nodot",".aiw",out,sizeof(out))&&!strcmp(seen_name,"nodot.aiw"));
    reset();assert(sibling("tracks/a.b.gdb",".scn",out,sizeof(out))&&!strcmp(seen_name,"a.b.scn"));
    memset(stem,'a',91);stem[91]=0;snprintf(path,sizeof(path),"tracks/%s.gdb",stem);
    reset();if (!getenv("ONLY_DECOY")) assert(sibling(path,".aiw",out,sizeof(out))&&strlen(seen_name)==95);
    stem[91]='a';stem[92]=0;snprintf(path,sizeof(path),"tracks/%s.gdb",stem);
    reset();strcpy(out,"sentinel");assert(!sibling(path,".aiw",out,sizeof(out))&&!calls&&!strcmp(out,"sentinel"));
    memset(stem,'x',80);stem[80]=0;snprintf(path,sizeof(path),"tracks/%s.middlemiddlemiddlemiddle.gdb",stem);
    reset();strcpy(out,"sentinel");assert(!sibling(path,".aiw",out,sizeof(out))&&!calls&&!strcmp(out,"sentinel"));
    reset();found=0;strcpy(out,"sentinel");assert(!sibling("tracks/main.gdb",".aiw",out,sizeof(out))&&calls==1&&!strcmp(out,"sentinel"));
    reset();strcpy(out,"tracks/main.gdb");assert(sibling(out,".aiw",out,sizeof(out))&&!strcmp(seen_dir,"tracks")&&!strcmp(seen_name,"main.aiw"));
    reset();strcpy(out,".aiw");assert(sibling("tracks/main.gdb",out,out,sizeof(out))&&!strcmp(seen_name,"main.aiw"));
    reset();out[0]='X';assert(!sibling("tracks/main.gdb",".aiw",out,0)&&out[0]=='X');
    puts("track sibling bounds: ok");return 0;
}
