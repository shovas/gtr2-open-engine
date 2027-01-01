/* SPDX-License-Identifier: MPL-2.0 */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
static void *fake_alloc(size_t);
static void fake_free(void *);
#define HELD_FAKE 1
#define HELD_ALLOC fake_alloc
#define HELD_FREE fake_free
#include "results_held_file_prototype.c"
static int alloc_failure,rename_failure,dispose_failure,close_failure,rename_calls,dispose_calls,close_calls;
static DWORD error_value;
static int temp_name_object,destination_object,disposition_object;
static const char *expected_name="a.xml";
static void *fake_alloc(size_t n){return alloc_failure?NULL:malloc(n);}
static void fake_free(void *p){free(p);error_value=999;}
DWORD GetLastError(void){return error_value;}
BOOL SetFileInformationByHandle(HANDLE file,int kind,void *data,DWORD size){
 assert(file==11); /* The supplied owned handle always identifies A. */
 if(kind==FileRenameInfo){FILE_RENAME_INFO *r=data;rename_calls++;
  size_t n=strlen(expected_name), bytes=offsetof(FILE_RENAME_INFO,FileName)+n*sizeof(WCHAR),i;
  if(bytes<sizeof(FILE_RENAME_INFO))bytes=sizeof(FILE_RENAME_INFO);
  assert(r->RootDirectory==22 && !r->ReplaceIfExists);
  assert(r->FileNameLength==n*sizeof(WCHAR) && size==bytes);
  for(i=0;i<n;i++)assert(r->FileName[i]==(unsigned char)expected_name[i]);
  if(rename_failure){error_value=rename_failure==1?80:87;return 0;}
  destination_object=1;return 1;
 }
 assert(kind==FileDispositionInfo && size==sizeof(FILE_DISPOSITION_INFO));
 assert(((FILE_DISPOSITION_INFO *)data)->DeleteFile==1);dispose_calls++;
 if(dispose_failure){error_value=5;return 0;}disposition_object=1;return 1;
}
BOOL CloseHandle(HANDLE h){assert(h==11);close_calls++;if(close_failure){error_value=6;return 0;}return 1;}
static void reset(void){alloc_failure=rename_failure=dispose_failure=close_failure=rename_calls=dispose_calls=close_calls=0;error_value=0;temp_name_object=1;destination_object=0;disposition_object=0;expected_name="a.xml";}
static void rejected(HANDLE f,HANDLE d,const char *name){HeldOutcome o;reset();o=held_publish(f,d,name);assert(o.result==HELD_REJECTED&&!o.consumed&&!rename_calls&&!dispose_calls&&!close_calls);}
int main(void){HeldOutcome o;char too_long[242];
 rejected(0,22,"a.xml");rejected(INVALID_HANDLE_VALUE,22,"a.xml");rejected(11,0,"a.xml");rejected(11,INVALID_HANDLE_VALUE,"a.xml");rejected(11,11,"a.xml");
 rejected(11,22,NULL);rejected(11,22,"");rejected(11,22,".");rejected(11,22,"..");rejected(11,22,"bad.");rejected(11,22,"a/b");rejected(11,22,"a\\b");rejected(11,22,"c:bad");rejected(11,22,"bad name");rejected(11,22,"\xc3\xa9");
 memset(too_long,'x',241);too_long[241]=0;rejected(11,22,too_long);
 reset();o=held_publish(11,22,"a.xml");assert(o.result==HELD_RENAME_REPORTED&&o.consumed&&o.rename_attempted&&!o.disposition_attempted&&o.close_attempted&&rename_calls==1&&!dispose_calls&&close_calls==1&&destination_object==1);
 reset();expected_name="a";o=held_publish(11,22,expected_name);assert(o.result==HELD_RENAME_REPORTED&&close_calls==1);
 reset();memset(too_long,'x',240);too_long[240]=0;expected_name=too_long;o=held_publish(11,22,expected_name);assert(o.result==HELD_RENAME_REPORTED&&close_calls==1);
 rejected(11,22,"CON");rejected(11,22,"con.txt");rejected(11,22,"NuL.xml");rejected(11,22,"AUX");rejected(11,22,"prn.log");rejected(11,22,"Com1.xml");rejected(11,22,"lpt9.TXT");
 reset();temp_name_object=2; /* A remains handle-bound; B now names the original temp path in the fake. */
 o=held_publish(11,22,"a.xml");assert(o.result==HELD_RENAME_REPORTED&&destination_object==1&&temp_name_object==2&&close_calls==1);
 reset();rename_failure=1;destination_object=3;temp_name_object=2;o=held_publish(11,22,"a.xml");assert(o.result==HELD_DISPOSITION_REPORTED&&o.rename_error==80&&o.disposition_attempted&&disposition_object==1&&destination_object==3&&temp_name_object==2&&close_calls==1);
 reset();rename_failure=2;o=held_publish(11,22,"a.xml");assert(o.result==HELD_DISPOSITION_REPORTED&&o.rename_error==87&&disposition_object==1&&close_calls==1);
 reset();rename_failure=1;dispose_failure=1;o=held_publish(11,22,"a.xml");assert(o.result==HELD_DISPOSITION_UNCERTAIN&&o.rename_error==80&&o.disposition_error==5&&close_calls==1);
 reset();rename_failure=1;dispose_failure=1;close_failure=1;o=held_publish(11,22,"a.xml");assert(o.result==HELD_CLOSE_UNCERTAIN&&o.rename_error==80&&o.disposition_error==5&&o.close_error==6&&close_calls==1);
 reset();close_failure=1;o=held_publish(11,22,"a.xml");assert(o.result==HELD_RENAME_CLOSE_UNCERTAIN&&o.rename_error==0&&!dispose_calls&&o.close_error==6&&close_calls==1);
 reset();alloc_failure=1;o=held_publish(11,22,"a.xml");assert(o.result==HELD_DISPOSITION_REPORTED&&o.consumed&&!o.rename_attempted&&o.disposition_attempted&&dispose_calls==1&&close_calls==1);
 reset();alloc_failure=1;dispose_failure=1;o=held_publish(11,22,"a.xml");assert(o.result==HELD_DISPOSITION_UNCERTAIN&&!rename_calls&&o.disposition_error==5&&close_calls==1);
 puts("held-file publication prototype: host fake controls ok");return 0;
}
