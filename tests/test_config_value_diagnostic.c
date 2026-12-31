/* SPDX-License-Identifier: MPL-2.0 */
#include "rfm.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static const char *ini;static int present,unreadable;
int find_ci(const char *d,const char *n,char *o,size_t c){(void)d;(void)n;if(!present)return 0;snprintf(o,c,"config");return 1;}
int plat_open(const char *p,int f){(void)p;(void)f;return unreadable?-1:3;}
int plat_read(int fd,void *b,size_t n){(void)fd;memcpy(b,ini,n);return (int)n;}
int64_t plat_seek(int fd,int64_t n,int w){(void)fd;(void)n;return w==2?(int64_t)strlen(ini):0;}
int plat_close(int fd){(void)fd;return 0;}
#include "rfm_source.inc"
static Rfm r;
static void check(const char *key,const char *fallback,size_t cap,int expected_found,int expected_trunc,const char *expected){char a[256],b[256];int got,t=-1,old;memset(a,'?',sizeof(a));memset(b,'?',sizeof(b));got=rfm_config_value_diagnostic("root",key,fallback,a,cap,&t);old=rfm_config_value("root",key,fallback,b,cap);assert(got==expected_found&&old==got&&t==expected_trunc&&!memcmp(a,b,sizeof(a)));if(cap)assert(!strcmp(a,expected));}
int main(void){char text[500],raw[130];int t;char c='X';
 rfm_set_current(NULL);present=1;unreadable=0;ini="Key =   \"  abc  \"  \nKey=second\nEmpty=\"\"\n";
 check("Key","fallback",8,1,0,"  abc  ");check("Key","fallback",7,1,1,"  abc ");check("Key","fallback",0,1,1,"");check("Empty","fallback",1,1,0,"");check("Empty","fallback",0,1,1,"");
 ini="Key =   unquoted whitespace  \n";check("Key","x",20,1,0,"unquoted whitespace");check("Key","x",5,1,1,"unqu");
 ini="Key=\"open quote   \n";check("Key","x",20,1,0,"open quote");
 ini="Other=yes\n";check("Key","fallback",9,0,0,"fallback");check("Key","fallback",8,0,1,"fallbac");
 present=0;check("Key","fallback",9,0,0,"fallback");present=1;unreadable=1;check("Key","fallback",9,0,0,"fallback");unreadable=0;
 memset(raw,'z',95);raw[95]=0;snprintf(text,sizeof(text),"ConfigOverrides\n{\nLogDir=%s\nLogDir=overwritten\n}\n",raw);parse_rfm(&r,text);rfm_set_current(&r);check("LogDir","fallback",96,1,0,raw);check("LogDir","fallback",95,1,1,"zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz");
 memset(&r,0,sizeof(r));memset(raw,'z',96);raw[96]=0;snprintf(text,sizeof(text),"ConfigOverrides\n{\nLogDir=%s\n}\n",raw);parse_rfm(&r,text);check("LogDir","fallback",120,1,1,r.config_val[0]);
 t=-1;assert(rfm_config_value_diagnostic("root","LogDir","fallback",&c,0,&t)==1&&t==1&&c=='X');assert(rfm_config_value_diagnostic("root","LogDir","fallback",&c,0,NULL)==1&&c=='X');
 rfm_set_current(NULL);puts("config value diagnostic: ok");return 0;}
