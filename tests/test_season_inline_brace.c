/* SPDX-License-Identifier: MPL-2.0 */
/* Real season parser and public lookups, with only file reads faked. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

static const char *gdb_text, *rfm_text;
unsigned modfs_generation(void) { return 0; }
int read_file(const char *path, uint8_t **out, size_t *size) {
    const char *src = !strcmp(path, "gdb") ? gdb_text : !strcmp(path, "rfm") ? rfm_text : 0;
    if (!src) { *out = 0; *size = 0; return 0; }
    *size = strlen(src);
    *out = malloc(*size + 1);
    assert(*out);
    memcpy(*out, src, *size + 1);
    return 1;
}
#include "season_under_test.c"

int main(void) {
#ifdef BRACE_BASELINE
    gdb_text = "Event{X=1}\n";
    season_lookup_set("", "gdb", "");
    assert(tree_child(&g_gdb, -1, "Event") == -1);
    assert(season_gdb_key("X") && strcmp(season_gdb_key("X"), "1"));
    season_lookup_set("", "", "");
    puts("baseline: restored braces corrupt stored name and value");
#else
    int root, group, other, section, empty;
    gdb_text = "Event{\r\n"
               "Max Vehicles=80\r\n"
               "Group{Alpha=1}\r\n"
               "Other{Beta=2}\r\n"
               "Empty={}\r\n"
               "Quoted=\"x{y}//z\" // comment\r\n"
               "}\r\n";
    rfm_text = "Season=Champ{\nSceneOrder{Imola}\nEmpty={}\n}\nRootKey=Root\n";
    season_lookup_set("rfm", "gdb", "Champ");
    root = tree_child(&g_gdb, -1, "Event");
    assert(root >= 0 && !strcmp(g_gdb.n[root].name, "Event"));
    assert(g_gdb.n[root].parent == -1);
    assert(!strcmp(season_gdb_key("max vehicles"), "80"));
    group = tree_child(&g_gdb, root, "Group");
    other = tree_child(&g_gdb, root, "Other");
    empty = tree_child(&g_gdb, root, "Empty");
    assert(group >= 0 && other >= 0 && empty >= 0);
    assert(g_gdb.n[group].parent == root && g_gdb.n[other].parent == root);
    assert(g_gdb.n[group].next == other && g_gdb.n[other].next == empty);
    assert(!strcmp(g_gdb.n[tree_child(&g_gdb, group, "Alpha")].value, "1"));
    assert(!strcmp(g_gdb.n[tree_child(&g_gdb, other, "Beta")].value, "2"));
    assert(g_gdb.n[empty].value && !strcmp(g_gdb.n[empty].value, ""));
    assert(!strcmp(season_gdb_key("Quoted"), "\"x{y}//z\""));
    assert(season_race_count() == 1 && !strcmp(season_race_event(0), "Imola"));
    assert(!strcmp(season_key("RootKey"), "Root"));
    section = season_section("Group");
    assert(section >= 0 && !strcmp(season_child_name(section, 0), "Alpha"));
    assert(!strcmp(season_child_value(section, 0), "1"));
    assert(!strcmp(season_child_name(section, 1), ""));
    /* Different paths force real tree_free/reload; no old pointers are retained. */
    season_lookup_set("", "", "");
    assert(!season_gdb_key("Max Vehicles") && season_race_count() == 0);
    gdb_text = "Event{A{B{Key=1}C{Key=2}}}\n";
    season_lookup_set("", "gdb", "");
    root = tree_child(&g_gdb, -1, "Event");
    group = tree_child(&g_gdb, root, "A");
    other = tree_child(&g_gdb, group, "B");
    empty = tree_child(&g_gdb, group, "C");
    assert(root >= 0 && group >= 0 && other >= 0 && empty >= 0);
    assert(g_gdb.n[group].parent == root && g_gdb.n[other].parent == group);
    assert(g_gdb.n[other].next == empty && g_gdb.n[empty].parent == group);
    assert(!strcmp(g_gdb.n[tree_child(&g_gdb, other, "Key")].value, "1"));
    assert(!strcmp(g_gdb.n[tree_child(&g_gdb, empty, "Key")].value, "2"));
    season_lookup_set("", "", "");
    gdb_text = " Event {\n Max Vehicles = 50 \n Group {\n Alpha = 3 \n }\n}\n";
    rfm_text = "Season = Champ {\n SceneOrder {\n Spa\n }\n}\n";
    season_lookup_set("rfm", "gdb", "Champ");
    assert(!strcmp(season_gdb_key("Max Vehicles"), "50"));
    section = season_section("Group");
    assert(section >= 0 && !strcmp(season_child_value(section, 0), "3"));
    assert(season_race_count() == 1 && !strcmp(season_race_event(0), "Spa"));
    season_lookup_set("", "", "");
    puts("inline and multiline season trees: ok");
#endif
    return 0;
}
