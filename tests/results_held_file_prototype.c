/* SPDX-License-Identifier: MPL-2.0 */
/* Isolated experiment, not a production API. Never run against a real file. */
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifdef HELD_FAKE
/* Host fake declarations, implemented by the fixture. */
typedef uintptr_t HANDLE;
typedef uint16_t WCHAR;
typedef uint32_t DWORD;
typedef int BOOL;
typedef struct { unsigned char ReplaceIfExists; HANDLE RootDirectory; DWORD FileNameLength; WCHAR FileName[1]; } FILE_RENAME_INFO;
typedef struct { unsigned char DeleteFile; } FILE_DISPOSITION_INFO;
#define INVALID_HANDLE_VALUE ((HANDLE)-1)
enum { FileRenameInfo = 3, FileDispositionInfo = 4 };
extern BOOL SetFileInformationByHandle(HANDLE,int,void *,DWORD);
extern BOOL CloseHandle(HANDLE);
extern DWORD GetLastError(void);
#else
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0600
#endif
#include <windows.h>
#endif
#ifndef HELD_ALLOC
#define HELD_ALLOC malloc
#define HELD_FREE free
#endif

_Static_assert(sizeof(WCHAR)==2,"prototype requires 16-bit WCHAR");

typedef enum {
    HELD_REJECTED, HELD_RENAME_REPORTED, HELD_RENAME_CLOSE_UNCERTAIN,
    HELD_DISPOSITION_REPORTED, HELD_DISPOSITION_UNCERTAIN, HELD_CLOSE_UNCERTAIN
} HeldResult;
typedef struct {
    HeldResult result;
    int consumed, rename_attempted, disposition_attempted, close_attempted;
    DWORD rename_error, disposition_error, close_error;
} HeldOutcome;

/* ASCII-only reserved DOS device names remain reserved before an extension. */
static int held_reserved_name(const char *name) {
    char base[5];size_t n=0;unsigned char c;
    while(name[n] && name[n]!='.') {
        if(n>=4)return 0;
        c=(unsigned char)name[n];base[n]=(char)(c>='a'&&c<='z'?c-'a'+'A':c);n++;
    }
    base[n]=0;
    if(n==3 && (!strcmp(base,"CON") || !strcmp(base,"PRN") || !strcmp(base,"AUX") || !strcmp(base,"NUL")))return 1;
    return n==4 && ((!memcmp(base,"COM",3)) || (!memcmp(base,"LPT",3))) && base[3]>='1' && base[3]<='9';
}

/* The caller warrants that file is an owned staging-file handle with suitable
   rights, and dir is a distinct borrowed destination-directory handle. For
   invalid arguments, neither is consumed. After validation, file ownership
   transfers even on allocation failure; dir is never consumed. A failed close
   is only an uncertain result, not proof the handle was released. */
static HeldOutcome held_publish(HANDLE file,HANDLE dir,const char *name) {
    HeldOutcome o;FILE_RENAME_INFO *info;FILE_DISPOSITION_INFO disposition;
    size_t len,bytes,i;int renamed=0,disposed=0,closed;
    memset(&o,0,sizeof(o));o.result=HELD_REJECTED;
    if(!file || file==INVALID_HANDLE_VALUE || !dir || dir==INVALID_HANDLE_VALUE || file==dir || !name || !name[0])return o;
    for(len=0;name[len];len++){
        unsigned char c=(unsigned char)name[len];
        if(len>=240 || !((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'||c=='-'||c=='.'))return o;
    }
    if((len==1 && name[0]=='.') || (len==2 && name[0]=='.' && name[1]=='.') || name[len-1]=='.' || held_reserved_name(name))return o;
    o.consumed=1;
    bytes=offsetof(FILE_RENAME_INFO,FileName)+len*sizeof(WCHAR);
    if(bytes<sizeof(FILE_RENAME_INFO))bytes=sizeof(FILE_RENAME_INFO);
    info=(FILE_RENAME_INFO *)HELD_ALLOC(bytes);
    if(info){
        memset(info,0,bytes);info->ReplaceIfExists=0;info->RootDirectory=dir;info->FileNameLength=(DWORD)(len*sizeof(WCHAR));
        for(i=0;i<len;i++)info->FileName[i]=(WCHAR)(unsigned char)name[i];
        o.rename_attempted=1;
        if(SetFileInformationByHandle(file,FileRenameInfo,info,(DWORD)bytes))renamed=1;
        else o.rename_error=GetLastError();
        HELD_FREE(info);
    }
    if(!renamed){
        memset(&disposition,0,sizeof(disposition));disposition.DeleteFile=1;o.disposition_attempted=1;
        if(SetFileInformationByHandle(file,FileDispositionInfo,&disposition,(DWORD)sizeof(disposition)))disposed=1;
        else o.disposition_error=GetLastError();
    }
    o.close_attempted=1;closed=CloseHandle(file)!=0;if(!closed)o.close_error=GetLastError();
    if(renamed)o.result=closed?HELD_RENAME_REPORTED:HELD_RENAME_CLOSE_UNCERTAIN;
    else if(!closed)o.result=HELD_CLOSE_UNCERTAIN;
    else o.result=disposed?HELD_DISPOSITION_REPORTED:HELD_DISPOSITION_UNCERTAIN;
    return o;
}
#ifdef HELD_FILE_STANDALONE
int main(void){
    HeldOutcome (*volatile link_guard)(HANDLE,HANDLE,const char *)=held_publish;
    return link_guard ? 0 : 1; /* Linked only; no file operations are invoked. */
}
#endif
