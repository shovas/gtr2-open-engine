/* SPDX-License-Identifier: MPL-2.0 */
/* Fault injection for production fsutil.c:write_file; no real files used. */
#include "fsutil.h"
#include "plat.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

typedef struct { char path[512], data[128]; size_t size; int exists; } TestFile;
static TestFile files[4];
static int fail_open, short_write, fail_close, fail_rename;
static int opens, closes, renames, destination_removes, random_calls, fail_random, interleave, nested_ok, force_collision, no_descriptors;
static char destination[512];
static int find(const char *path) {
    int i; for (i=0;i<4;i++) if (files[i].exists && !strcmp(files[i].path,path)) return i;
    return -1;
}
static int create(const char *path) {
    int i=find(path); if(i>=0)return i;
    for(i=0;i<4;i++) if(!files[i].exists) { files[i].exists=1; snprintf(files[i].path,sizeof(files[i].path),"%s",path);return i; }
    return -1;
}
static void seed(const char *path,const char *data) {
    int i=create(path); if(i<0)return; files[i].size=strlen(data);memcpy(files[i].data,data,files[i].size+1);
}
static void reset(const char *path) {
    memset(files,0,sizeof(files));fail_open=short_write=fail_close=fail_rename=0;
    opens=closes=renames=destination_removes=random_calls=fail_random=interleave=nested_ok=force_collision=no_descriptors=0;snprintf(destination,sizeof(destination),"%s",path);
}
static int contents(const char *path,const char *expected) {
    int i=find(path);return i>=0 && files[i].size==strlen(expected) && !memcmp(files[i].data,expected,files[i].size);
}
int plat_open(const char *path,int flags) {
    int i;opens++;if(fail_open || no_descriptors)return -1;if(force_collision)return PLAT_OPEN_EXISTS;if((flags & PLAT_O_EXCL) && find(path)>=0)return PLAT_OPEN_EXISTS;i=create(path);if(i<0)return -1;
    files[i].size=0;files[i].data[0]=0;return i+1;
}
int plat_random(void *out,size_t n) { if(fail_random)return 0; memset(out,random_calls++,n);return 1; }
int plat_write(int fd,const void *buf,size_t size) {
    size_t n=short_write&&size?size-1:size;int i=fd-1;
    if(interleave) { interleave=0; nested_ok=write_file(destination,"INNER",5); }
    if(i<0||i>=4||!files[i].exists||n>=sizeof(files[i].data))return -1;
    memcpy(files[i].data,buf,n);files[i].data[n]=0;files[i].size=n;return (int)n;
}
int plat_close(int fd) { (void)fd;closes++;return fail_close?-1:0; }
int plat_remove(const char *path) {
    int i=find(path);if(!strcmp(path,destination))destination_removes++;if(i<0)return -1;files[i].exists=0;return 0;
}
int plat_rename(const char *from,const char *to) {
    int src=find(from),dst;renames++;if(fail_rename||src<0)return -1;dst=create(to);if(dst<0)return -1;
    if(src!=dst){memcpy(files[dst].data,files[src].data,files[src].size+1);files[dst].size=files[src].size;files[src].exists=0;}
    return 0;
}
static int check(int ok,const char *what) { if(!ok)fprintf(stderr,"FAIL: %s\n",what);return ok; }
int main(void) {
    char longpath[340];int ok=1,r;
    reset("profile");seed("profile","OLD");r=write_file("profile","NEW",3);
    ok &= check(r==1&&contents("profile","NEW")&&!destination_removes,"replace existing");
    reset("profile");r=write_file("profile","NEW",3);
    ok &= check(r==1&&contents("profile","NEW"),"create new");
    reset("profile");seed("profile","OLD");short_write=1;r=write_file("profile","NEW",3);
    ok &= check(r==0&&contents("profile","OLD")&&closes==1&&renames==0,"short write preserves destination");
    reset("profile");seed("profile","OLD");fail_close=1;r=write_file("profile","NEW",3);
    ok &= check(r==0&&contents("profile","OLD")&&renames==0,"failed close preserves destination");
    reset("profile");seed("profile","OLD");fail_rename=1;r=write_file("profile","NEW",3);
    ok &= check(r==0&&contents("profile","OLD")&&!destination_removes&&opens==1,"failed rename preserves destination");
    reset("profile");seed("profile","OLD");seed("profile.tmp","OTHER");fail_open=1;r=write_file("profile","NEW",3);
    ok &= check(r==0&&contents("profile","OLD")&&contents("profile.tmp","OTHER"),"failed open does not remove existing temp");
    memset(longpath,'a',sizeof(longpath)-1);longpath[sizeof(longpath)-1]=0;
    reset(longpath);seed(longpath,"OLD");r=write_file(longpath,"NEW",3);
    ok &= check(r==0&&contents(longpath,"OLD")&&opens==0,"truncated temporary path rejected before open");
#if SIZE_MAX > INT_MAX
    reset("profile");seed("profile","OLD");r=write_file("profile","X",(size_t)INT_MAX+1);
    ok &= check(r==0&&contents("profile","OLD")&&opens==0,"unrepresentable write rejected before open");
#endif
    reset("profile");seed("profile","OLD");seed("profile.tmp.00000000000000000000000000000000","OTHER");r=write_file("profile","NEW",3);
    ok &= check(r==1&&opens==2&&contents("profile.tmp.00000000000000000000000000000000","OTHER"),"collision retries without touching other temp");
    reset("profile");seed("profile","OLD");force_collision=1;r=write_file("profile","NEW",3);
    ok &= check(r==0&&opens==8&&contents("profile","OLD"),"collision retry budget");
    reset("profile");seed("profile","OLD");seed("profile.tmp","OTHER");r=write_file("profile","NEW",3);
    ok &= check(r==1&&contents("profile.tmp","OTHER"),"fixed legacy temp untouched");
    reset("profile");seed("profile","OLD");no_descriptors=1;r=write_file("profile","NEW",3);
    ok &= check(r==0&&opens==1&&contents("profile","OLD")&&find("profile.tmp.00000000000000000000000000000000")<0,"descriptor exhaustion leaves no temp");
    reset("profile");seed("profile","OLD");fail_random=1;r=write_file("profile","NEW",3);
    ok &= check(r==0&&opens==0&&contents("profile","OLD"),"random failure before open");
    reset("profile");seed("profile","OLD");interleave=1;r=write_file("profile","OUTER",5);
    ok &= check(r==1&&nested_ok&&contents("profile","OUTER")&&opens==2,"interleaved writers own separate temps");
    memset(longpath,'b',302);longpath[302]=0;
    reset(longpath);r=write_file(longpath,"NEW",3);
    ok &= check(r==1&&contents(longpath,"NEW"),"maximum fitting sibling path");
    longpath[302]='b';longpath[303]=0;
    reset(longpath);r=write_file(longpath,"NEW",3);
    ok &= check(r==0&&opens==0&&random_calls==0,"first nonfitting sibling path rejected");
    reset("profile");seed("profile","OLD");r=write_file("profile","",0);
    ok &= check(r==1&&contents("profile",""),"empty content success");
    if(!ok)return 1;puts("PASS: write_file preserves existing destination on injected failures");return 0;
}
