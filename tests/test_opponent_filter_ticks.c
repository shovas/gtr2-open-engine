/* SPDX-License-Identifier: MPL-2.0
 * Focused opponent filter read -> ticks -> profile-save regression.
 * cc -std=c99 -O0 -ffunction-sections -fdata-sections -Igame
 *   game/apps_field.c tests/test_opponent_filter_ticks.c -Wl,--gc-sections -o TEST
 */
#include "apps_internal.h"
#include "profile.h"
#include <stdio.h>
#include <string.h>

char g_sp_filter[1024];
char g_player_name[48] = "test";
Career g_career;
#ifndef REAL_PROFILE
static char saved[4][1024];
static int writes, saves;
void str_copy(char *dst, size_t cap, const char *src) {
    if (cap) snprintf(dst, cap, "%s", src ? src : "");
}
int profile_has_key(const char *key) { (void)key; return 1; }
int profile_set_text(const char *section, const char *key, const char *value) {
    static const char *const keys[] = {"CURNT Allowed Vehicles", "PRACT Allowed Vehicles", "QUICK Allowed Vehicles", "GPRIX Allowed Vehicles"};
    int i;
    (void)section;
    for (i = 0; i < 4; i++) if (strcmp(key, keys[i]) == 0) {
        snprintf(saved[i], sizeof(saved[i]), "%s", value);
        writes++;
        return 1;
    }
    return 0;
}
int profile_save(void) { saves++; return 1; }
#endif

static int check(int ok, const char *message) {
    if (!ok) fprintf(stderr, "FAIL: %s\n", message);
    return ok;
}

int main(int argc, char **argv) {
    static char names[7][48] = {"EARLY", "CrossBoundary", "SaLeEn", "ENDTOKEN", "SALE", "EARLYextra", "CrossB"};
    int i, ok = 1;
    size_t n;
    g_opp_name = names; g_opp_count = 7;
    strcpy(g_career.path, "test.cch");
#ifdef REAL_PROFILE
    if (argc != 2 || !profile_open(argv[1], "test")) {
        fprintf(stderr, "FAIL: open test profile\n");
        return 1;
    }
#else
    (void)argc; (void)argv;
#endif
    strcpy(g_sp_filter, "early|");
    n = strlen(g_sp_filter);
    while (n < 249) g_sp_filter[n++] = '|';
    g_sp_filter[n] = 0;
    strcat(g_sp_filter, "CrossBoundary, OTHER&saleen!junk\t");
    n = strlen(g_sp_filter);
    while (n < 554) g_sp_filter[n++] = '|';
    g_sp_filter[n] = 0;
    strcat(g_sp_filter, "ENDTOKEN");
    classes_ticks();
    ok &= check(g_opp_on[0] && g_opp_on[1] && g_opp_on[2] && g_opp_on[3], "early, boundary-crossing, late and final tokens ticked (case insensitive)");
    ok &= check(!g_opp_on[4] && !g_opp_on[5] && !g_opp_on[6], "whole-token matching rejects substrings and truncated prefix");
    classes_to_filter();
    ok &= check(strcmp(g_sp_filter, "|EARLY|CrossBoundary|SaLeEn|ENDTOKEN") == 0, "selected tokens survive tick-to-filter conversion");
#ifdef REAL_PROFILE
    {
        static const char *const keys[] = {"CURNT Allowed Vehicles", "PRACT Allowed Vehicles", "QUICK Allowed Vehicles", "GPRIX Allowed Vehicles"};
        char readback[1024];
        ok &= check(profile_open(argv[1], "test"), "reopen saved player profile");
        for (i = 0; i < 4; i++) {
            ok &= check(profile_get(keys[i], readback, sizeof(readback)) &&
                        strcmp(readback, g_sp_filter) == 0, "reopened profile key matches selection");
        }
    }
#else
    ok &= check(writes == 4 && saves == 1, "all four existing player filters saved once");
    for (i = 0; i < 4; i++) ok &= check(strcmp(saved[i], g_sp_filter) == 0, "saved profile key matches selection");
#endif
    strcpy(g_sp_filter, " early, CrossBoundary & SALEEN!junk\tENDTOKEN ");
    classes_ticks();
    ok &= check(g_opp_on[0] && g_opp_on[1] && g_opp_on[2] && g_opp_on[3],
                "short filter and all existing delimiters retain matching semantics");
    ok &= check(!g_opp_on[4] && !g_opp_on[5] && !g_opp_on[6],
                "short filter rejects partial-token matches");
    if (!ok) return 1;
    puts("PASS: long opponent filter token matching and tick-to-save");
    return 0;
}
