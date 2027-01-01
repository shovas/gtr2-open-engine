/* SPDX-License-Identifier: MPL-2.0 */
#include "common.h"
#include "content.h"
#include "fsutil.h"
#include "plat.h"
#include "career.h"
#include <assert.h>
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "types.inc"
#define CK_VEH 1
#define LIST_UPGRADES 0
#define LIST_DESC_UPGRADE 1
static Catalog g_catalog, *g_cat = &g_catalog;
static int g_vehicle_cap;
static char g_scan_vehicles[PATH_CAP] = "cars";
static UpgradeSet g_upgrades;
static char g_upgrades_for[PATH_CAP], g_up_prev_car[PATH_CAP];
static int g_upgrade_type, g_upgrade_level, g_up_open[UPG_TYPES], g_up_pkg_open, g_scroll[2];
static const char *veh_text;
static char phys_arg[PATH_CAP], menu_arg[PATH_CAP];
static UpFileReadStatus phys_status, menu_status;
static int menu_loads;
static char *dupstr(const char *s, size_t n) { char *p=malloc(n+1); assert(p); memcpy(p,s,n); p[n]=0; return p; }
static const char *intern_n(const char *s,size_t n){return dupstr(s,n);}
static const char *intern(const char *s){return dupstr(s,strlen(s));}
static int cat_cache_get(int kind,const char *p,const FsStamp *s,const char **v,int n){(void)kind;(void)p;(void)s;(void)v;(void)n;return 0;}
static void cat_cache_put(int kind,const char *p,const FsStamp *s,const char **v,int n){(void)kind;(void)p;(void)s;(void)v;(void)n;}
static char *read_text(const char *p){(void)p;return dupstr(veh_text,strlen(veh_text));}
static CatalogItem *new_item(CatalogItem **items,int *count,int *cap){CatalogItem *x;(void)cap;*items=realloc(*items,(size_t)(*count+1)*sizeof(**items));assert(*items);x=&(*items)[(*count)++];memset(x,0,sizeof(*x));return x;}
static const char *file_stem(const char *s){return intern(s);}
static int upgrades_price(const char *p){(void)p;return 0;}
static void check_references(CatalogItem *it,const char *d){(void)it;(void)d;}
int resolve_from(const char *base,const char *rel,char *out,size_t cap){
    const char *good="good.ini", *bad="bad.ini";size_t i;
    if(strcasecmp(rel,good) && strcasecmp(rel,bad)){
        for(i=0;i<63 && rel[i]=='x';i++);if(i!=63 || strcasecmp(rel+i,".INI"))return 0;
    }
    return snprintf(out,cap,"%s/%s",base,rel)>0 && strlen(base)+1+strlen(rel)<cap;
}
int fs_cached(void){return 0;}
int fs_cached_is_dir(const char *p){(void)p;return -1;}
int plat_stat(const char *p,PlatStat *st){(void)p;memset(st,0,sizeof(*st));return 0;}
int read_file(const char *path,uint8_t **out,size_t *size){
    const char *v="UpgradeClass=\"GT\"\n{\nMaxScoreForClass=42\n}\n";
    { const char *base=strrchr(path,'/'); if(base && !strcasecmp(base+1,"bad.ini"))return 0; }
    *size=strlen(v);*out=(uint8_t*)dupstr(v,*size);return 1;
}
void upfile_load(UpFile *up,const char *path){str_copy(phys_arg,sizeof(phys_arg),path);phys_status=upfile_load_observed(up,path);}
int upgrades_load(const char *path,UpgradeSet *set){menu_loads++;str_copy(menu_arg,sizeof(menu_arg),path);return upgrades_load_observed(path,set,&menu_status);}
const CatalogItem *content_selected_vehicle(const Catalog *cat){return cat->vehicle_count ? &cat->vehicles[cat->vehicle_count-1] : 0;}
static const char *vref_vehicles_dir(void){return "cars";}
static const unsigned char *up_code_of(const char *v,int ai){(void)v;(void)ai;return 0;}
static void up_levels(UpFile *u,const char *d,int ai,const char *ic,const char *cls,const unsigned char *code,int *levels){(void)u;(void)d;(void)ai;(void)ic;(void)cls;(void)code;(void)levels;}
#include "bodies.inc"
static void run_case(const char *label,const char *text,const char *menu_want,const char *phys_want,UpFileReadStatus ms,UpFileReadStatus ps){
    static UpFile up;static Kv kv[768];int levels[UP_TYPES],n;
    veh_text=text; add_vehicle("cars/team/car.veh","car.veh",NULL);
    str_copy(g_upgrades_for,sizeof(g_upgrades_for),"force-refresh"); menu_loads=0;
    refresh_upgrades();n=parse_kv(text,kv,768,0);veh_levels_of("cars/team/car.veh",kv,n,"cars/team",0,&up,levels);
    if(strcmp(menu_arg,menu_want)||strcmp(phys_arg,phys_want)||menu_status!=ms||phys_status!=ps){fprintf(stderr,"%s: menu=%s/%d phys=%s/%d\n",label,menu_arg,menu_status,phys_arg,phys_status);abort();}
    assert(menu_loads==1);refresh_upgrades();assert(menu_loads==1);
}
int main(void){char big[40000],longname[350],line[500];int i;
 run_case("missing","Driver=Foo\n","","",UPFILE_NO_PATH,UPFILE_NO_PATH);
 run_case("empty","Upgrades=\"\"\n","","",UPFILE_NO_PATH,UPFILE_NO_PATH);
 run_case("resolved","Upgrades=good\n","cars/team/good.ini","cars/team/good.INI",UPFILE_READ,UPFILE_READ);
 run_case("unresolved","Upgrades=missing\n","","",UPFILE_NO_PATH,UPFILE_NO_PATH);
 run_case("readfail","Upgrades=bad\n","cars/team/bad.ini","cars/team/bad.INI",UPFILE_READ_FAILED,UPFILE_READ_FAILED);
 run_case("duplicate","Upgrades=good\nUpgrades=missing\n","cars/team/good.ini","",UPFILE_READ,UPFILE_NO_PATH);
 memset(longname,'x',sizeof(longname)-1);longname[sizeof(longname)-1]=0;
 snprintf(line,sizeof(line),"Upgrades=%s\n",longname);
 run_case("overlong-and-line-clipped",line,"","cars/team/xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx.INI",UPFILE_NO_PATH,UPFILE_READ);
 /* The empty cached path skips the loader entirely, even when input provenance differs. */
 veh_text="Upgrades=missing\n";add_vehicle("cars/team/car.veh","car.veh",NULL);g_upgrades_for[0]=0;menu_loads=0;refresh_upgrades();assert(menu_loads==0);
 big[0]=0;for(i=0;i<768;i++)strcat(big,"Other=1\n");strcat(big,"Upgrades=good\n");
 run_case("late",big,"cars/team/good.ini","",UPFILE_READ,UPFILE_NO_PATH);
 puts("upgrade reference provenance: ok");return 0;
}
