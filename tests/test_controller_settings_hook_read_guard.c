/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <math.h>
#include "controls.h"
#include "iniline.h"
#define PATH_CAP 512
#define SEASON_KEYS 26
static char events[256], controller[32768], options[4096];
static int fail_read, fail_write, fail_options, profile_ok, slots_count, ctrl_writes, options_writes, options_removes, platform_id;
static void ev(char c){size_t n=strlen(events);assert(n+1<sizeof(events));events[n]=c;events[n+1]=0;}
static void *xmalloc(size_t n){void *p=malloc(n);assert(p);return p;}
static void *xrealloc(void *p,size_t n){p=realloc(p,n);assert(p);return p;}
static char *xstrdup(const char *s){size_t n=strlen(s)+1;char *p=xmalloc(n);memcpy(p,s,n);return p;}
static void str_copy(char *d,size_t n,const char *s){if(n)snprintf(d,n,"%s",s);}
static const char *profile_current(void){return "Alice";}
static int profile_save(void){ev('P');return profile_ok;}
static void profile_set_number(const char *s,const char *k,float v){(void)s;(void)k;(void)v;ev('N');}
static void profile_set_text(const char *s,const char *k,const char *v){(void)s;(void)k;(void)v;ev('T');}
int plat_remove(const char *p){assert(!strcmp(p,"options"));ev('X');options_removes++;options[0]=0;return 0;}
static int write_file(const char *p,const void *v,size_t n){char *dst;size_t cap; if(!strcmp(p,"control")){ev('W');ctrl_writes++;if(fail_write)return 0;dst=controller;cap=sizeof(controller);}else{assert(!strcmp(p,"options"));ev('O');options_writes++;if(fail_options)return 0;dst=options;cap=sizeof(options);}assert(n<cap);memcpy(dst,v,n);dst[n]=0;return 1;}
/* The settings module has its own path/player storage, distinct from controls. */
static char settings_path[PATH_CAP]="options",settings_player[64]="Alice";
#define g_path settings_path
#define g_player settings_player
static int (*g_ctrl_save)(const char *);
#include "settings_decl.inc"
static Value g_values[4]; static int g_value_count; static Text g_texts[1]; static int g_text_count;
#include "settings_body.inc"
#undef g_path
#undef g_player
static char g_path[PATH_CAP]="control",g_player[64]="Alice",g_slots_path[PATH_CAP]="slots";
static int g_game=1,g_game_test;
int plat_id(void){return platform_id;}
void plat_joy_memory_save(void){ev('L');slots_count++;}
static int read_file(const char *p,uint8_t **out,size_t *size){size_t n;assert(!strcmp(p,"control"));ev('R');if(fail_read||!controller[0])return 0;n=strlen(controller);*out=xmalloc(n+1);memcpy(*out,controller,n+1);*size=n;return 1;}
static void parent_of(const char *p,char *d,size_t n){(void)p;str_copy(d,n,"dir");}
static void make_dirs(const char *p){assert(!strcmp(p,"dir"));ev('D');}
/* No game-written comments are available in the fake corpus. */
static void game_comment(const uint8_t *p,size_t n,const char *k,char *out,size_t cap){(void)p;(void)n;(void)k;if(cap)out[0]=0;}
#include "controls_decl.inc"
static Binding g_bind[CTL_COUNT];
#include "controls.inc"
static void reset(void){
 memset(g_values,0,sizeof(g_values));g_value_count=1;g_text_count=0;
 str_copy(g_values[0].key,sizeof(g_values[0].key),"Auto Reverse");g_values[0].kept=1;g_values[0].own=1;
 str_copy(controller,sizeof(controller),"[ Input ]\nUnrelated=\"keep\"\n");options[0]=events[0]=0;
 str_copy(g_path,sizeof(g_path),"control");str_copy(g_player,sizeof(g_player),"Alice");str_copy(g_slots_path,sizeof(g_slots_path),"slots");str_copy(settings_path,sizeof(settings_path),"options");str_copy(settings_player,sizeof(settings_player),"Alice");
 g_ctrl_save=ctrl_keys_hook;platform_id=PLAT_PC;fail_options=fail_read=fail_write=slots_count=ctrl_writes=options_writes=options_removes=g_game_test=0;g_game=1;profile_ok=1;
}
static void digest(const char *label){
 uint64_t h=UINT64_C(14695981039346656037);size_t i,n=strlen(controller);
 for(i=0;i<n;i++){h^=(unsigned char)controller[i];h*=UINT64_C(1099511628211);}
 printf("%s bytes=%zu fnv1a64=%016llx events=%s\n",label,n,(unsigned long long)h,events);
}
int main(void){
 char saved[sizeof(controller)];
 reset();settings_save();assert(!strcmp(events,"RDWLPX"));assert(strstr(controller,"Unrelated=\"keep\"")&&strstr(controller,"Auto Reverse=\"1\""));assert(!g_values[0].own&&g_values[0].ctrl&&slots_count==1);digest("normal");
 reset();fail_read=1;settings_save();assert(!strcmp(events,"RPO"));assert(strstr(controller,"Unrelated")&&g_values[0].own&&!g_values[0].ctrl&&!ctrl_writes&&!slots_count);digest("failed-read-preserved");fail_read=0;events[0]=0;settings_save();assert(!strcmp(events,"RDWLPX")&&strstr(controller,"Unrelated")&&!g_values[0].own&&g_values[0].ctrl);
 reset();fail_read=1;g_ctrl_save=guarded_ctrl_keys_hook;settings_save();assert(!strcmp(events,"RPO"));assert(strstr(controller,"Unrelated")&&g_values[0].own&&!g_values[0].ctrl&&!ctrl_writes);fail_read=0;events[0]=0;settings_save();assert(!strcmp(events,"RDWLPX")&&strstr(controller,"Unrelated")&&!g_values[0].own);
 reset();fail_write=1;settings_save();assert(!strcmp(events,"RDWPO")&&strstr(controller,"Unrelated")&&g_values[0].own&&!g_values[0].ctrl&&!slots_count);fail_write=0;events[0]=0;settings_save();assert(!strcmp(events,"RDWLPX")&&!g_values[0].own);
 reset();str_copy(settings_player,sizeof(settings_player),"Bob");settings_save();assert(!strcmp(events,"PO")&&!ctrl_writes&&g_values[0].own);
 reset();g_values[0].own=0;settings_save();assert(!strcmp(events,"PX")&&!ctrl_writes);
 reset();str_copy(g_values[0].key,sizeof(g_values[0].key),"RACECOND_weather");settings_save();assert(!strcmp(events,"PX")&&!ctrl_writes&&g_values[0].own);
 reset();g_slots_path[0]=0;settings_save();assert(!strcmp(events,"RDWPX")&&ctrl_writes==1&&!slots_count);
 reset();g_game_test=1;settings_save();assert(!strcmp(events,"PO")&&!ctrl_writes);
 reset();g_path[0]=0;settings_save();assert(!strcmp(events,"PO")&&!ctrl_writes);
 reset();controller[0]=0;settings_save();assert(!strcmp(events,"RPO")&&!ctrl_writes&&g_values[0].own);
 reset();controller[0]=0;g_ctrl_save=guarded_ctrl_keys_hook;settings_save();assert(!strcmp(events,"RPO")&&!ctrl_writes&&g_values[0].own);
 reset();settings_save();str_copy(saved,sizeof(saved),controller);reset();str_copy(controller,sizeof(controller),saved);settings_save();assert(!strcmp(events,"RDLPX") && !ctrl_writes && slots_count==1 && !g_values[0].own);
 reset();fail_read=1;profile_ok=0;settings_save();assert(!strcmp(events,"RP")&&strstr(controller,"Unrelated")&&g_values[0].own&&!options_writes);
 reset();fail_read=1;fail_options=1;settings_save();assert(!strcmp(events,"RPO")&&strstr(controller,"Unrelated")&&g_values[0].own&&options_writes==1&&!options[0]);
 reset();g_game=0;platform_id=PLAT_VITA;fail_read=1;settings_save();assert(!strcmp(events,"RPO")&&!ctrl_writes&&g_values[0].own&&!slots_count);
 reset();g_game=0;platform_id=PLAT_VITA;settings_save();assert(!strcmp(events,"RDWPX")&&ctrl_writes==1&&!g_values[0].own&&!slots_count);
 reset();fail_read=1;assert(write_ctrl_file(g_path,1,0,0));assert(!strcmp(events,"RDW")&&ctrl_writes==1&&!strstr(controller,"Unrelated"));
 reset();assert(write_ctrl_file(g_path,1,0,1));assert(!strcmp(events,"DW")&&ctrl_writes==1&&!strstr(controller,"Unrelated"));
 reset();profile_ok=0;settings_save();assert(!strcmp(events,"RDWLP")&&!options_writes&&!options_removes&&!g_values[0].own);
 puts("controller save hook synthetic model passed");return 0;
}
