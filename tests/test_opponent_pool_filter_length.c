/* SPDX-License-Identifier: MPL-2.0 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef FIELD_SOURCE
#define FIELD_SOURCE "../game/apps_field.c"
#endif
#include FIELD_SOURCE
Catalog *g_cat;
Career g_career;
unsigned g_career_gen;
int g_game_mode, g_season;
char g_sp_filter[1024];
static Rfm test_rfm;
static int have_rfm = 1, visits;
static const char *test_setting = "";
static const char *test_profile = "";
const Rfm *current_rfm(void) { return have_rfm ? &test_rfm : NULL; }
const CareerSeason *career_current_season(const Career *c) { (void)c; return NULL; }
int content_vehicle_accepted(const CatalogItem *c) { visits++; return c->accepted; }
const char *settings_string(const char *key, const char *fallback) { (void)key; (void)fallback; return test_setting; }
int profile_get(const char *key, char *out, size_t cap) { (void)key; if (!*test_profile) return 0; str_copy(out, cap, test_profile); return 1; }
static void expect(int cond, const char *s) { if (!cond) { fprintf(stderr,"FAIL: %s\n",s); exit(1); } }
static void long_filter(char *p, size_t n, const char *tail) {
    size_t z = strlen(tail); expect(n > z + 6, "filter construction");
    memcpy(p, "EARLY|", 6); memset(p + 6, '|', n - z - 6); memcpy(p + n - z, tail, z); p[n] = 0;
}
int main(void) {
    CatalogItem items[4] = {{0}}; Catalog cat = {0}; char large[1300], limit[512], props[512];
    items[0].classes="EARLY"; items[1].classes="LATE"; items[2].classes="OTHER"; items[3].classes="LATE NO_AI";
    for (int i=0;i<4;i++) items[i].accepted=1;
    cat.vehicles=items; cat.vehicle_count=4; g_cat=&cat;
    long_filter(g_sp_filter, 1023, "LATE");
    pool_fill(); expect(g_pool_count==2 && g_pool[0]==0 && g_pool[1]==1, "full SP filter selects late class and excludes NO_AI");
    visits=0; pool_fill(); expect(visits==0,"unchanged full filter hits cache");
    long_filter(g_sp_filter, 1023, "OTHER");
    pool_fill(); expect(g_pool_count==2 && g_pool[0]==0 && g_pool[1]==2, "late-only suffix invalidates cache");
    g_game_mode=GAME_MODE_MULTIPLAYER; g_no_player=1; long_filter(g_career.mp_filter,1023,"LATE");
    pool_fill(); expect(g_pool_count==2 && g_pool[1]==1, "dedicated multiplayer career filter");
    g_career.mp_filter[0]=0; test_profile=g_sp_filter;
    pool_fill(); expect(g_pool_count==2 && g_pool[1]==2, "dedicated multiplayer profile filter");
    pool_make("EARLY",0); expect(g_pool_count==1 && g_pool[0]==0, "short filter");
    pool_make("*",0); expect(g_pool_count==3, "wildcard excludes NO_AI");
    for (int n=599; n<=600; n++) {
        long_filter(large,(size_t)n,"LATE"); pool_make(large,0);
        expect(g_pool_count==2 && g_pool[1]==1,"599/600 boundary");
    }
    long_filter(large,1299,"LATE"); pool_make(large,1); expect(g_pool_count==2 && g_pool[1]==1,"direct over-1023 input is complete");
    memset(test_rfm.vehicle_filter,'|',158); memcpy(test_rfm.vehicle_filter+154,"LATE",4); test_rfm.vehicle_filter[158]=0;
    g_game_mode=GAME_MODE_CHAMPIONSHIP; g_season=-1; pool_fill(); expect(g_pool_count==1 && g_pool[0]==1,"championship root filter");
    test_rfm.vehicle_filter[0]=0; test_setting="EARLY"; pool_fill(); expect(g_pool_count==1 && g_pool[0]==0,"championship setting fallback");
    long_filter(large,127,"LATE"); test_setting=large; pool_fill(); expect(g_pool_count==2 && g_pool[1]==1,"max-length championship setting");
    long_filter(test_rfm.seasons[0].vehicle_filter,127,"LATE"); test_rfm.season_count=1; g_season=0;
    pool_fill(); expect(g_pool_count==2 && g_pool[1]==1,"max-length championship season filter");
    have_rfm=0; pool_make("UNMATCHED",0); expect(g_pool_count==4,"existing no-rFm fallback retained"); have_rfm=1;
    strcpy(limit, "*"); for (int i=0; i<46; i++) strcat(limit,"|X");
    strcat(limit," !NO_AI");
    expect(!rfm_filter_match(limit,"LATE NO_AI"), "NO_AI evaluated as 48th term");
    strcpy(limit, "*"); for (int i=0; i<47; i++) strcat(limit,"|X");
    strcat(limit," !NO_AI");
    expect(rfm_filter_match(limit,"LATE NO_AI"), "existing matcher ignores 49th filter term");
    strcpy(props,"LATE"); for (int i=0; i<47; i++) strcat(props," X"); strcat(props," NO_AI");
    expect(rfm_filter_match("* !NO_AI",props), "existing matcher ignores 49th property term");
    /* Pool-specific full property scan, with the rFm present to avoid its intentional fallback. */
    items[0].classes="LATE"; items[1].classes=props;
    items[2].classes="X|NO_AI"; items[3].classes="NO_AI_EXTRA";
    strcpy(limit,"*"); for (int i=0; i<46; i++) strcat(limit,"|X");
    pool_make(limit,0);
    expect(g_pool_count==3 && g_pool[0]==0 && g_pool[1]==2 && g_pool[2]==3,
           "49th NO_AI property excluded with 47 prior filter terms, decoys retained");
    strcat(limit,"|X"); pool_make(limit,0);
    expect(g_pool_count==3 && g_pool[0]==0 && g_pool[1]==2 && g_pool[2]==3,
           "49th NO_AI property excluded with 48 prior filter terms");
    strcpy(props,"LATE"); for (int i=0; i<46; i++) strcat(props," X"); strcat(props,",nO_aI");
    g_career_gen++; pool_make(limit,0);
    expect(g_pool_count==3 && g_pool[1]==2,"48th mixed-case NO_AI property excluded after cache rebuild");
    items[1].classes="LATE\tno_ai"; g_career_gen++; pool_make(limit,0);
    expect(g_pool_count==3 && g_pool[1]==2,"tab-delimited mixed-case NO_AI excluded");
    items[1].classes="LATE NO_AI"; items[2].classes="X!NO_AI"; items[3].classes="NO_AI\nX";
    g_career_gen++; pool_make(limit,0);
    expect(g_pool_count==3 && g_pool[0]==0 && g_pool[1]==2 && g_pool[2]==3,
           "early NO_AI excluded when filter suffix is beyond cap; punctuation and newline decoys retained");
    items[1].classes=NULL; items[2].classes=""; g_career_gen++; pool_make("*",0);
    expect(g_pool_count==2 && g_pool[0]==0 && g_pool[1]==3,
           "NULL and empty properties retain matcher wildcard behavior");
    items[0].classes="NO_AI"; items[1].classes="NO_AI"; items[2].classes="NO_AI"; items[3].classes="NO_AI";
    have_rfm=0; g_career_gen++; pool_make("*",0);
    expect(g_pool_count==4,"no-rFm empty-pool fallback still admits accepted NO_AI cars");
    puts("PASS: opponent pool complete filters and cache"); return 0;
}
