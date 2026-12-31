/* Isolated run_code replay branches: test doubles for the navigation/runtime seam. */
#include "main_internal.h"
#include "nav.h"
#include "race.h"
#include "settings.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

char g_delayed[MENU_NAME];
static int active, replay, gtr2, set_mode, calls;
static char opened[128];
int race_active(void) { return active; }
int race_replay_mode_on(void) { return replay; }
int settings_gtr2_mode(void) { return gtr2; }
void nav_set_game_mode(int mode) { set_mode = mode; }
int nav_open(const char *name) { snprintf(opened, sizeof(opened), "%s", name); calls++; return 1; }
int str_eq(const char *a, const char *b) { return strcmp(a, b) == 0; }
void str_copy(char *dst, size_t n, const char *src) { if (n) snprintf(dst, n, "%s", src); }

static void check(int is_gtr2, int is_active, int is_replay, const char *page, int mode, const char *delayed) {
    Nav nav = {0};
    gtr2 = is_gtr2; active = is_active; replay = is_replay;
    set_mode = -1; calls = 0; opened[0] = 0; g_delayed[0] = 0;
    assert(run_code(&nav, "Check, then goto replay") == 1);
    assert(calls == 1 && strcmp(opened, page) == 0);
    assert(set_mode == mode && strcmp(g_delayed, delayed) == 0);
}
int main(void) {
    check(1, 0, 0, "REPLAY_STUDIO_SIMMAIN", GAME_MODE_REPLAY, "");
    check(0, 0, 0, "REPLAY MINIMIZED", GAME_MODE_REPLAY, "");
    for (int g = 0; g <= 1; g++) {
        check(g, 1, 1, "REPLAY STUDIO PAGE", -1, "");
        check(g, 1, 0, PAGE_CONFIRM, -1, "Check, then goto replay");
    }
    puts("replay nav branch checks passed");
    return 0;
}
