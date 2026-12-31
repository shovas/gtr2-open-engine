/* SPDX-License-Identifier: MPL-2.0
 * Fault seam for production note_save and shared whole-file writer; no disk or network. */
#include "../game/srvcopy.c"
#include "fsutil.h"
#include <limits.h>

typedef struct TestFile { char path[768], data[SRVNOTE_MAX+1]; size_t size; int exists; } TestFile;
static TestFile files[4];
static int fail_open, fail_write, fail_close, fail_rename, opens, closes, removes, random_calls;
static char destination[768];
static int find_file(const char *path) {
    int i; for (i=0;i<4;i++) if(files[i].exists && !strcmp(files[i].path,path)) return i;
    return -1;
}
static int make_file(const char *path) {
    int i=find_file(path); if(i>=0)return i;
    for(i=0;i<4;i++) if(!files[i].exists) {
        files[i].exists=1;snprintf(files[i].path,sizeof(files[i].path),"%s",path);return i;
    }
    return -1;
}
static void reset(const char *path,int existing) {
    int i;memset(files,0,sizeof(files));fail_open=fail_write=fail_close=fail_rename=opens=closes=removes=random_calls=0;
    snprintf(destination,sizeof(destination),"%s",path);
    if(existing) {i=make_file(path);memcpy(files[i].data,"OLD",4);files[i].size=3;}
}
static int contents(const char *path,const char *text) {
    int i=find_file(path);return i>=0 && files[i].size==strlen(text) && !memcmp(files[i].data,text,files[i].size);
}
int plat_random(void *out,size_t n){memset(out,random_calls++,n);return 1;}
int plat_open(const char *path,int flags){int i;opens++;if(fail_open)return -1;if((flags&PLAT_O_EXCL)&&find_file(path)>=0)return PLAT_OPEN_EXISTS;i=make_file(path);if(i<0)return -1;files[i].size=0;files[i].data[0]=0;return i+1;}
int plat_write(int fd,const void *data,size_t n){int i=fd-1;if(fail_write&&n)n--;if(i<0||i>=4||n>SRVNOTE_MAX)return -1;memcpy(files[i].data,data,n);files[i].data[n]=0;files[i].size=n;return (int)n;}
int plat_close(int fd){(void)fd;closes++;return fail_close?-1:0;}
int plat_remove(const char *path){int i=find_file(path);if(!strcmp(path,destination))removes++;if(i<0)return -1;files[i].exists=0;return 0;}
int plat_rename(const char *from,const char *to){int src=find_file(from),dst;if(fail_rename||src<0)return -1;dst=make_file(to);if(dst<0)return -1;memcpy(files[dst].data,files[src].data,files[src].size+1);files[dst].size=files[src].size;files[src].exists=0;return 0;}
static int check(int ok,const char *what){if(!ok)fprintf(stderr,"FAIL: %s\n",what);return ok;}
int main(void) {
    SrvNote note;char expected[SRVNOTE_MAX+1],path[PATH_CAP],root[800];size_t len,suffix;int ok=1,r;
    memset(&note,0,sizeof(note));note.kind=SRVNOTE_FILES;strcpy(note.key,"0123456789abcdef");strcpy(note.name,"sample.zip");
    len=srvnote_write(&note,expected,sizeof(expected));ok &= check(len>0,"real note serializes");
    snprintf(path,sizeof(path),"root/Mods/%s/%s/%s",MODFS_SERVERS,note.key,SRVNOTE_FILE);
    reset(path,1);fail_rename=1;r=note_save("root",&note);ok &= check(!r&&contents(path,"OLD")&&removes==0,"rename failure preserves note");
    reset(path,1);fail_open=1;r=note_save("root",&note);ok &= check(!r&&contents(path,"OLD")&&closes==0,"open failure preserves note");
    reset(path,1);fail_write=1;r=note_save("root",&note);ok &= check(!r&&contents(path,"OLD")&&closes==1,"short write preserves note");
    reset(path,1);fail_close=1;r=note_save("root",&note);ok &= check(!r&&contents(path,"OLD"),"close failure preserves note");
    reset(path,1);r=note_save("root",&note);ok &= check(r&&contents(path,expected)&&!removes,"successful replacement");
    reset(path,0);r=note_save("root",&note);ok &= check(r&&contents(path,expected),"successful new note");
    suffix=(size_t)snprintf(NULL,0,"/Mods/%s/%s/%s",MODFS_SERVERS,note.key,SRVNOTE_FILE);
    memset(root,'a',sizeof(root)-1);root[302-suffix]=0;
    snprintf(path,sizeof(path),"%s/Mods/%s/%s/%s",root,MODFS_SERVERS,note.key,SRVNOTE_FILE);
    reset(path,0);r=note_save(root,&note);ok &= check(r&&strlen(path)==302&&contents(path,expected),"302-byte target accepted");
    root[302-suffix]='a';root[303-suffix]=0;reset("unused",0);r=note_save(root,&note);ok &= check(!r&&opens==0,"303-byte target rejected by shared writer");
    memset(root,'b',sizeof(root)-1);root[sizeof(root)-1]=0;reset("unused",0);r=note_save(root,&note);ok &= check(!r&&opens==0,"truncated destination rejected before I/O");
    if(!ok)return 1;puts("PASS server-copy note checked save");return 0;
}
