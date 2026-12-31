/* Controller/PC slot state bodies. Lock, hardware, config and storage are non-mutating seams. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
#define CTL_COUNT 1
#define PLAT_JOY_SLOTS_MAX 16
#define PLAT_JOY_SLOTS 3
#define PLAT_VITA 1
#define PORT_XINPUT_PADS 1
#define PORT_ALL_CONTROLLERS 2
#define PORT_VITA_PAD_BINDINGS 3
#define PORT_KEEP_CONTROLLER_SLOTS 4
typedef struct { uint32_t d1; uint16_t d2,d3; uint8_t d4[8]; } GUID;
typedef struct { int device,code; } Binding;
typedef struct {char name[32];} PlatJoyInfo;
typedef struct {int unused;} SettingDef;
static char g_root[PATH_CAP],g_path[PATH_CAP],g_slots_path[PATH_CAP],g_player[64],g_keep_path[PATH_CAP];
static Binding g_bind[CTL_COUNT],g_keep_bind[CTL_COUNT];
static int g_game,g_game_test,g_slots,g_read_pairs,g_bind_game,g_keep_game,g_keep_bind_game,g_cap_cmd,g_cap_all_keys0;
static int g_joy_lock,keep=1,vita,mem_reads,mem_writes,ctrl_reads,slot_order,controller_order,seq,enumerations;
#include "pc_slot_state.inc"
static void AcquireSRWLockExclusive(int *p){(void)p;}
static void ReleaseSRWLockExclusive(int *p){(void)p;}
static void pc_joy_start(void){}
static int keep_on(void){return keep;}
static void pc_log(const char *s,...){(void)s;}
static void mem_log(const char *s){(void)s;}
static int mem_read(const char *p,JoyMem *m){(void)p;mem_reads++;slot_order=++seq;m[0].on=1;return 1;}
static void mem_take(int s){g_mem[s].on=1;}
static int mem_write(void){mem_writes++;return 1;}
static int slots_differ(void){return 1;}
#include "pc_slot_bodies.inc"
static void str_copy(char *o,size_t cap,const char *s){if(cap)snprintf(o,cap,"%s",s?s:"");}
static const char *plat_own_root(const char *r){(void)r;return "own";}
static const char *settings_string(const char *k,const char *d){(void)k;return d;}
static int find_ci(const char *d,const char *n,char *o,size_t cap){(void)d;(void)n;(void)o;(void)cap;return 0;}
static void tables(void){}
static float port_fixed(int p){(void)p;return 0;}
static int port_on(int p){return p==PORT_VITA_PAD_BINDINGS?vita:0;}
static void ffb_enumerate(void){enumerations++;}
static void dev_lock(void){}
static void dev_unlock(void){}
static int read_file(const char *p,uint8_t **t,size_t *z){(void)p;ctrl_reads++;controller_order=++seq;*z=2;*t=malloc(3);assert(*t);memcpy(*t,"ok",3);return 1;}
static int port_format(const uint8_t *p,size_t n){(void)p;(void)n;return 0;}
static int write_file(const char *p,const void *d,size_t n){(void)p;(void)d;(void)n;return 1;}
static int plat_remove(const char *p){(void)p;return 0;}
static int read_bindings(const char *p,int *hud){(void)p;(void)hud;return 1;}
static void ctl_log(const char *s,...){(void)s;}
static void game_load_base(void){}
static int write_ctrl_file(const char *p,int a,int b,int c){(void)p;(void)a;(void)b;(void)c;return 1;}
static int dev_info(int n,PlatJoyInfo *j){(void)n;(void)j;return 0;}
static const SettingDef *settings_find(const char *p){(void)p;return NULL;}
static void settings_set(const SettingDef *d,float f){(void)d;(void)f;}
static double settings_value(const char *s,double d){(void)s;return d;}
static void basic_labels(void){}
static void plat_keyboard_flags(int f){(void)f;}
static void ffb_reset(void){}
static void settings_controller_flush(void){}
static int plat_id(void){return 0;}
static const char *current_profile="Alice";
static const char *profile_current(void){return current_profile;}
static void settings_on_controller_save(int (*f)(const char *)){(void)f;}
static void defaults(void){}
static void migrate_dpad(void){}
static void controls_save(void);
#include "control_bodies.inc"
int main(void){int m,r;char cpath[PATH_CAP];
 controls_load("rootA");assert(g_game&&strstr(g_path,"own/UserData/Alice/Controller.ini"));assert(strstr(g_mem_path,"Alice/Controller.slots")&&g_mem_ready&&g_mem[0].on&&slot_order<controller_order);
 g_mem_placed=1;m=mem_reads;r=ctrl_reads;controls_set_player("rootB","");assert(!g_path[0]&&!g_slots_path[0]&&!g_mem_path[0]&&!g_mem_ready&&!g_mem[0].on);assert(mem_reads==m&&ctrl_reads==r&&enumerations>0);
 controls_set_player("rootC","Carol");assert(strstr(g_path,"own/UserData/Carol/Controller.ini")&&strstr(g_mem_path,"Carol/Controller.slots")&&g_mem_ready);assert(!strcmp(g_root,"rootA"));
 current_profile="Carol";snprintf(cpath,sizeof(cpath),"%s",g_path);m=mem_reads;controls_test_game(1);assert(g_game_test&&mem_reads==m&&strstr(g_mem_path,"Carol/Controller.slots"));controls_test_game(0);assert(!g_game_test&&!strcmp(g_path,cpath)&&!strcmp(g_player,"Carol")&&strstr(g_mem_path,"Carol/Controller.slots"));
 keep=0;assert(plat_joy_memory("ignored")&&!g_mem_path[0]&&!g_mem_ready&&!g_mem[0].on);m=mem_writes;plat_joy_memory_save();assert(mem_writes==m);
 printf("PASS controller integration: slot calls=%d, reads=%d, enumerations=%d\n",mem_reads,ctrl_reads,enumerations);return 0;}
