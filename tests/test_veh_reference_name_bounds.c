/* SPDX-License-Identifier: MPL-2.0 */
#include "common.h"
#include "plat.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static char expected[160], base_expected[PATH_CAP];
static int calls, known, stat_calls, is_dir;
void str_copy(char *out, size_t cap, const char *s) { if (cap) snprintf(out, cap, "%s", s); }
static int resolve_from(const char *base, const char *name, char *out, size_t cap) {
    calls++;
    if (!cap) return 0;
    if (strcmp(base, base_expected) || strcmp(name, expected)) return 0;
    if (cap) snprintf(out, cap, "%s", "matched");
    return 1;
}
static int fs_cached(void) { return known != -2; }
static int fs_cached_is_dir(const char *p) { (void)p; return known; }
int plat_stat(const char *path, PlatStat *st) { (void)path; stat_calls++; st->is_dir = is_dir; return 0; }
static void parent_of(const char *path, char *out, size_t cap) {
    char temp[PATH_CAP], *p;
    snprintf(temp, sizeof(temp), "%s", path); p = strrchr(temp, '/');
    if (p) *p = 0; else temp[0] = 0;
    str_copy(out, cap, temp);
}
#include "veh_ref_body.inc"
static void reset(const char *base, const char *name) {
    calls = stat_calls = is_dir = 0; known = -2;
    snprintf(base_expected, sizeof(base_expected), "%s", base);
    snprintf(expected, sizeof(expected), "%s", name);
}
int main(void) {
    char name[170], wanted[160], out[PATH_CAP];
    memset(name, 'a', 159); name[159] = 0;
    reset("cars/team", name);
    assert(veh_ref_find("cars/team", "cars", name, NULL, out, sizeof(out)) && calls == 1 && stat_calls == 1);
    name[159] = 'a'; name[160] = 0;
    strcpy(out, "unchanged"); calls = 0;
    assert(!veh_ref_find("cars/team", "cars", name, NULL, out, sizeof(out)) && !calls && !out[0]);
    memset(name, 'b', 155); name[155] = 0;
    snprintf(wanted, sizeof(wanted), "%s.hdv", name); reset("cars/team", wanted);
    assert(veh_ref_find("cars/team", "cars", name, ".hdv", out, sizeof(out)) && calls == 1);
    name[155] = 'b'; name[156] = 0; calls = 0; strcpy(out, "decoy");
    assert(!veh_ref_find("cars/team", "cars", name, ".hdv", out, sizeof(out)) && !calls && !out[0]);
    reset("cars/team", "car.veh");
    assert(veh_ref_find("cars/team", "cars", "car.veh", ".hdv", out, sizeof(out)) && calls == 1);
    reset("cars", "car.hdv");
    assert(veh_ref_find("cars/team", "cars/", "car", ".hdv", out, sizeof(out)) && calls == 2);
    reset("cars/team", "car.hdv"); known = 0;
    assert(veh_ref_find("cars/team", "cars", "car", ".hdv", out, sizeof(out)) && !stat_calls);
    reset("cars/team", "car.hdv"); is_dir = 1;
    assert(!veh_ref_find("cars/team", "cars", "car", ".hdv", out, sizeof(out)) && !out[0]);
    reset("cars/team", "alias.hdv"); strcpy(out, "alias");
    assert(veh_ref_find("cars/team", "cars", out, ".hdv", out, sizeof(out)) && !strcmp(out, "matched"));
    memset(out, 'z', 160); out[160] = 0; calls = 0;
    assert(!veh_ref_find("cars/team", "cars", out, NULL, out, sizeof(out)) && !calls && !out[0]);
    reset("cars", "car.hdv"); strcpy(out, "cars/team");
    assert(veh_ref_find(out, "cars", "car", ".hdv", out, sizeof(out)) && calls == 2 && !strcmp(out, "matched"));
    reset("cars/team", "car.hdv"); out[0] = 'X';
    assert(!veh_ref_find("cars/team", "cars", "car", ".hdv", out, 0) && out[0] == 'X');
    memset(name, 'q', 158); name[158] = '.'; name[159] = 0;
    reset("cars/team", name);
    assert(veh_ref_find("cars/team", "cars", name, ".hdv", out, sizeof(out)) && calls == 1);
    name[159] = 'q'; name[160] = 0; calls = 0;
    assert(!veh_ref_find("cars/team", "cars", name, ".hdv", out, sizeof(out)) && !calls);
    puts("vehicle reference name bounds: ok"); return 0;
}
