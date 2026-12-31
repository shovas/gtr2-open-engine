/* Production auto-opponent and matcher, with fake catalogue/profile seams. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
typedef struct {const char *path,*stem,*classes;int accepted;} CatalogItem;
typedef struct {CatalogItem *vehicles;int vehicle_count;} Catalog;
typedef struct {char path[128];} Career;
typedef struct {int unused;} UpgradeSet;
static CatalogItem items[8];static Catalog catalog={items,0},*g_cat=&catalog;static Career g_career;static UpgradeSet g_upgrades;
static char g_sp_filter[1024],g_player_name[64];static const char *score="";static int g_pool_valid,g_classes_rfm,g_rfm,profile_writes,ticks,logs;
extern int rfm_filter_match(const char *,const char *);
static const CatalogItem *content_selected_vehicle(Catalog *c){return c&&c->vehicle_count?&c->vehicles[0]:NULL;}
static float settings_value(const char *key,float fallback){(void)key;return fallback;}
static void refresh_upgrades(void){}
static void *career_owned(Career *c,const char *p){(void)c;(void)p;return NULL;}
static const char *upgrades_score_class(UpgradeSet *u,void *o){(void)u;(void)o;return score;}
static int rfm_admits(const CatalogItem *v){return v->accepted;}
static void str_copy(char *out,size_t cap,const char *s){if(cap)snprintf(out,cap,"%s",s);}
static void apps_log(const char *s){(void)s;logs++;}
static void classes_ticks(void){ticks++;}
static void filter_to_plr(void){profile_writes++;}
#include "auto_opponent_body.inc"
static void reset(void){int i;memset(items,0,sizeof(items));for(i=0;i<8;i++){items[i].path="car";items[i].stem="Car";items[i].classes="";items[i].accepted=1;}catalog.vehicle_count=0;strcpy(g_career.path,"career");strcpy(g_player_name,"Alice");strcpy(g_sp_filter,"Previous");g_pool_valid=1;g_classes_rfm=g_rfm=0;profile_writes=ticks=logs=0;score="";}
int main(void){char classes[2300],longclass[1100],badscore[1100];const char *only=getenv("AUTO_CASE");int i;
 /* At byte 255 the old 256-byte copy cuts BoundaryLongActual into Boundar. */
 reset();memset(classes,'x',247);strcpy(classes+247," BoundaryLongActual LateGood");items[0].classes=classes;for(i=1;i<=3;i++)items[i].classes="Boundar,LateGood";items[4].classes="Boundar";catalog.vehicle_count=5;auto_opponents();assert(!strcmp(g_sp_filter,"LateGood")&&profile_writes==1&&ticks==1&&!g_pool_valid);if(only)return 0;
 /* Full representable class >255 bytes must remain whole. */
 reset();memset(longclass,'L',300);longclass[300]=0;items[0].classes=longclass;catalog.vehicle_count=1;auto_opponents();assert(!strcmp(g_sp_filter,longclass)&&strlen(g_sp_filter)==300&&profile_writes==1);
 /* 1023 bytes plus NUL exactly fills the persisted filter buffer. */
 reset();memset(longclass,'L',1023);longclass[1023]=0;items[0].classes=longclass;catalog.vehicle_count=1;auto_opponents();assert(strlen(g_sp_filter)==1023&&!strcmp(g_sp_filter,longclass)&&profile_writes==1);
 /* A class that cannot fit output is skipped whole; a later valid token still works. */
 reset();memset(classes,'Q',1024);strcpy(classes+1024,",Good");items[0].classes=classes;items[1].classes="Good";catalog.vehicle_count=2;auto_opponents();assert(!strcmp(g_sp_filter,"Good")&&profile_writes==1);
 /* Nearest four; first term wins equal-distance ties. */
 reset();items[0].classes="Alpha, Beta";items[1].classes="Alpha Beta";items[2].classes="Alpha Beta";items[3].classes="Beta";items[4].classes="Beta";catalog.vehicle_count=5;auto_opponents();assert(!strcmp(g_sp_filter,"Alpha")&&profile_writes==1);
 /* A scored upgrade class wins when valid, regardless of class counts. */
 reset();items[0].classes="Alpha Beta";items[1].classes="Beta";items[2].classes="Beta";items[3].classes="Beta";items[4].classes="Override";catalog.vehicle_count=5;score="Override";auto_opponents();assert(!strcmp(g_sp_filter,"Override")&&profile_writes==1);
 /* An unrepresentable score cannot become a prefix. */
 reset();memset(badscore,'S',1024);badscore[1024]=0;score=badscore;items[0].classes="Good";catalog.vehicle_count=1;auto_opponents();assert(!strcmp(g_sp_filter,"Good"));
 reset();items[0].classes="Good";catalog.vehicle_count=1;strcpy(g_sp_filter,"Good");auto_opponents();assert(!profile_writes&&!ticks&&g_pool_valid);
 reset();items[0].classes="  ,\tGood\n";items[1].classes="Good";catalog.vehicle_count=2;auto_opponents();assert(!strcmp(g_sp_filter,"Good")&&profile_writes==1);
 reset();items[0].classes="   ,\t\n";catalog.vehicle_count=1;auto_opponents();assert(!strcmp(g_sp_filter,"Previous")&&!profile_writes&&!ticks);
 puts("PASS auto opponent class selection");return 0;}
