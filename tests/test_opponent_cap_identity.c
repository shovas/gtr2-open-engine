/* SPDX-License-Identifier: MPL-2.0 */
#include "common.h"
#include "content.h"
#include "opponents.h"
#include "season.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char source[8192], longclass[128], prefix[48];
unsigned modfs_generation(void) { return 0; }
static Catalog catalog, *g_cat = &catalog;
static CatalogItem cars[2];
static int pool[] = {0, 1}, *g_pool = pool, g_pool_count = 2;
static unsigned long long rng;
static int reloads;
static void *owned[16];
static int nowned;
static char *capdup(const char *s) {
    char *p = xstrdup(s);
    assert(nowned < 16); owned[nowned++] = p; return p;
}
static void capfree(void *p) {
    int i;
    for (i = 0; i < nowned; i++) if (owned[i] == p) {
        owned[i] = owned[--nowned]; break;
    }
    free(p);
}
unsigned long long *thread_rand_state(void) { return &rng; }
float particles_u(void) { return 0.5f; }
int read_file(const char *path, uint8_t **out, size_t *size) {
    const char *text = !strcmp(path, "initial") ? source : "Event {\nMax Vehicles Per Class {\nOther=0\n}\n}\n";
    *size = strlen(text); *out = malloc(*size); memcpy(*out, text, *size); return 1;
}
const char *content_field(const CatalogItem *c, const char *key) {
    if (!strcmp(key, "Description")) return c == &cars[0] ? "A" : "B";
    return "";
}
static const char *veh_driver(const CatalogItem *c) { (void)c; return "driver"; }
static void lookups_set(void) { season_lookup_set("", "initial", ""); }
static const char *apps_vehicle_path(void) { return ""; }
static void apps_log(const char *s) { (void)s; }
static int talent_q(const char *driver, float *q, void *ctx) {
    (void)driver; (void)q; (void)ctx;
    if (!reloads++) season_lookup_set("", "reload", "");
    return 0;
}
#define xstrdup capdup
#define free capfree
#include "cap_bodies.inc"
#undef free
#undef xstrdup

int main(void) {
    OppCap caps[16]; int i, count, result[3], longs, shorts, again[3];
    memset(prefix, 'P', 47); prefix[47] = 0;
    strcpy(longclass, prefix); strcat(longclass, "long-class");
    snprintf(source, sizeof(source), "Event {\nMax Vehicles Per Class {\n%s=0\n", longclass);
    for (i = 1; i < 18; i++) { char line[64]; snprintf(line, sizeof(line), "Class%d=%d\n", i, i); strcat(source, line); }
    strcat(source, "}\n}\n");
    season_lookup_set("", "initial", "");
    count = draw_caps(caps, 16);
    assert(count == 16 && !strcmp(caps[0].cls, longclass) && caps[0].most == 0);
    assert(!strcmp(caps[15].cls, "Class15") && caps[15].most == 15);
    season_lookup_set("", "reload", "");
    assert(!strcmp(caps[0].cls, longclass));
    for (i = 0; i < count; i++) capfree((void *)caps[i].cls);
    assert(nowned == 0);
    memset(cars, 0, sizeof(cars)); catalog.vehicles = cars;
    cars[0].path = "long.veh"; cars[0].classes = longclass;
    cars[1].path = "short.veh"; cars[1].classes = prefix;
    /* Fixed RNG; callback reloads the actual tree after the first pick. */
    rng = 1; reloads = 0;
    assert(draw_from_pool(3, NULL, 0, result) == 3 && reloads == 3 && nowned == 0);
    longs = shorts = 0;
    for (i = 0; i < 3; i++) { longs += result[i] == 0; shorts += result[i] == 1; }
    assert(longs == 1 && shorts == 2);
    rng = 1; reloads = 0;
    assert(draw_from_pool(3, NULL, 0, again) == 3 && !memcmp(result, again, sizeof(result)) && nowned == 0);
    strcpy(source, "Event {\nMax Vehicles Per Class {\nAlpha=0\n}\n}\n");
    cars[0].classes = "Alpha"; cars[1].classes = "Beta";
    rng = 1; reloads = 0;
    assert(draw_from_pool(3, NULL, 0, result) == 3 && nowned == 0);
    longs = shorts = 0;
    for (i = 0; i < 3; i++) { longs += result[i] == 0; shorts += result[i] == 1; }
    assert(longs == 1 && shorts == 2);
    season_lookup_set("", "", "");
    puts("opponent class-cap identity: ok");
    return 0;
}
