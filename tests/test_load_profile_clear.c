/* SPDX-License-Identifier: MPL-2.0 */
/* Host fixture includes the exact extracted load_profile function body from
 * apps.c. Dependencies other than production profile.c are controlled seams;
 * it does not exercise the UI, actual settings loader or game runtime. */
#include "profile.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char path[1024]; } CareerFixture;
typedef struct { int count; } RfmListFixture;
static CareerFixture g_career;
static RfmListFixture g_rfms;
static char g_game_root[1024], g_player_name[48], g_skin_entry[128];
static int g_skin_car, g_game_mode;
static char observed_player[64], observed_profile[64], observed_path[1024];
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
static void controls_set_player(const char *root, const char *p) { (void)root; (void)p; }
static void garage_set_player(const char *root, const char *p, const char *header) { (void)root; (void)p; (void)header; }
static float settings_value(const char *key, float fallback) { (void)key; return fallback; }
static void garage_received_clear(void) {}
static void gal_vehicle_classes(void) {}
static void mod_tracks(void) {}
static void garage_set_sources(void (*a)(void), void (*b)(void)) { (void)a; (void)b; }
static void garage_gal_save(void) {}
static int rfm_find(RfmListFixture *list, const char *game) { (void)list; (void)game; return -1; }
static void series_in_folder(const char *game) { (void)game; }
static void open_mod(int index) { (void)index; }
static void select_scene_file(void) {}
static void apps_menus_entered(void) {}
#include "load_profile_body.inc"

static int check(const char *input, const char *expected) {
    load_profile(input);
    if (strcmp(g_player_name, expected) || strcmp(profile_current(), expected) ||
        strcmp(observed_player, expected) || strcmp(observed_profile, expected) ||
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
    puts("PASS: app profile identity clears before settings; A/B/A loads retain identity");
    return 0;
}
