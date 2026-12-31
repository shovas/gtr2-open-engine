#!/usr/bin/env python3
"""Exercise verbatim PC mapping/move code against controlled Win32 stand-ins."""
import pathlib
import subprocess
import tempfile
root = pathlib.Path(__file__).resolve().parents[1]
src = (root / 'platforms/pc/src/platform/plat_pc_fs.c').read_text()
def function(signature):
    start = src.index(signature)
    brace = src.index('{', start)
    depth = 0
    for i in range(brace, len(src)):
        if src[i] == '{': depth += 1
        elif src[i] == '}':
            depth -= 1
            if depth == 0: return src[start:i + 1]
    raise ValueError(signature)
prelude = r'''
#include "plat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#define MAX_PATH 260
typedef unsigned long DWORD;
typedef int BOOL;
#define ERROR_SUCCESS 0
#define ERROR_FILE_EXISTS 80
#define ERROR_ALREADY_EXISTS 183
static char g_game[MAX_PATH*3],g_run[MAX_PATH*3],g_run_abs[MAX_PATH*3];
static int g_copy,move_calls,should_fail,free_calls;
static DWORD last_error,seen_flags;static wchar_t seen_a[1100],seen_b[1100];
static void mock_free(void *p){free_calls++;last_error=9999;free(p);}
#define free mock_free
static wchar_t *pc_wide(const char *p){
 size_t n=strlen(p),i;wchar_t *out;
 if(strstr(p,"CONVERTFAIL"))return NULL;
 out=malloc((n+1)*sizeof(*out));if(!out)return NULL;
 for(i=0;i<=n;i++)out[i]=(unsigned char)p[i];
 return out;
}
static BOOL MoveFileExW(const wchar_t *a,const wchar_t *b,DWORD flags){
 move_calls++;seen_flags=flags;wcsncpy(seen_a,a,1099);seen_a[1099]=0;wcsncpy(seen_b,b,1099);seen_b[1099]=0;
 return !should_fail;
}
static DWORD GetLastError(void){return last_error;}
'''
main = r'''
#define CHECK(x) do {if(!(x)){fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x);return 1;}} while(0)
int main(void){char large[1100],other[1100];int i,before;
 strcpy(g_game,"/game");strcpy(g_run,"/private");strcpy(g_run_abs,"/private");
 CHECK(plat_move_noreplace("/game/a","/game/b")==PLAT_MOVE_OK && move_calls==1 && seen_flags==0);
 CHECK(!wcscmp(seen_a,L"/private/a") && !wcscmp(seen_b,L"/private/b") && free_calls==2);
 g_copy=1;CHECK(plat_move_noreplace("/game/a","/game/b")==PLAT_MOVE_OK && !wcscmp(seen_a,L"/game/a"));g_copy=0;
 CHECK(plat_move_noreplace("/private/a","/else/b")==PLAT_MOVE_OK && !wcscmp(seen_a,L"/private/a") && !wcscmp(seen_b,L"/else/b"));
 CHECK(plat_move_noreplace("/game/a","/game/a")==PLAT_MOVE_OK && !wcscmp(seen_a,seen_b));
 strcpy(g_game,"C:/Game");strcpy(g_run,"D:/Run");strcpy(g_run_abs,"D:/Run");
 CHECK(plat_move_noreplace("c:\\game\\a","C:/GAME/b")==PLAT_MOVE_OK && !wcscmp(seen_a,L"D:/Run/a") && !wcscmp(seen_b,L"D:/Run/b"));
 strcpy(g_game,"/game");strcpy(g_run,"/private");strcpy(g_run_abs,"/private");
 should_fail=1;for(i=0;i<2;i++){last_error=i?ERROR_ALREADY_EXISTS:ERROR_FILE_EXISTS;CHECK(plat_move_noreplace("/game/a","/game/b")==PLAT_MOVE_COLLISION);}
 for(i=0;i<4;i++){last_error=i==0?5:i==1?32:i==2?17:12345;CHECK(plat_move_noreplace("/game/a","/game/b")==PLAT_MOVE_ERROR);}
 should_fail=0;before=move_calls;
 CHECK(plat_move_noreplace(NULL,"/game/b")==PLAT_MOVE_ERROR && move_calls==before);
 CHECK(plat_move_noreplace("","/game/b")==PLAT_MOVE_ERROR && move_calls==before);
 CHECK(plat_move_noreplace("/game/a",NULL)==PLAT_MOVE_ERROR && move_calls==before);
 CHECK(plat_move_noreplace("/game/a","")==PLAT_MOVE_ERROR && move_calls==before);
 CHECK(plat_move_noreplace("/game/CONVERTFAIL","/game/b")==PLAT_MOVE_ERROR && move_calls==before);
 CHECK(plat_move_noreplace("/game/a","/game/CONVERTFAIL")==PLAT_MOVE_ERROR && move_calls==before);
 CHECK(plat_move_noreplace("/game/\xC3\xA9","/game/b")==PLAT_MOVE_ERROR && move_calls==before);
 CHECK(plat_move_noreplace("/game/a","/game/\xC3\xA9")==PLAT_MOVE_ERROR && move_calls==before);
 strcpy(g_run,"/priv\xC3\xA9");CHECK(plat_move_noreplace("/game/a","/game/b")==PLAT_MOVE_ERROR && move_calls==before);strcpy(g_run,"/private");
 strcpy(large,"/game/");memset(large+6,'a',1030);large[1036]=0;strcpy(other,"/game/b");
 CHECK(plat_move_noreplace(large,other)==PLAT_MOVE_OK && wcslen(seen_a)==1039);
 large[1036]='a';large[1037]=0;before=move_calls;
 CHECK(plat_move_noreplace(large,other)==PLAT_MOVE_ERROR && move_calls==before);
 CHECK(plat_move_noreplace(other,large)==PLAT_MOVE_ERROR && move_calls==before);
 memset(large,'x',1039);large[1039]=0;CHECK(plat_move_noreplace(large,other)==PLAT_MOVE_OK);
 large[1039]='x';large[1040]=0;before=move_calls;CHECK(plat_move_noreplace(large,other)==PLAT_MOVE_ERROR && move_calls==before);
 puts("PASS: PC no-replace checked mapping and move control flow");return 0;
}
'''
with tempfile.TemporaryDirectory(prefix='pc-noreplace-move.') as d:
    test = pathlib.Path(d) / 'test.c'
    exe = pathlib.Path(d) / 'test'
    test.write_text(prelude + function('static const char *under(') + '\n' +
                    function('static wchar_t *map_write_checked_ascii(') + '\n' +
                    function('int plat_move_noreplace(') + main)
    subprocess.run(['cc', '-std=c99', '-O0', '-Wall', '-Wextra', '-I', str(root / 'game'), str(test), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
