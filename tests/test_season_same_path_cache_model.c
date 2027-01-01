/* SPDX-License-Identifier: MPL-2.0 */
/* Actual season parser/lookups with a controlled in-memory file source. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

static const char *rfm_text, *gdb_text;
static int rfm_reads, gdb_reads, rfm_fail, gdb_fail;
unsigned modfs_generation(void) { return 0; }
int read_file(const char *path, uint8_t **out, size_t *size) {
    const char *src;
    int fail;
    if (!strncmp(path, "rfm", 3)) { rfm_reads++; src = rfm_text; fail = rfm_fail; }
    else if (!strncmp(path, "gdb", 3)) { gdb_reads++; src = gdb_text; fail = gdb_fail; }
    else return 0;
    if (fail || !src) { *out = 0; *size = 0; return 0; }
    *size = strlen(src);
    *out = malloc(*size + 1);
    assert(*out);
    memcpy(*out, src, *size + 1);
    return 1;
}
#include "season_under_test.c"

static const char *RA = "Season=Alpha{\nSOnly=A-Alpha\nShared=R-A\n}\nSeason=Beta{\nSOnly=A-Beta\n}\n";
static const char *RB = "Season=Alpha{\nSOnly=B-Alpha\nShared=R-B\n}\nSeason=Beta{\nSOnly=B-Beta\n}\n";
static const char *GA = "Event{\nGOnly=G-A\nShared=G-A\nGroup{Old=old}\n}\n";
static const char *GB = "Event{\nGOnly=G-B\nShared=G-B\nOther{New=new}\nGroup{Newer=newer}\n}\n";
static void reset(void) {
    season_lookup_set("", "", "");
    rfm_reads = gdb_reads = rfm_fail = gdb_fail = 0;
    rfm_text = RA;
    gdb_text = GA;
}
static void value(const char *got, const char *want) {
    assert(got && !strcmp(got, want));
}
/* Test-only design candidate, not used or called by the production engine. */
static unsigned candidate_epoch;
static int candidate_valid;
static void candidate_set(unsigned epoch, const char *rpath, const char *gpath, const char *season) {
    if (!candidate_valid || candidate_epoch != epoch) {
        season_lookup_set("", "", "");
        candidate_epoch = epoch;
        candidate_valid = 1;
    }
    season_lookup_set(rpath, gpath, season);
}

int main(void) {
    int old_section;
    reset();
    season_lookup_set("rfm1", "gdb1", "Alpha");
    value(season_key("SOnly"), "A-Alpha"); value(season_key("Shared"), "G-A");
    assert(rfm_reads == 1 && gdb_reads == 1);
    season_lookup_set("rfm1", "gdb1", "Alpha");
    assert(rfm_reads == 1 && gdb_reads == 1);
    season_lookup_set("rfm1", "gdb1", "Beta");
    value(season_key("SOnly"), "A-Beta");
    assert(rfm_reads == 1 && gdb_reads == 1);
    rfm_text = RB; /* hypothetical rFm epoch change, same path */
    season_lookup_set("rfm1", "gdb1", "Beta");
    value(season_key("SOnly"), "A-Beta");
    assert(rfm_reads == 1 && gdb_reads == 1);
    gdb_text = GB; /* independently changed GDB, same path */
    season_lookup_set("rfm1", "gdb1", "Beta");
    value(season_gdb_key("GOnly"), "G-A"); value(season_key("Shared"), "G-A");
    assert(rfm_reads == 1 && gdb_reads == 1);
    puts("actual same paths: reads rfm=1 gdb=1; changed content remains A; season-only change uses cached Beta");
    season_lookup_set("rfm2", "gdb1", "Beta");
    value(season_key("SOnly"), "B-Beta"); value(season_gdb_key("GOnly"), "G-A");
    assert(rfm_reads == 2 && gdb_reads == 1);
    season_lookup_set("rfm2", "gdb2", "Alpha");
    value(season_key("SOnly"), "B-Alpha"); value(season_key("Shared"), "G-B");
    assert(rfm_reads == 2 && gdb_reads == 2);
    puts("actual changed paths: independent rereads rfm=2 gdb=2; GDB precedence holds");

    reset(); candidate_valid = 0;
    candidate_set(10, "rfm1", "gdb1", "Alpha");
    old_section = season_gdb_section("Group");
    assert(old_section >= 0); value(season_child_name(old_section, 0), "Old");
    candidate_set(10, "rfm1", "gdb1", "Alpha");
    assert(rfm_reads == 1 && gdb_reads == 1);
    rfm_text = RB; gdb_text = GB;
    candidate_set(10, "rfm1", "gdb1", "Alpha");
    value(season_key("SOnly"), "A-Alpha"); value(season_gdb_key("GOnly"), "G-A");
    assert(rfm_reads == 1 && gdb_reads == 1);
    candidate_set(11, "rfm1", "gdb1", "Alpha");
    value(season_key("SOnly"), "B-Alpha"); value(season_gdb_key("GOnly"), "G-B");
    assert(rfm_reads == 2 && gdb_reads == 2);
    /* Numeric section handles have no generation; this deliberately reused index now names another section. */
    value(season_child_name(old_section, 0), "New");
    assert(season_gdb_section("Group") != old_section);
    puts("test-only epoch candidate: unchanged epoch stale; new epoch rereads both; old section aliases Other");

    reset(); rfm_fail = 1;
    season_lookup_set("rfm1", "gdb1", "Alpha");
    assert(!season_key("SOnly") && rfm_reads == 1 && gdb_reads == 1);
    rfm_fail = 0;
    season_lookup_set("rfm1", "gdb1", "Alpha");
    assert(!season_key("SOnly") && rfm_reads == 1 && gdb_reads == 1);
    season_lookup_set("", "", "");
    season_lookup_set("rfm1", "gdb1", "Alpha");
    value(season_key("SOnly"), "A-Alpha");
    assert(rfm_reads == 2 && gdb_reads == 2);
    puts("actual rFm read failure: same path does not retry; test-only explicit invalidation does");

    reset(); gdb_fail = 1;
    season_lookup_set("rfm1", "gdb1", "Alpha");
    assert(!season_gdb_key("GOnly") && rfm_reads == 1 && gdb_reads == 1);
    value(season_key("Shared"), "R-A");
    gdb_fail = 0;
    season_lookup_set("rfm1", "gdb1", "Alpha");
    assert(!season_gdb_key("GOnly") && rfm_reads == 1 && gdb_reads == 1);
    season_lookup_set("", "", "");
    season_lookup_set("rfm1", "gdb1", "Alpha");
    value(season_gdb_key("GOnly"), "G-A");
    assert(rfm_reads == 2 && gdb_reads == 2);
    puts("actual GDB read failure: same path does not retry; test-only explicit invalidation does");

    reset(); candidate_valid = 0; gdb_fail = 1;
    candidate_set(20, "rfm1", "gdb1", "Alpha");
    assert(!season_gdb_key("GOnly") && rfm_reads == 1 && gdb_reads == 1);
    gdb_fail = 0;
    candidate_set(20, "rfm1", "gdb1", "Alpha");
    assert(!season_gdb_key("GOnly") && rfm_reads == 1 && gdb_reads == 1);
    candidate_set(21, "rfm1", "gdb1", "Alpha");
    value(season_gdb_key("GOnly"), "G-A");
    assert(rfm_reads == 2 && gdb_reads == 2);
    puts("test-only epoch candidate: failed GDB still not retried until epoch changes");
    season_lookup_set("", "", "");
    return 0;
}
