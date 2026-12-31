/* SPDX-License-Identifier: MPL-2.0 */
#include "rfm.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
static int ini_calls;
int find_ci(const char *d,const char *n,char *o,size_t c){(void)d;(void)n;(void)o;(void)c;ini_calls++;return 0;}
int read_file(const char *p,uint8_t **d,size_t *n){(void)p;(void)d;(void)n;return 0;}
int plat_open(const char *p,int f){(void)p;(void)f;return -1;}
int plat_read(int fd,void *b,size_t n){(void)fd;(void)b;(void)n;return -1;}
int64_t plat_seek(int fd,int64_t n,int w){(void)fd;(void)n;(void)w;return -1;}
int plat_close(int fd){(void)fd;return 0;}
#include "rfm_source.inc"
static Rfm records[2], copy;
static void parse_value(Rfm *r,const char *key,int len){char text[800],value[400];int n;assert(len<399);memset(value,'x',(size_t)len);value[len]=0;n=snprintf(text,sizeof(text),"ConfigOverrides\n{\n%s=\"%s\"\n}\n",key,value);assert(n>0&&(size_t)n<sizeof(text));parse_rfm(r,text);}
static int cmp(const void *a,const void *b){return cmp_rfm(a,b);}
int main(void){char out[256],aos[]="RFM=Mod\nSeason=Round\n{\n}\n";int lengths[]={94,95,96,200},i;Rfm *r=&records[0];
 for(i=0;i<4;i++){int n=lengths[i];memset(r,0,sizeof(*r));parse_value(r,"LogDir",n);assert(r->config_count==1);assert(rfm_config_override_truncated(r,"logdir")== (n>=96));assert(strlen(r->config_val[0])==(size_t)(n==94?95:n>95?95:n));if(n==94)assert(r->config_val[0][94]=='\\');if(n>=95)assert(r->config_val[0][94]=='x');rfm_set_current(r);ini_calls=0;assert(rfm_config_value("root","LogDir","fallback",out,sizeof(out))==1&&!strcmp(out,r->config_val[0])&&!ini_calls);}
 memset(r,0,sizeof(*r));parse_value(r,"LogDir",95);parse_value(r,"LogDir",96);assert(r->config_count==1&&!rfm_config_override_truncated(r,"LogDir")&&strlen(r->config_val[0])==95);
 memset(r,0,sizeof(*r));parse_value(r,"LogDir",96);parse_value(r,"LogDir",94);parse_value(r,"OSCFile",94);assert(r->config_count==2&&rfm_config_override_truncated(r,"LogDir")&&!rfm_config_override_truncated(r,"OSCFile"));assert(!rfm_config_override_truncated(r,"GamesDir")&&!rfm_config_override_truncated(NULL,"LogDir")&&!rfm_config_override_truncated(r,NULL));assert(strlen(r->config_val[1])==94);
 strcpy(records[0].file,"Z.rfm");strcpy(records[1].file,"A.rfm");qsort(records,2,sizeof(records[0]),cmp);assert(rfm_config_override_truncated(&records[1],"LogDir"));copy=records[1];assert(rfm_config_override_truncated(&copy,"LogDir")&&!rfm_config_override_truncated(&copy,"OSCFile"));
 strcpy(copy.name,"Mod");assert(aos_for(&copy,aos));parse_rfm(&copy,aos);assert(rfm_config_override_truncated(&copy,"LogDir")&&!rfm_config_override_truncated(&copy,"OSCFile"));
 rfm_set_current(&copy);ini_calls=0;assert(!rfm_config_value("root","Unknown","fallback",out,sizeof(out))&&!strcmp(out,"fallback")&&ini_calls==1);rfm_set_current(NULL);
 puts("rfm override truncation: ok");return 0;}
