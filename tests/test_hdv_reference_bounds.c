/* SPDX-License-Identifier: MPL-2.0 */
#include "common.h"
#include "fsutil.h"
#include "upfile.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "types.inc"
#define KV_MAX 768
static UpFile g_up;
static char g_vc_notes[1];
static const char *veh_text;
/* SIZE_MAX keeps ordinary string tests; other values model read_file output bytes. */
static size_t veh_size = SIZE_MAX;
static int ini_lookups, hdv_lookups, loader_calls, merges;
static char loader_arg[PATH_CAP], last_ini[PATH_CAP], last_hdv[PATH_CAP];
typedef struct {int ok;} PhysSheet;
int read_file(const char *p,uint8_t **out,size_t *size){(void)p;if(!veh_text)return 0;*size=veh_size == SIZE_MAX ? strlen(veh_text) : veh_size;*out=malloc(*size+1);assert(*out);memcpy(*out,veh_text,*size);(*out)[*size]=0;return 1;}
void parent_of(const char *path,char *out,size_t cap){(void)path;str_copy(out,cap,"cars/team");}
static const char *vref_vehicles_dir(void){return "cars";}
int veh_ref_find(const char *dir,const char *root,const char *name,const char *ext,char *out,size_t cap){(void)dir;(void)root;if(!name || !name[0])return 0;if(!strcasecmp(ext,".INI")){ini_lookups++;str_copy(last_ini,sizeof(last_ini),name);} else if(!strcasecmp(ext,".HDV")){hdv_lookups++;str_copy(last_hdv,sizeof(last_hdv),name);}str_copy(out,cap,name);return 1;}
void upfile_load(UpFile *u,const char *path){u->types=0;loader_calls++;str_copy(loader_arg,sizeof(loader_arg),path);}
void upfile_code_pack(const UpFile *u,const int *l,unsigned char *code,int bytes){(void)u;(void)l;memset(code,0,(size_t)bytes);}
static const unsigned char *up_code_of(const char *v,int ai){(void)v;(void)ai;return 0;}
static void up_levels(UpFile *u,const char *d,int ai,const char *ic,const char *cls,const unsigned char *code,int *levels){(void)u;(void)d;(void)ai;(void)ic;(void)cls;(void)code;(void)levels;}
static void load_note(const char *fmt,...){(void)fmt;}
static char *up_merge(const char *p,const UpFile *u,const int *l){char *s=malloc(1);(void)p;(void)u;(void)l;merges++;assert(s);*s=0;return s;}
static void up_apply(const UpFile *u,const UpPick *p,int n,int *l){(void)u;(void)p;(void)n;(void)l;}
static int sheet_of(const char *p,const char *d,PhysSheet *s){(void)p;(void)d;s->ok=1;return 1;}
#include "bodies.inc"
static void run(const char *text,size_t size,int expect_ok,const char *expected_name){
 char hdv[PATH_CAP],sig[32],*merged=(char *)1;unsigned char code[UP_CODE_BYTES];PhysSheet sheet;
 int ok,i;veh_text=text;veh_size=size;hdv_lookups=ini_lookups=loader_calls=merges=0;
 strcpy(hdv,"sentinel");strcpy(sig,"sentinel");memset(code,0xff,sizeof(code));
 ok=veh_hdv_merged("cars/team/car.veh",0,hdv,sizeof(hdv),sig,sizeof(sig),code,&merged);
 assert(ok==expect_ok);assert(hdv_lookups==expect_ok);assert(loader_calls==expect_ok);assert(merges==expect_ok);
 assert(!sig[0]);for(i=0;i<UP_CODE_BYTES;i++)assert(!code[i]);
 if(expect_ok){assert(!strcmp(last_hdv,expected_name)&&!strcmp(hdv,expected_name));assert(merged);free(merged);}
 else {assert(!strcmp(hdv,"sentinel"));assert(!merged);}
 hdv_lookups=ini_lookups=loader_calls=merges=0;memset(&sheet,0x7f,sizeof(sheet));
 ok=phys_sheet("cars/team/car.veh",NULL,NULL,0,&sheet);
 assert(ok==expect_ok && hdv_lookups==expect_ok && loader_calls==expect_ok && merges==expect_ok);
 if(expect_ok)assert(sheet.ok==1 && !strcmp(last_hdv,expected_name));else assert(sheet.ok==0);
}
static void ordinary(const char *text,int expect_ok,const char *name){run(text,SIZE_MAX,expect_ok,name);}
int main(void){char text[40000],name[128],longline[300];int i;
 ordinary("HDVehicle=good\n",1,"good");ordinary(NULL,0,NULL);ordinary("Other=1\n",0,NULL);ordinary("HDVehicle=\n",0,NULL);
 ordinary("HDVehicle=old\nHDVehicle=new\n",1,"new");
 for(i=62;i<=64;i++){memset(name,'x',(size_t)i);name[i]=0;snprintf(text,sizeof(text),"HDVehicle=%s\n",name);ordinary(text,i<=63,name);}
 memset(longline,' ',sizeof(longline)-1);longline[sizeof(longline)-1]=0;
 snprintf(text,sizeof(text),"HDVehicle=good%s\n",longline);ordinary(text,0,NULL);
 snprintf(text,sizeof(text),"HDVehicle=good\n%sHDVehicle=other\n",longline);ordinary(text,0,NULL);
 snprintf(text,sizeof(text),"HDVehicle=good\nOther=%s\n",longline);ordinary(text,0,NULL);
 memset(longline,'x',sizeof(longline));longline[255]=0;snprintf(text,sizeof(text),"//%s\nHDVehicle=good\n",longline+2);ordinary(text,1,"good");
 longline[255]='x';longline[256]=0;snprintf(text,sizeof(text),"//%s\nHDVehicle=good\n",longline+2);ordinary(text,0,NULL);
 strcpy(text,"HDVehicle=good\n");for(i=0;i<767;i++)strcat(text,"Other=1\n");ordinary(text,1,"good");strcat(text,"HDVehicle=other\n");ordinary(text,0,NULL);
 {static const char data[]="HDVehicle=good\n\0HDVehicle=other\n";run(data,sizeof(data)-1,0,NULL);}
 memset(name,'x',64);name[64]=0;snprintf(text,sizeof(text),"[A]\nHDVehicle=%s\n[B]\nHDVehicle=good\n",name);ordinary(text,0,NULL);
 ordinary("HDVehicle=good\n",1,"good");puts("HDV reference bounds: ok");return 0;
}
