/* SPDX-License-Identifier: MPL-2.0 */
/* Extracted, unmodified current caller bodies, fake side-effect and pool seams. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#define PATH_CAP 1024
#define GAME_MODE_MULTIPLAYER 5
#define GAME_MODE_CHAMPIONSHIP 6
#define GAME_MODE_GRANDPRIX 1
#define GAME_MODE_PRACTICE 0
#define APPS_REQ_LOAD_TRACK 42
typedef struct { char path[128]; const char *classes; } CatalogItem;
typedef struct { CatalogItem *vehicles; } Catalog;
typedef struct { int id;char file[128]; } OwnedVehicle;
typedef struct { int vehicle_count,money; char path[128]; OwnedVehicle vehicles[4]; } Career;
typedef struct { char name[64];int entry_fee; } RfmSeason;
typedef struct { int unused; } CareerSeason;
typedef struct { const char *driver,*veh_file; } SeasonDrawn;
typedef struct { int unused; } SettingDef;
typedef struct { const char *name; } Page;
static Catalog catalog,*g_cat=&catalog;static CatalogItem track,car;
static Career g_career;static int g_season_vehicle,g_season_car_index[4],g_pool_valid,g_pool_count,g_game_mode,g_request;
static unsigned g_career_gen;static char g_player_name[64],g_msg[128];
static int fake_n,create_calls,draw_calls,pool_error,ffb_calls,scene_calls,ds_calls,nav_calls,career_save_calls,room_calls;static char last_nav[64];
static int tick,pool_at,save_at,ffb_at,draw_at,create_at,room_at;
static int g_field_on,g_field_n,g_field_champ,g_field_cap,g_net_field,g_no_player;
static unsigned char (*g_field_code)[9];static int field_data[16],*g_field=field_data;static char g_field_name[16][64];
static int str_eq(const char *a,const char *b){return !strcmp(a,b);}
static void str_copy(char *d,size_t n,const char *s){if(n)snprintf(d,n,"%s",s?s:"");}
static void *xmalloc(size_t n){void *p=malloc(n);if(!p)abort();return p;}
static int season_vehicle_pick(void){return -1;}
static SettingDef def;
static const SettingDef *settings_find(const char *s){(void)s;return &def;}
static float settings_get(const SettingDef *s){(void)s;return (float)fake_n;}
static void season_vehicle_filter(const RfmSeason *s,char *out,size_t n){(void)s;str_copy(out,n,"FULL");}
/* 1 = checked error hidden by void interface; 2 = genuine empty; 0 = nonempty. */
static void pool_make(const char *filter,int champ){(void)filter;(void)champ;pool_at=++tick;g_pool_count=pool_error?0:1;}
static void pool_fill(void){pool_at=++tick;g_pool_count=pool_error?0:1;}
static void career_full_path(const Career *c,const char *file,char *out,size_t n){(void)c;str_copy(out,n,file);}
static int draw_from_pool(int n,const char *const *taken,int nt,int *out){(void)n;(void)taken;(void)nt;(void)out;draw_calls++;draw_at=++tick;return 0;}
static void career_relative_file(const Career *c,const char *path,char *out,size_t n){(void)c;str_copy(out,n,path);}
static const char *veh_driver(const CatalogItem *v){(void)v;return "AI";}
static void career_season_from_settings(Career *c){(void)c;}
static int career_create_season(Career *c,const char *name,int id,const char *player,const char *mine,int n,const SeasonDrawn *drawn,int got){(void)c;(void)name;(void)id;(void)player;(void)mine;(void)n;(void)drawn;(void)got;create_calls++;create_at=++tick;return 1;}
static int vehicle_allowed(const CatalogItem *v){return v!=NULL;}
static const char *lang_tr(const char *s){return s;}
static const CatalogItem *content_selected_track(Catalog *c){(void)c;return &track;}
static void nav_open(const char *s){nav_calls++;str_copy(last_nav,sizeof(last_nav),s);}
static void ffb_start_button(void){ffb_calls++;ffb_at=++tick;}
static void season_prepare(void){}
static int settings_gtr2_mode(void){return 0;}
static Page *nav_page(void){return NULL;}
static void settings_gtr2_wetness_commit(void){}
static void ds_stop(void){ds_calls++;}
static void plr_scene(const CatalogItem *c){(void)c;scene_calls++;}
static const CareerSeason *career_current_season(const Career *c){(void)c;return NULL;}
static void career_save(Career *c){(void)c;career_save_calls++;save_at=++tick;}
static int replay_field_on(void){return 0;}
static void field_from_season(const CareerSeason *c){(void)c;}
static float settings_value(const char *s,float f){(void)s;return f;}
static float net_option(const char *s,float f){(void)s;return f;}
static int mode_opponents(void){return 2;}
static void field_room(int n){(void)n;room_calls++;room_at=++tick;}
static const char *apps_vehicle_path(void){return "player.car";}
#include "circuit_body.inc"
#include "weekend_body.inc"
#include "add_ai_body.inc"
static int champ(const char *kind,const RfmSeason *rs){
#include "champ_body.inc"
 return 0;
}
static void expect(int b,const char *s){if(!b){fprintf(stderr,"FAIL %s\n",s);exit(1);}}
static void reset(void){pool_error=create_calls=draw_calls=ffb_calls=scene_calls=ds_calls=nav_calls=g_request=career_save_calls=room_calls=0;tick=pool_at=save_at=ffb_at=draw_at=create_at=room_at=0;last_nav[0]=0;g_career.money=100;}
int main(void){
 RfmSeason rs={{0},10};unsigned char codes[2][9];str_copy(rs.name,sizeof(rs.name),"season");g_career.vehicle_count=1;g_career.vehicles[0].id=5;str_copy(g_career.vehicles[0].file,sizeof(g_career.vehicles[0].file),"test.car");g_season_vehicle=5;
 reset();fake_n=2;pool_error=1;champ("APP_BUTTON_CH_NEWSEASON",&rs);
 expect(create_calls==1&&draw_calls==1&&g_career.money==90&&pool_at<draw_at&&draw_at<create_at,"actual champ body continues creation/debit when void pool hides error");
 reset();fake_n=2;pool_error=2;champ("APP_BUTTON_CH_NEWSEASON",&rs);
 expect(create_calls==1&&draw_calls==1&&g_career.money==90,"actual champ valid empty behavior");
 reset();fake_n=0;champ("APP_BUTTON_CH_NEWSEASON",&rs);
 expect(create_calls==1&&draw_calls==0&&g_career.money==90,"actual champ zero requested opponents remains distinct control");
 reset();g_game_mode=GAME_MODE_GRANDPRIX;pool_error=1;circuit_select_click(&car);
 expect(ffb_calls==1&&ffb_at<pool_at&&nav_calls==1&&!strcmp(last_nav,"NO_OPPONENTS")&&g_request==0,"actual GP body conflates hidden error with empty and already starts FFB");
 reset();g_game_mode=GAME_MODE_GRANDPRIX;pool_error=2;circuit_select_click(&car);
 expect(nav_calls==1&&!strcmp(last_nav,"NO_OPPONENTS"),"actual GP valid empty behavior");
 reset();g_game_mode=GAME_MODE_GRANDPRIX;circuit_select_click(&car);
 expect(ffb_calls==1&&ds_calls==1&&scene_calls==1&&g_request==APPS_REQ_LOAD_TRACK,"actual GP normal path");
 reset();g_game_mode=GAME_MODE_GRANDPRIX;str_copy(g_career.path,sizeof(g_career.path),"career.cch");g_field_on=1;g_field_n=2;pool_error=1;
 memset(codes,0x7f,sizeof(codes));g_field_code=codes;g_field_cap=2;
 apps_weekend_field();
 expect(career_save_calls==1 && save_at<pool_at && pool_at<room_at && room_at<draw_at && g_field_on==1 && g_field_n==0 && room_calls==1 && draw_calls==1,
        "actual weekend body saves and changes field before/after hidden error");
 for(size_t i=0;i<sizeof(codes);i++)expect(((unsigned char *)codes)[i]==0,"actual weekend clears field codes before hidden error");
 reset();g_field_n=2;pool_error=1;field_add_one();
 expect(g_field_n==2 && room_calls==1 && draw_calls==1 && pool_at<room_at && room_at<draw_at,"actual Add AI body allocates and draws after hidden error");
 puts("PASS actual caller bodies reveal hidden-error boundaries; fake effects only");return 0;
}
