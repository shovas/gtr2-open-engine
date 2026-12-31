/* Production transition and path bodies; I/O and game_load are observational seams. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#define PATH_CAP 512
#define CTL_COUNT 1
#define PORT_VITA_PAD_BINDINGS 1
typedef struct { int device, code; } Binding;
static char g_root[PATH_CAP],g_path[PATH_CAP],g_slots_path[PATH_CAP],g_keep_path[PATH_CAP];
static Binding g_bind[CTL_COUNT],g_keep_bind[CTL_COUNT];
static int g_game,g_game_test,g_bind_game,g_keep_game,g_keep_bind_game,g_cap_cmd,g_cap_all_keys0;
static int vita,loads,slots_resets,searches,reads;
static char last_dir[PATH_CAP];
static void str_copy(char *out,size_t cap,const char *s) { if (cap) snprintf(out,cap,"%s",s?s:""); }
static const char *plat_own_root(const char *s){ return s; }
static const char *settings_string(const char *key,const char *fallback){(void)key;return fallback;}
static int find_ci(const char *dir,const char *name,char *out,size_t cap){(void)name;(void)out;(void)cap;searches++;str_copy(last_dir,sizeof(last_dir),dir);return 0;}
static void tables(void){}
static int port_on(int key){(void)key;return vita;}
static const char *profile_current(void){return "Alice";}
static int ctrl_keys_hook(const char *p){(void)p;return 0;}
static void settings_on_controller_save(int (*f)(const char *)){(void)f;}
static int read_bindings(const char *path,int *hud){(void)hud;reads++;return path[0]!=0;}
static void defaults(void){}
static void migrate_dpad(void){}
static void controls_save(void){}
static void settings_controller_flush(void){}
static void basic_labels(void){}
static void game_load(const char *player);
#include "controller_lifecycle_bodies.inc"
/* The real game_load invokes game_path and slots_path then calls plat_joy_memory unless test mode;
 * this seam records these calls only and cannot prove platform or production game_load behavior. */
static void game_load(const char *player){loads++;game_path(player,g_path,sizeof(g_path));if(!g_game_test){slots_path(g_path,g_slots_path,sizeof(g_slots_path));slots_resets++;}}
/* Exercise actual find_ci with synthetic cached and physical listings. */
typedef struct { char name[16]; } PlatDirEntry;
typedef struct { int count; const char *names; int offs[1]; } FsDir;
static int cached, emitted;
static const FsDir listing={1,"Foo",{0}};
static int fs_cached(void){return cached;}
static const FsDir *fs_dir(const char *d){(void)d;return &listing;}
static int fs_entry(const FsDir *d,const char *n,int flags){(void)d;(void)n;(void)flags;return 0;}
static int plat_dir_open(const char *d){(void)d;emitted=0;return 1;}
static int plat_dir_read(int fd,PlatDirEntry *e){(void)fd;if(emitted++)return 0;strcpy(e->name,"Foo");return 1;}
static int plat_dir_close(int fd){(void)fd;return 0;}
static int name_fs_cmp(const char *a,const char *b){return strcasecmp(a,b);}
#define find_ci actual_find_ci
#include "find_ci_body.inc"
#undef find_ci
int main(void){char big[701],old[PATH_CAP];
 memset(big,'x',700);big[700]=0;
 controls_load("rootA");assert(g_game&&strstr(g_path,"rootA/UserData/Alice/Controller.ini"));
 controls_set_player(big,"Bob");assert(strstr(g_path,"rootA/UserData/Bob/Controller.ini"));
 controls_set_player("rootC","Carol");assert(strstr(g_path,"rootA/UserData/Carol/Controller.ini"));
 controls_load(big);assert(strlen(g_root)==PATH_CAP-1&&searches&&strlen(last_dir)==PATH_CAP-1);
 controls_set_player("rootC","Carol");assert(strlen(g_root)==PATH_CAP-1);
 controls_load("rootC");assert(!strcmp(g_root,"rootC")&&strstr(g_path,"rootC/UserData/Alice/Controller.ini"));
 vita=1;controls_set_player("rootV","Bob");assert(!g_game&&strstr(g_path,"rootV/UserData/Controller/PS Vita.ini"));
 vita=0;controls_set_player("rootC","Carol");assert(g_game&&strstr(g_path,"rootV/UserData/Carol/Controller.ini"));
 str_copy(old,sizeof(old),g_path);controls_test_game(1);assert(g_game_test);controls_test_game(0);assert(!g_game_test&&!strcmp(old,g_path));
 {char result[8]; for(cached=0;cached<=1;cached++) {result[0]=0;assert(!actual_find_ci("ab","foo",result,6));assert(actual_find_ci("ab","foo",result,7));assert(actual_find_ci("ab","foo",result,8));assert(!strcmp(result,"ab/Foo"));}}
 {char ctrl[513], slot[512];memset(ctrl,'a',504);strcpy(ctrl+504,".ini");slots_path(ctrl,slot,sizeof(slot));assert(strlen(slot)==510);memset(ctrl,'a',507);strcpy(ctrl+507,".ini");slots_path(ctrl,slot,sizeof(slot));assert(strlen(slot)==511&&strcmp(slot+505,".slots"));}
 printf("PASS lifecycle source seams: game_load calls=%d slot seam=%d directory lookups=%d Vita reads=%d\n",loads,slots_resets,searches,reads);return 0;}
