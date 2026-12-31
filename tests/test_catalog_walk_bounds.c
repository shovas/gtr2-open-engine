/* SPDX-License-Identifier: MPL-2.0 */
#include "common.h"
#include "vehrefs.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char root[PATH_CAP], names[128];
static unsigned char dirs[5];
static FsStamp stamps[5];
static int lists, visits, normal;
static char seen[4][PATH_CAP], seenname[4][20];
static uint64_t seensize[4];
void *xmalloc(size_t size) { void *p=malloc(size); assert(p); return p; }
int str_eq(const char *a,const char *b) { return strcmp(a,b)==0; }
int fs_listing_stamps(const char *dir,const char **out,const unsigned char **is_dir,const FsStamp **outstamps) {
    lists++;
    if (normal) {
        if (!strcmp(dir,root)) {
            const char data[]="z\0sub\0";
            memcpy(names,data,sizeof(data));dirs[0]=0;dirs[1]=1;
            stamps[0].size=7;stamps[1].size=8;
            *out=names;*is_dir=dirs;*outstamps=stamps;return 2;
        }
        assert(!strcmp(dir,"root/sub"));
        memcpy(names,"inner\0",6);dirs[0]=0;stamps[0].size=9;
        *out=names;*is_dir=dirs;*outstamps=stamps;return 1;
    }
    if (!strcmp(dir,root)) {
        const char data[]="bbb\0aaa\0bb\0z\0aa\0";
        memcpy(names,data,sizeof(data));
        dirs[0]=1;dirs[1]=0;dirs[2]=1;dirs[3]=0;dirs[4]=0;
        stamps[0].size=1;stamps[1].size=2;stamps[2].size=3;stamps[3].size=4;stamps[4].size=5;
        *out=names;*is_dir=dirs;*outstamps=stamps;return 5;
    }
    /* Like an uncached backend, the next listing reuses all previous buffers. */
    memset(names,'X',sizeof(names));memset(dirs,0,sizeof(dirs));memset(stamps,0,sizeof(stamps));
    assert(strlen(dir)==511 && !strcmp(dir+509,"bb"));
    return 0;
}
#include "walk.inc"
static void visit(void *ctx,const char *path,const char *name,const FsStamp *stamp) {
    (void)ctx;assert(visits<4 && stamp);snprintf(seen[visits],sizeof(seen[0]),"%s",path);
    snprintf(seenname[visits],sizeof(seenname[0]),"%s",name);seensize[visits++]=stamp->size;
}
int main(void) {
    memset(root,'r',508);root[508]=0;
    vref_walk(root,visit,0);
    assert(lists==2 && visits==2);
    assert(!strcmp(seenname[0],"aa") && strlen(seen[0])==511 && seensize[0]==5);
    assert(!strcmp(seenname[1],"z") && strlen(seen[1])==510 && seensize[1]==4);
    normal=1;lists=visits=0;strcpy(root,"root");
    vref_walk(root,visit,0);
    assert(lists==2 && visits==2 && !strcmp(seen[0],"root/sub/inner") && seensize[0]==9);
    assert(!strcmp(seen[1],"root/z") && !strcmp(seenname[1],"z") && seensize[1]==7);
    puts("catalog child bounds: ok");return 0;
}
