/* SPDX-License-Identifier: MPL-2.0 */
/* Host fixture includes extracted app transition/delete bodies and the career
 * call from apps.c, with production profile.c and controlled dependency seams.
 * It does not execute the actual settings, career, controls or garage modules. */
#include "profile.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char path[1024]; } CareerFixture;
typedef struct { int count; } RfmListFixture;
static CareerFixture g_career;
static RfmListFixture g_rfms;
static char g_game_root[1024], g_player_name[TEST_PLAYER_CAP], g_skin_entry[128];
static int g_skin_car, g_game_mode;
static char observed_player[64], observed_profile[64], observed_path[1024];
static char observed_controls[64], observed_garage[64], observed_career[64], observed_delete[64];
static void *g_deals;
static int g_deal_count;
static void career_save(CareerFixture *c) { (void)c; }
static void career_close(CareerFixture *c) { (void)c; }
static void profile_series(char *out, size_t cap) { if (cap) out[0]=0; }
static int race_active(void) { return 0; }
static void nav_set_game_mode(int mode) { (void)mode; }
static void settings_load(const char *root, const char *player) {
    (void)root;
    str_copy(observed_player, sizeof(observed_player), player);
    str_copy(observed_profile, sizeof(observed_profile), profile_current());
    str_copy(observed_path, sizeof(observed_path), profile_current_path());
}
static void display_plr_keys(void) {}
static void controls_set_player(const char *root, const char *p) { (void)root; str_copy(observed_controls,sizeof(observed_controls),p); }
static void garage_set_player(const char *root, const char *p, const char *header) { (void)root; (void)header; str_copy(observed_garage,sizeof(observed_garage),p); }
static float settings_value(const char *key, float fallback) { (void)key; return fallback; }
static void garage_received_clear(void) {}
static void gal_vehicle_classes(void) {}
static void mod_tracks(void) {}
static void garage_set_sources(void (*a)(void), void (*b)(void)) { (void)a; (void)b; }
static void garage_gal_save(void) {}
static int rfm_find(RfmListFixture *list, const char *game) { (void)list; (void)game; return -1; }
static void series_in_folder(const char *game) { (void)game; }
static int career_open(CareerFixture *c,const char *r,const char *p,const void *rfm,const void *deals,int n,const char *s,const char *mp) {
    (void)c;(void)r;(void)rfm;(void)deals;(void)n;(void)s;(void)mp;str_copy(observed_career,sizeof(observed_career),p);return 0;
}
static void open_mod(int index) {
    const void *rfm=0;char mp[256]="";(void)index;observed_career[0]=0;
    if(g_player_name[0]) {
#include "career_open_call.inc"
        (void)opened;
    }
}
static void select_scene_file(void) {}
static void apps_menus_entered(void) {}
#include "load_profile_body.inc"
#define TEXTINPUT_LEN 256
typedef struct { char file[96]; } Rfm;
typedef struct { int obj_detail,tex_detail; } DisplayFixture;
static char g_msg[256];
static const Rfm *current_rfm(void) {return 0;}
static const char *textinput_text(const char *s) {(void)s;return "";}
static const char *lang_tr(const char *s) {return s;}
static int nav_open(const char *s) {(void)s;return 1;}
static void nav_root(void) {}
static int controls_new_profile(const char *r,const char *n,char *l,size_t c) {(void)r;(void)n;(void)l;(void)c;return 0;}
static void glview_log(const char *s) {(void)s;}
static const DisplayFixture *display_keys(void) {static DisplayFixture d;return &d;}
static void settings_new_profile_presets(int a,int b) {(void)a;(void)b;}
static const char *settings_string(const char *k,const char *v) {(void)k;return v;}
static void settings_set_string(const char *k,const char *v) {(void)k;(void)v;}
static const char *apps_first_start_page(void) {return "FIRST";}
int __wrap_profile_create(const char *r,const char *n,const char *b,const char *l,const char *g) {(void)r;(void)n;(void)b;(void)l;(void)g;return PROFILE_FAILED;}
int __wrap_profile_delete(const char *r,const char *n) {(void)r;str_copy(observed_delete,sizeof(observed_delete),n);return 0;}
#include "profile_button_body.inc"

static int check(const char *input, const char *expected) {
    load_profile(input);
    if (strcmp(g_player_name, expected) || strcmp(profile_current(), expected) ||
        strcmp(observed_player, expected) || strcmp(observed_profile, expected) ||
        strcmp(observed_controls,expected) || strcmp(observed_garage,expected) || strcmp(observed_career,expected) ||
        (!!profile_current_path()[0] != !!expected[0]) ||
        strcmp(profile_current_path(), observed_path)) {
        fprintf(stderr, "FAIL input=%s expected=%s app=%s profile=%s settings-profile=%s path=%s\n",
                input ? input : "(null)", expected, g_player_name, profile_current(),
                observed_profile, profile_current_path());
        return 0;
    }
    return 1;
}
int main(int argc, char **argv) {
    if (argc != 2) return 2;
    str_copy(g_game_root, sizeof(g_game_root), argv[1]);
    if (!check("alice", "alice") || !check("", "") || !check("alice", "alice") ||
        !check(NULL, "") || !check("alice", "alice") || !check("missing", "") ||
        !check("alice", "alice") || !check("bob", "bob") || !check("alice", "alice")) return 1;
    {
        char shortlong[49],longname[64];
        memset(shortlong,'q',47);shortlong[47]='a';shortlong[48]=0;
        memset(longname,'q',47);memset(longname+47,'b',16);longname[63]=0;
        if(!check(shortlong,shortlong) || !check(longname,longname) || !check(shortlong,shortlong)) return 1;
        profile_button("APP_BUTTON_DELETEPROFILE");
        if(strcmp(observed_delete,shortlong)) {fputs("FAIL delete identity truncated\n",stderr);return 1;}
        if(!check(longname,longname))return 1;
        profile_button("APP_BUTTON_DELETEPROFILE");
        if(strcmp(observed_delete,longname)) {fputs("FAIL delete identity truncated\n",stderr);return 1;}
    }
    puts("PASS: app profile identity reaches settings, controls, garage, career and delete seams");
    return 0;
}
