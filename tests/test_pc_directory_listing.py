#!/usr/bin/env python3
"""Exercise production PC listing control flow with Win32 fakes."""
import os
import pathlib
import subprocess
import tempfile

repo = pathlib.Path(__file__).resolve().parents[1]
source = pathlib.Path(os.environ.get('PC_LIST_SOURCE', repo / 'platforms/pc/src/platform/plat_pc_fs.c')).read_text()

def function(signature):
    start = source.index(signature)
    brace = source.index('{', start)
    depth = 0
    for i in range(brace, len(source)):
        if source[i] == '{': depth += 1
        elif source[i] == '}':
            depth -= 1
            if depth == 0: return source[start:i+1]
    raise ValueError(signature)

prelude = r'''
#include "plat.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <wchar.h>
#include <limits.h>
#include <locale.h>
#define MAX_PATH 260
#define DIRS_MAX 64
#define CP_UTF8 65001
#define MB_ERR_INVALID_CHARS 8
#define WC_ERR_INVALID_CHARS 128
#define ERROR_SUCCESS 0
#define ERROR_FILE_NOT_FOUND 2
#define ERROR_PATH_NOT_FOUND 3
#define ERROR_ACCESS_DENIED 5
#define ERROR_NO_MORE_FILES 18
#define INVALID_FILE_ATTRIBUTES ((unsigned long)-1)
#define FILE_ATTRIBUTE_DIRECTORY 16
#define INVALID_HANDLE_VALUE ((void*)-1)
#define _stricmp strcasecmp
#define _strnicmp strncasecmp
typedef unsigned long DWORD;
typedef void *HANDLE;
typedef struct {int dummy;} FILETIME;
typedef struct {wchar_t cFileName[256]; DWORD dwFileAttributes,nFileSizeHigh,nFileSizeLow; FILETIME ftLastWriteTime,ftCreationTime;} WIN32_FIND_DATAW;
typedef struct {int used; PlatDirEntry *e; int n,at;} PcDir;
static char g_game[MAX_PATH*3]="/game",g_run[MAX_PATH*3]="/run",g_run_abs[MAX_PATH*3]="/run";
static int g_copy,g_dirs_lock;
static PcDir g_dirs[DIRS_MAX];
static int alloc_live;
static DWORD last_error;
static int allocation_fail,conversion_fail,iter_fail,closed,active,attr_error,force_missing,wide_fail,empty_dir,alias_name,close_fail,path_missing,surrogate_name,long_name,malloc_calls,fail_malloc_at;
static int which,index_in_dir;
static const wchar_t *overlay[]={L".",L"copy",L"same"};
static const wchar_t *install[]={L".",L"same",L"stock"};
static void AcquireSRWLockExclusive(int *p){(void)p;}
static void ReleaseSRWLockExclusive(int *p){(void)p;}
static int MultiByteToWideChar(unsigned cp,unsigned flags,const char *src,int len,wchar_t *out,int cap){size_t n;(void)cp;(void)flags;(void)len;if(wide_fail)return 0;n=mbstowcs(out,src,out?(size_t)cap:0);return n==(size_t)-1?0:(int)n+1;}
static int pc_utf8(const wchar_t *w,char *out,size_t cap){size_t n;if(conversion_fail&&wcscmp(w,L"stock")==0)return 0;n=wcstombs(out,w,cap);return n!=(size_t)-1&&n<cap;}
static int WideCharToMultiByte(unsigned cp,unsigned flags,const wchar_t *wide,int len,char *out,int cap,const char *def,int *used){size_t n;(void)cp;(void)len;(void)def;(void)used;if(flags!=WC_ERR_INVALID_CHARS)return 0;if(conversion_fail&&wcscmp(wide,L"stock")==0)return 0;n=wcstombs(out,wide,(size_t)cap);return n==(size_t)-1||n>=(size_t)cap?0:(int)n+1;}
static void stat_of(DWORD a,DWORD h,DWORD l,const FILETIME *m,const FILETIME *c,PlatStat *out){(void)h;(void)l;(void)m;(void)c;memset(out,0,sizeof(*out));out->is_dir=(a&FILE_ATTRIBUTE_DIRECTORY)!=0;}
static void *test_malloc(size_t n){void *p;malloc_calls++;if(fail_malloc_at==malloc_calls)return NULL;p=malloc(n);if(p)alloc_live++;return p;}
static void test_free(void *p){last_error=9999;if(p)alloc_live--;free(p);}
static void *test_realloc(void *p,size_t n){void *out;int was_null=!p;if(allocation_fail)return NULL;out=realloc(p,n);if(was_null&&out)alloc_live++;return out;}
#define realloc test_realloc
static void setname(WIN32_FIND_DATAW *fd,const wchar_t *name){memset(fd,0,sizeof(*fd));wcscpy(fd->cFileName,name);}
static HANDLE FindFirstFileW(const wchar_t *p,WIN32_FIND_DATAW *fd){
 if(wcsstr(p,L"/run/")!=NULL)which=1;else which=2;
 if(force_missing==which){last_error=path_missing?ERROR_PATH_NOT_FOUND:ERROR_FILE_NOT_FOUND;return INVALID_HANDLE_VALUE;}
 if(force_missing==3&&which==1){last_error=ERROR_ACCESS_DENIED;return INVALID_HANDLE_VALUE;}
 index_in_dir=0;active++;setname(fd,L".");return (void*)1;
}
static int FindNextFileW(HANDLE h,WIN32_FIND_DATAW *fd){const wchar_t **a=which==1?overlay:install;(void)h;
 if(iter_fail&&which==iter_fail&&index_in_dir==1){last_error=ERROR_ACCESS_DENIED;return 0;}
 if(++index_in_dir>=3){last_error=ERROR_NO_MORE_FILES;return 0;}setname(fd,alias_name&&which==2&&index_in_dir==2?L"\u00c3\u00a9":a[index_in_dir]);if(surrogate_name&&which==2&&index_in_dir==2){fd->cFileName[0]=0xd800;fd->cFileName[1]=0;}if(long_name&&which==2&&index_in_dir==2){int i;for(i=0;i<255;i++)fd->cFileName[i]=long_name==1?0x00e9:0x6f22;fd->cFileName[255]=0;}return 1;}
static int FindClose(HANDLE h){(void)h;active--;closed++;last_error=9999;return !close_fail;}
static DWORD GetLastError(void){return last_error;}
static DWORD GetFileAttributesW(const wchar_t *p){(void)p;if(empty_dir)return FILE_ATTRIBUTE_DIRECTORY;if(attr_error){last_error=ERROR_ACCESS_DENIED;return INVALID_FILE_ATTRIBUTES;}last_error=ERROR_PATH_NOT_FOUND;return INVALID_FILE_ATTRIBUTES;}
#define malloc test_malloc
#define free test_free
'''
main = r'''
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);return 1;}}while(0)
static void reset(void){if(alloc_live){fprintf(stderr,"FAIL leaked allocations: %d\n",alloc_live);exit(3);}allocation_fail=conversion_fail=iter_fail=closed=active=attr_error=force_missing=wide_fail=empty_dir=alias_name=close_fail=path_missing=surrogate_name=long_name=malloc_calls=fail_malloc_at=0;}
int main(void){int fd,n;PlatDirEntry e;char longpath[1100];CHECK(setlocale(LC_ALL,"C.UTF-8")!=NULL);
 if(getenv("TEST_PARTIAL_ONLY")){reset();iter_fail=1;CHECK(plat_sys_dir_open("/game/assets")<0&&closed==1&&!active);puts("PASS: partial iteration rejected");return 0;}
 reset();fd=plat_sys_dir_open("/game/assets");CHECK(fd>=0);n=0;while(plat_sys_dir_read(fd,&e)>0){if(n==0)CHECK(!strcmp(e.name,"copy"));if(n==1)CHECK(!strcmp(e.name,"same"));if(n==2)CHECK(!strcmp(e.name,"stock"));n++;}CHECK(n==3&&closed==2&&!active);CHECK(!plat_sys_dir_close(fd));
 reset();force_missing=1;fd=plat_sys_dir_open("/game/assets");CHECK(fd>=0);n=0;while(plat_sys_dir_read(fd,&e)>0)n++;CHECK(n==2&&closed==1&&!active);CHECK(!plat_sys_dir_close(fd));
 reset();force_missing=3;CHECK(plat_sys_dir_open("/game/assets")<0&&!active);
 reset();force_missing=1;empty_dir=1;fd=plat_sys_dir_open("/game/assets");CHECK(fd>=0);n=0;while(plat_sys_dir_read(fd,&e)>0)n++;CHECK(n==2&&closed==1&&!active);CHECK(!plat_sys_dir_close(fd));
 reset();force_missing=1;path_missing=1;fd=plat_sys_dir_open("/game/assets");CHECK(fd>=0&&closed==1&&!active);CHECK(!plat_sys_dir_close(fd));
 reset();g_copy=1;force_missing=2;empty_dir=1;fd=plat_sys_dir_open("/game/assets");CHECK(fd>=0&&plat_sys_dir_read(fd,&e)==0&&!active);CHECK(!plat_sys_dir_close(fd));g_copy=0;
 reset();g_copy=1;force_missing=2;CHECK(plat_sys_dir_open_checked("/game/assets")==PLAT_DIR_UNRESOLVED);CHECK(plat_sys_dir_open("/game/assets")==-1);g_copy=0;
 reset();g_copy=1;force_missing=2;path_missing=1;CHECK(plat_sys_dir_open_checked("/game/assets")==PLAT_DIR_UNRESOLVED);g_copy=0;
 reset();g_copy=1;force_missing=2;attr_error=1;CHECK(plat_sys_dir_open_checked("/game/assets")==PLAT_DIR_ERROR);CHECK(plat_sys_dir_open("/game/assets")==-1);g_copy=0;
 reset();force_missing=1;attr_error=1;CHECK(plat_sys_dir_open("/game/assets")<0&&!active);
 reset();force_missing=3;CHECK(plat_sys_dir_open("/game/assets")<0&&!active);
 reset();fail_malloc_at=1;CHECK(plat_sys_dir_open("/game/assets")<0&&!active);
 reset();fail_malloc_at=2;CHECK(plat_sys_dir_open("/game/assets")<0&&!active);
 reset();fail_malloc_at=3;CHECK(plat_sys_dir_open("/game/assets")<0&&!active);
 reset();allocation_fail=1;CHECK(plat_sys_dir_open("/game/assets")<0&&closed==1&&!active);
 reset();long_name=1;fd=plat_sys_dir_open("/game/assets");CHECK(fd>=0);n=0;while(plat_sys_dir_read(fd,&e)>0){if(n==2)CHECK(strlen(e.name)==255&&(unsigned char)e.name[0]==0xe9);n++;}CHECK(n==3&&!active);CHECK(!plat_sys_dir_close(fd));
 reset();long_name=2;CHECK(plat_sys_dir_open("/game/assets")<0&&closed==2&&!active);
 reset();surrogate_name=1;CHECK(plat_sys_dir_open("/game/assets")<0&&closed==2&&!active);
 reset();alias_name=1;CHECK(plat_sys_dir_open("/game/assets")<0&&closed==2&&!active);
 reset();close_fail=1;CHECK(plat_sys_dir_open("/game/assets")<0&&closed==1&&!active);
 reset();conversion_fail=1;CHECK(plat_sys_dir_open("/game/assets")<0&&closed==2&&!active);
 reset();iter_fail=1;CHECK(plat_sys_dir_open("/game/assets")<0&&closed==1&&!active);
 reset();iter_fail=2;CHECK(plat_sys_dir_open("/game/assets")<0&&closed==2&&!active);
 reset();{int i;for(i=0;i<DIRS_MAX;i++)g_dirs[i].used=1;CHECK(plat_sys_dir_open_checked("/game/assets")==PLAT_DIR_ERROR&&closed==2&&!active);for(i=0;i<DIRS_MAX;i++)g_dirs[i].used=0;}
 reset();wide_fail=1;CHECK(plat_sys_dir_open("/game/assets")<0&&!active);
 #ifdef HAS_LIST_WIDE
 {wchar_t *w;char cp[256],invalid[257],utf8[257];int i;reset();
  memset(cp,0x80,255);cp[255]=0;w=list_wide(cp);CHECK(w&&wcslen(w)==255);free(w);
  memset(invalid,0x80,256);invalid[256]=0;CHECK(!list_wide(invalid));
  for(i=0;i<128;i++){utf8[2*i]=(char)0xc3;utf8[2*i+1]=(char)0xa9;}utf8[256]=0;w=list_wide(utf8);CHECK(w&&wcslen(w)==128);free(w);
  w=list_wide("/game/\xE9");CHECK(w&&wcscmp(w,L"/game/\u00e9")==0);free(w);
  w=list_wide("/game/\xC0\xAF");CHECK(w&&wcscmp(w,L"/game/\u00c0\u00af")==0);free(w);
  CHECK(!list_wide("/game/\xED\xA0\x80"));
 }
#endif
 reset();memset(longpath,'x',sizeof(longpath)-1);longpath[sizeof(longpath)-1]=0;memcpy(longpath,"/game/",6);CHECK(plat_sys_dir_open(longpath)<0&&!active);
 CHECK(!alloc_live);puts("PASS: PC listing failure propagation");return 0;
}
'''
parts = ['static const char *under(', 'static int is_userdata(']
if 'static wchar_t *list_wide(' in source:
    prelude += '\n#define HAS_LIST_WIDE 1\n'
    parts += ['static int list_utf8_segment(', 'static wchar_t *list_wide(', 'static int list_utf8_name(']
else:
    prelude += '\nstatic wchar_t *pc_wide(const char *p){size_t n=strlen(p);wchar_t *w=malloc((n+1)*sizeof(*w));if(!w)return NULL;mbstowcs(w,p,n+1);return w;}\n'
parts += ['static int list_into(']
if 'int plat_sys_dir_open_checked(' in source:
    parts += ['int plat_sys_dir_open_checked(']
parts += ['int plat_sys_dir_open(', 'int plat_sys_dir_read(', 'int plat_sys_dir_close(']
legacy_checked = '' if 'int plat_sys_dir_open_checked(' in source else '\nint plat_sys_dir_open_checked(const char *p){return plat_sys_dir_open(p);}'
with tempfile.TemporaryDirectory(prefix='pc-directory-list.') as tmp:
    td=pathlib.Path(tmp); test=td/'test.c'; exe=td/'test'
    test.write_text(prelude+'\n'.join(function(x) for x in parts)+legacy_checked+main)
    subprocess.run(['cc','-std=c99','-O0','-ffunction-sections','-fdata-sections','-I'+str(repo/'game'),str(test),str(repo/'game/common.c'),'-Wl,--gc-sections','-o',str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
