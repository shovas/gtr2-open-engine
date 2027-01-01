/* SPDX-License-Identifier: MPL-2.0 */
/* Actual selector bodies and scene parser; external services use 99dg stubs. */
#include "../tools/filefuzz/whole_track.c"
#include <assert.h>
#include <stdio.h>
extern const uint8_t *g_ff_in;
static const unsigned char *bytes;static size_t bytes_n;
static int have_scn,have_trk,stat_ok,reads,stat_calls;
static int fixture_sibling(const char *g,const char *ext,char *out,size_t cap){(void)g;str_copy(out,cap,!strcmp(ext,".scn")?"scene.scn":"scene.trk");return 1;}
static int fixture_read_file(const char *p,uint8_t **out,size_t *n){int ok=!strcmp(p,"scene.scn")?have_scn:have_trk;reads++;if(!ok)return 0;*out=malloc(bytes_n+1);assert(*out);memcpy(*out,bytes,bytes_n);(*out)[bytes_n]=0;*n=bytes_n;return 1;}
static int fixture_plat_stat(const char *p,PlatStat *st){(void)st;assert(!strcmp(p,"scene.trk"));stat_calls++;return stat_ok?0:-1;}
#include "selectors.inc"
typedef int (*selector)(const char *,char *,size_t,uint8_t **,size_t *,int *);
static void selection(selector fn,const unsigned char *data,size_t len,int scn,int trk,int stat,int rc_expected,int stub_expected,int request_expected){
 char path[PATH_CAP];uint8_t *text=NULL;size_t size=0;int stub=0,rc,n=0;
 bytes=data;bytes_n=len;have_scn=scn;have_trk=trk;stat_ok=stat;reads=stat_calls=0;
 assert(g_ff_in==NULL);track_unload();assert(!g_reqs&&!g_sinst&&!g_req_cap&&!g_sinst_n&&!g_sinst_cap);
 scene_defaults();assert(scene_tables_alloc());
 rc=fn("track.gdb",path,sizeof(path),&text,&size,&stub);assert(rc==rc_expected);
 if(!rc){assert(!text);goto cleanup;}
 assert(stub==stub_expected);
 if(stub){assert(size==strlen("SearchPath=.\n")&&!memcmp(text,"SearchPath=.\n",size));}
 else {assert(size==len&&!memcmp(text,data,len));}
 assert(!strcmp(path,scn?"scene.scn":"scene.trk"));
 if(scn)assert(reads==1&&!stat_calls);
 parse_scn((const char*)text,"GameData/Locations/Fuzz",&g_reqs,&n);
 assert(n==request_expected);
 if(n){assert(g_reqs&&!strcmp(g_reqs[0].name,"Road")&&!strcmp(g_reqs[0].file,"road.gmt"));}
cleanup:
 free(text);track_unload();assert(!g_reqs&&!g_sinst&&!g_req_cap&&!g_sinst_n&&!g_sinst_cap);
}
int main(void){
 const char *lower="instance=Road\n{\n MeshFile=road.gmt\n}\n";
 const char *mixed=" \tinsTance=Road\n{\n MeshFile=road.gmt\n}\n";
 const char *starts[]={"cubeasf\n", "misc=1\n", "legacy=1\n", "version=1\n", "searchpath=.\n"};
 char combined[180];size_t i;
 const unsigned char lower_binary[]={'i',0,0xff},lower_binary_indented[]={' ', '\t','i',0,0xff};
 const char *plain="Instance=Road\n{\n MeshFile=road.gmt\n}\n";
 const char *indented=" \tInstance=Road\n{\n MeshFile=road.gmt\n}\n";
 const char *cube="\tCUBEASF\nInstance=Road\n{\n MeshFile=road.gmt\n}\n";
 const char *search="  SearchPath=.\nInstance=Road\n{\n MeshFile=road.gmt\n}\n";
 const char *comment="// hi\r\nInstance=Road\n{\n MeshFile=road.gmt\n}\n";
 const char *crlf=" \t\r\nInstance=Road\n{\n MeshFile=road.gmt\n}\n";
 const unsigned char nul[]={ ' ',0,'S' },unknown[]={'\t',0xff},collision[]={' ','S',0,0xff};
 selection(baseline_select,(const unsigned char*)lower,strlen(lower),0,1,1,1,1,0);
 selection(baseline_select,(const unsigned char*)mixed,strlen(mixed),0,1,1,1,1,0);
 selection(current_select,(const unsigned char*)lower,strlen(lower),0,1,1,1,0,1);
 selection(current_select,(const unsigned char*)mixed,strlen(mixed),0,1,1,1,0,1);
 for(i=0;i<sizeof(starts)/sizeof(starts[0]);i++){
  snprintf(combined,sizeof(combined),"%s%s",starts[i],plain);
  selection(current_select,(const unsigned char*)combined,strlen(combined),0,1,1,1,0,1);
  selection(baseline_select,(const unsigned char*)combined,strlen(combined),0,1,1,1,i==4?0:1,i==4?1:0);
 }
 selection(baseline_select,lower_binary,sizeof(lower_binary),0,1,1,1,1,0);
 selection(current_select,lower_binary,sizeof(lower_binary),0,1,1,1,0,0);
 selection(baseline_select,lower_binary_indented,sizeof(lower_binary_indented),0,1,1,1,1,0);
 selection(current_select,lower_binary_indented,sizeof(lower_binary_indented),0,1,1,1,0,0);
 selection(baseline_select,(const unsigned char*)indented,strlen(indented),0,1,1,1,0,1);
 selection(current_select,(const unsigned char*)indented,strlen(indented),0,1,1,1,0,1);
 selection(current_select,(const unsigned char*)plain,strlen(plain),0,1,1,1,0,1);
 selection(current_select,(const unsigned char*)cube,strlen(cube),0,1,1,1,0,1);
 selection(current_select,(const unsigned char*)search,strlen(search),0,1,1,1,0,1);
 selection(current_select,(const unsigned char*)comment,strlen(comment),0,1,1,1,0,1);
 selection(current_select,(const unsigned char*)crlf,strlen(crlf),0,1,1,1,0,1);
 selection(current_select,(const unsigned char*)" \t",2,0,1,1,1,1,0);
 selection(current_select,(const unsigned char*)" ",1,0,1,1,1,1,0);
 selection(current_select,(const unsigned char*)"\t",1,0,1,1,1,1,0);
 selection(current_select,nul,sizeof(nul),0,1,1,1,1,0);
 selection(current_select,unknown,sizeof(unknown),0,1,1,1,1,0);
 selection(current_select,collision,sizeof(collision),0,1,1,1,0,0);
 selection(current_select,(const unsigned char*)indented,strlen(indented),1,1,1,1,0,1);
 selection(current_select,(const unsigned char*)"",0,0,0,1,1,1,0);
 selection(current_select,(const unsigned char*)"",0,0,0,0,0,0,0);
 selection(current_select,(const unsigned char*)indented,strlen(indented),0,1,1,1,0,1);
 puts("TRK ASCII case selector to real scene parser passed");return 0;
}
