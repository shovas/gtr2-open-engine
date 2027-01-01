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
static int ini_lookups, loader_calls;
static char loader_arg[PATH_CAP], last_ini[PATH_CAP];
typedef struct {int ok;} PhysSheet;
int read_file(const char *p,uint8_t **out,size_t *size){(void)p;if(!veh_text)return 0;*size=veh_size == SIZE_MAX ? strlen(veh_text) : veh_size;*out=malloc(*size+1);assert(*out);memcpy(*out,veh_text,*size);(*out)[*size]=0;return 1;}
void parent_of(const char *path,char *out,size_t cap){(void)path;str_copy(out,cap,"cars/team");}
static const char *vref_vehicles_dir(void){return "cars";}
int veh_ref_find(const char *dir,const char *root,const char *name,const char *ext,char *out,size_t cap){(void)dir;(void)root;if(!strcasecmp(ext,".INI")){ini_lookups++;str_copy(last_ini,sizeof(last_ini),name);}str_copy(out,cap,name);return 1;}
void upfile_load(UpFile *u,const char *path){u->types=0;loader_calls++;str_copy(loader_arg,sizeof(loader_arg),path);}
void upfile_code_pack(const UpFile *u,const int *l,unsigned char *code,int bytes){(void)u;(void)l;memset(code,0,(size_t)bytes);}
static const unsigned char *up_code_of(const char *v,int ai){(void)v;(void)ai;return 0;}
static void up_levels(UpFile *u,const char *d,int ai,const char *ic,const char *cls,const unsigned char *code,int *levels){(void)u;(void)d;(void)ai;(void)ic;(void)cls;(void)code;(void)levels;}
static void load_note(const char *fmt,...){(void)fmt;}
static char *up_merge(const char *p,const UpFile *u,const int *l){char *s=malloc(1);(void)p;(void)u;(void)l;assert(s);*s=0;return s;}
static void up_apply(const UpFile *u,const UpPick *p,int n,int *l){(void)u;(void)p;(void)n;(void)l;}
static int sheet_of(const char *p,const char *d,PhysSheet *s){(void)p;(void)d;s->ok=1;return 1;}
#include "bodies.inc"
static void run_bytes(const char *text,size_t size,int expected_lookup,int expect_hdv){
    static UpFile up;static Kv probe[KV_MAX];KvParseObservation observed;int levels[UP_TYPES];char hdv[PATH_CAP];PhysSheet sheet;
    veh_text=text;veh_size=size;
    if(expect_hdv && read_kv_observed("x",probe,KV_MAX,&observed)>0 &&
       (observed.line_clipped || observed.hdvehicle_value_clipped || observed.unconsumed_tail || observed.embedded_nul))expect_hdv=0;
    ini_lookups=loader_calls=0;veh_up_levels("cars/team/car.veh",0,&up,levels);
    assert(ini_lookups==expected_lookup);assert(loader_calls==1);assert(expected_lookup || !loader_arg[0]);
    ini_lookups=loader_calls=0;assert(veh_hdv_merged("cars/team/car.veh",0,hdv,sizeof(hdv),NULL,0,NULL,NULL)==expect_hdv);
    assert(ini_lookups==expected_lookup);assert(!expect_hdv || loader_calls==1);assert(expected_lookup || !expect_hdv || !loader_arg[0]);
    ini_lookups=loader_calls=0;assert(phys_sheet("cars/team/car.veh",NULL,NULL,0,&sheet)==expect_hdv);
    assert(ini_lookups==expected_lookup);assert(!expect_hdv || loader_calls==1);assert(expected_lookup || !expect_hdv || !loader_arg[0]);
}
static void run(const char *text,int expected_lookup){run_bytes(text,SIZE_MAX,expected_lookup,!!text);}
static void parse_check(const char *text,int line,int value,int tail){
    static Kv observed[KV_MAX],legacy[KV_MAX];KvParseObservation info;int a,b;
    a=parse_kv_observed(text,observed,KV_MAX,0,&info);b=parse_kv(text,legacy,KV_MAX,0);
    assert(a==b && !memcmp(observed,legacy,(size_t)a*sizeof(Kv)));
    if(info.line_clipped!=line || info.upgrades_value_clipped!=value || info.unconsumed_tail!=tail)fprintf(stderr,"expected %d %d %d, got %d %d %d, first %.30s\n",line,value,tail,info.line_clipped,info.upgrades_value_clipped,info.unconsumed_tail,text);
    assert(info.line_clipped==line && info.upgrades_value_clipped==value && info.unconsumed_tail==tail);
}
int main(void){char text[40000],name[128],longline[300];int i;
 run("HDVehicle=car\n",0);
 run("HDVehicle=car\nUpgrades=good\n",1);parse_check("HDVehicle=car\nUpgrades=good\n",0,0,0);
 run("HDVehicle=car\nUpgrades=old\nUpgrades=new\n",1);assert(!strcmp(last_ini,"new"));
 parse_check("[A]\nUpgrades=good\nValue=1\nValue+=2\n[B]\nUpgrades=other\n",0,0,0);
 run("HDVehicle=car\n[A]\nUpgrades=old\n[B]\nUpgrades=new\n",1);
 for(i=62;i<=64;i++){memset(name,'x',(size_t)i);name[i]=0;snprintf(text,sizeof(text),"HDVehicle=car\nUpgrades=%s\n",name);parse_check(text,0,i==64,0);run(text,i<=63);}
 memset(longline,' ',sizeof(longline)-1);longline[sizeof(longline)-1]=0;
 snprintf(text,sizeof(text),"HDVehicle=car\nUpgrades=good%s\n",longline);parse_check(text,1,0,0);run(text,0);
 memset(longline,'x',sizeof(longline));longline[sizeof(longline)-1]=0;
 snprintf(text,sizeof(text),"HDVehicle=car\nOther=%s\nUpgrades=good\n",longline);parse_check(text,1,0,0);run(text,0);
 snprintf(text,sizeof(text),"HDVehicle=car\nUpgrades=good\n// %s Upgrades=other\n",longline);parse_check(text,1,0,0);run(text,0);
 memset(longline,' ',sizeof(longline)-1);longline[sizeof(longline)-1]=0;
 snprintf(text,sizeof(text),"HDVehicle=car\nUpgrades=good\n%sUpgrades=other\n",longline);parse_check(text,1,0,0);run(text,0);
 /* Exactly 255 characters in a physical line fit; 256 do not. */
 memset(longline,'x',sizeof(longline));longline[255]=0;snprintf(text,sizeof(text),"HDVehicle=car\n//%s\nUpgrades=good\n",longline+2);parse_check(text,0,0,0);run(text,1);
 longline[255]='x';longline[256]=0;snprintf(text,sizeof(text),"HDVehicle=car\n//%s\nUpgrades=good\n",longline+2);parse_check(text,1,0,0);run(text,0);
 strcpy(text,"HDVehicle=car\nUpgrades=good\n");for(i=0;i<766;i++)strcat(text,"Other=1\n");parse_check(text,0,0,0);run(text,1);
 strcat(text,"Upgrades=other\n");parse_check(text,0,0,1);run(text,0);
 { KvParseObservation obs={1,1,1,1,1,1};static Kv kv[KV_MAX];veh_text=NULL;assert(read_kv_observed("x",kv,KV_MAX,&obs)==-1);assert(!obs.line_clipped&&!obs.upgrades_value_clipped&&!obs.unconsumed_tail&&!obs.embedded_nul);veh_text="Upgrades=good\n";assert(read_kv_observed("x",kv,KV_MAX,&obs)==1);assert(!obs.line_clipped&&!obs.upgrades_value_clipped&&!obs.unconsumed_tail&&!obs.embedded_nul); }
 {
    static const char hidden[]="HDVehicle=car\nUpgrades=good\n\0Upgrades=other\n";
    static const char leading[]="\0HDVehicle=car\nUpgrades=good\n";
    static const char final[]="HDVehicle=car\nUpgrades=good\n\0";
    static const char normal[]="HDVehicle=car\nUpgrades=good\n";
    static Kv kv[KV_MAX];KvParseObservation obs;
    veh_text=hidden;veh_size=sizeof(hidden)-1;assert(read_kv_observed("x",kv,KV_MAX,&obs)==2 && obs.embedded_nul);
    assert(parse_kv(hidden,kv,KV_MAX,0)==2); /* legacy parser ends at first NUL */
    run_bytes(hidden,sizeof(hidden)-1,0,1);
    veh_text=leading;veh_size=sizeof(leading)-1;assert(read_kv_observed("x",kv,KV_MAX,&obs)==0 && obs.embedded_nul);
    run_bytes(leading,sizeof(leading)-1,0,0);
    veh_text=final;veh_size=sizeof(final)-1;assert(read_kv_observed("x",kv,KV_MAX,&obs)==2 && obs.embedded_nul);
    run_bytes(final,sizeof(final)-1,0,1); /* final NUL is within returned bytes */
    run_bytes(normal,sizeof(normal)-1,1,1); /* appended C sentinel is outside returned bytes */
    veh_text=NULL;veh_size=SIZE_MAX;assert(read_kv_observed("x",kv,KV_MAX,&obs)==-1 && !obs.embedded_nul);
    veh_text=normal;veh_size=sizeof(normal)-1;assert(read_kv_observed("x",kv,KV_MAX,&obs)==2 && !obs.embedded_nul);
 }
 run(NULL,0);run("HDVehicle=car\nUpgrades=good\n",1);
 puts("physics upgrade reference truncation: ok");return 0;}
