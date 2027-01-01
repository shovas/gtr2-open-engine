/* SPDX-License-Identifier: MPL-2.0 */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "iniline.h"
#define PATH_CAP 512
typedef struct { char name[128]; } PlatJoyInfo;
static char g_path[]="current",g_root[]="root",g_player[]="player",store[2048],events[256];
static int g_game=1, fail_current, fail_write, hook_mode, special_ok, generic_ok, writes, candidate;
static const char *preset="[ Input ]\nShared=\"preset\"\n";
static void ev(char c){size_t n=strlen(events);assert(n+1<sizeof(events));events[n]=c;events[n+1]=0;}
static void *xmalloc(size_t n){void *p=malloc(n);assert(p);return p;}
static void *xrealloc(void *p,size_t n){p=realloc(p,n);assert(p);return p;}
static char *xstrdup(const char *s){size_t n=strlen(s)+1;char *p=xmalloc(n);memcpy(p,s,n);return p;}
static void str_copy(char *d,size_t n,const char *s){if(n)snprintf(d,n,"%s",s);}
static int preset_find(const char *r,const char *n,char *o,size_t c){(void)r;ev('F');if(!strcmp(n,"LogitechG27")?!special_ok:!generic_ok)return 0;str_copy(o,c,"preset");return 1;}
static int preset_dirs(const char *r,char d[2][PATH_CAP]){(void)r;str_copy(d[0],PATH_CAP,"dir");return 1;}
static void ctl_log(const char *s,...){(void)s;}
/* Fake hook: 0 no-op, 1 successful publication, 2 reported failure/no write. */
static void settings_save(void){ev('S');if(hook_mode==1){ev('H');str_copy(store,sizeof(store),"[ Input ]\nPending=\"saved\"\n");}else if(hook_mode==2)ev('h');}
static int read_file(const char *p,uint8_t **out,size_t *n){const char *v;if(!strcmp(p,"preset")){ev('P');v=preset;}else{assert(!strcmp(p,"current"));ev('R');if(fail_current||!store[0])return 0;v=store;}*n=strlen(v);*out=xmalloc(*n+1);memcpy(*out,v,*n+1);return 1;}
static void parent_of(const char *p,char *d,size_t n){(void)p;str_copy(d,n,"dir");}
static void make_dirs(const char *p){assert(!strcmp(p,"dir"));ev('D');}
static int write_file(const char *p,const void *v,size_t n){assert(!strcmp(p,"current"));ev('W');writes++;if(fail_write)return 0;assert(n<sizeof(store));memcpy(store,v,n);store[n]=0;return 1;}
static void slots_save(void){ev('L');} static const char *profile_current(void){return "profile";}
static void settings_load(const char *r,const char *p){(void)r;(void)p;ev('T');}
static void game_load(const char *p){(void)p;ev('G');} static void read_bindings(const char *p,int i){(void)p;(void)i;ev('B');}
static void settings_controller_flush(void){ev('X');} static void controls_reset_defaults(void){ev('V');}
static int plat_joy_info(int i,PlatJoyInfo *j){(void)i;str_copy(j->name,sizeof(j->name),"Logitech G27 Racing Wheel");return 1;}
static void game_basic_preset(int n){(void)n;ev('A');} static void controls_save(void){ev('C');}
#include "body.inc"
static void reset(void){str_copy(store,sizeof(store),"[ Input ]\nShared=\"old\"\nUnrelated=\"keep\"\n");events[0]=0;fail_current=fail_write=hook_mode=writes=candidate=0;special_ok=generic_ok=1;}
static int call(void){return candidate?candidate_load("LogitechG27","Load"):file_load("LogitechG27","Load");}
int main(void){
 reset();assert(call());assert(!strcmp(events,"FPSRDWLTG"));assert(strstr(store,"Unrelated=\"keep\"")&&strstr(store,"Shared=\"preset\""));
 reset();fail_current=1;assert(call());assert(!strcmp(events,"FPSRDWLTG")&&!strstr(store,"Unrelated"));
 reset();fail_current=1;candidate=1;assert(!call());assert(!strcmp(events,"FPSR")&&strstr(store,"Unrelated"));
 reset();store[0]=0;candidate=1;assert(!call()&&!writes);reset();store[0]=0;assert(call()&&writes==1);
 reset();special_ok=0;assert(!call()&&!strcmp(events,"F"));
 reset();fail_write=1;assert(!call()&&!strcmp(events,"FPSRDW")&&strstr(store,"Unrelated"));
 reset();hook_mode=1;assert(call()&&strstr(store,"Pending=\"saved\""));
 reset();hook_mode=2;assert(call()&&strstr(store,"Unrelated")&&strchr(events,'h'));
 reset();special_ok=0;controls_basic(2);assert(!strcmp(events,"FFPSRDWLTG"));
 reset();special_ok=generic_ok=0;controls_basic(2);assert(!strcmp(events,"FFAC"));
 reset();fail_current=1;fail_write=1;controls_basic(2);assert(!strcmp(events,"FPSRDWFPSRDWAC"));
 reset();fail_current=1;candidate_basic(2);assert(!strcmp(events,"FPSRFPSRAC")&&strstr(store,"Unrelated"));
 reset();fail_current=1;candidate=1;assert(!call());fail_current=0;assert(call()&&strstr(store,"Unrelated"));
 puts("preset flow synthetic model passed");return 0;
}
