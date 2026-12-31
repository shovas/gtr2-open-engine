/* SPDX-License-Identifier: MPL-2.0 */
/* Production spinner transition and profile scan/open with host UI seams. */
#include "profile.h"
#include "common.h"
#include "plat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

typedef struct { int count; } FakeRfmList;
typedef struct { char path[256]; } CatalogItem;
typedef struct { int team_first; } FakeRow;
typedef struct { int visible_count, visible[3], row_pick, vehicle_pick, row_count; CatalogItem vehicles[3]; FakeRow rows[3]; } FakeCatalog;
typedef struct { int unused; } NameList;
static FakeRfmList g_rfms;
static FakeCatalog dummy_cat, *g_cat = &dummy_cat;
static int g_rfm, loads;
static char g_game_root[1024], g_player_name[48];
static void load_profile(const char *name) {
    loads++;
    if (profile_open(g_game_root, name)) str_copy(g_player_name, sizeof(g_player_name), profile_current());
    else g_player_name[0]=0;
}
static void open_mod(int index) {(void)index;}
static void save_choice(void) {}
static const CatalogItem *content_selected_vehicle(FakeCatalog *c) {(void)c;return 0;}
static void content_select_vehicle(FakeCatalog *c,const char *p) {(void)c;(void)p;}
static void open_ancestors(int i) {(void)i;}
static void remember_vehicle(void) {}
static void controls_preset_step(int d) {(void)d;}
static NameList *profile_list(const char *kind,const char **key) {(void)kind;(void)key;return 0;}
static void profile_list_step(NameList *list,const char *key,int dir) {(void)list;(void)key;(void)dir;}
#include "profile_spin_body.inc"

static int test_switch(const char *from,int dir,const char *to,int expected_loads) {
    int before;
    load_profile(from); before=loads;
    profile_spin_step("APP_DROPDOWNSPINBOX_PLAYERPROFILE",dir);
    if (strcmp(profile_current(),to) || loads-before!=expected_loads) {
        fprintf(stderr,"FAIL direction=%d expected=%s got=%s reloads=%d expected_reloads=%d\n",
                dir,to,profile_current(),loads-before,expected_loads);return 0;
    }
    return 1;
}
int main(int argc,char **argv) {
    char longname[64]; int i,j,length;
    if(argc!=4)return 2;
    length=atoi(argv[3]); if(length<48 || length>59)return 2;
    str_copy(g_game_root,sizeof(g_game_root),argv[1]);
    longname[0]='b';memset(longname+1,'q',(size_t)length-1);longname[length]=0;
    profile_scan(g_game_root);
    for(i=0;i<profile_count();i++)for(j=i+1;j<profile_count();j++)
        if(!strcasecmp(profile_name(i),profile_name(j))) {fputs("STOP ambiguous names\n",stderr);return 2;}
    if(!strcmp(argv[2],"many")) {
        if(profile_count()!=3 || !test_switch(longname,1,"z",1) || !test_switch(longname,-1,"a",1) ||
           !test_switch("a",1,longname,1) || !test_switch("z",1,"a",1))return 1;
    } else if(!strcmp(argv[2],"single")) {
        if(profile_count()!=1 || !test_switch(longname,1,longname,0) || !test_switch(longname,-1,longname,0))return 1;
    } else if(!strcmp(argv[2],"empty")) {
        if(profile_count()!=0 || !test_switch("",1,"",0))return 1;
    } else return 2;
    puts("PASS spinner identity");return 0;
}
