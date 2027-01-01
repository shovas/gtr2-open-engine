/* SPDX-License-Identifier: MPL-2.0 */
/* Reuse the existing synthetic storage seam and actual extracted progress bodies. */
#define main existing_progress_regressions
#include "test_ds_progress_failure_model.c"
#undef main

static void reload_cache(void) {
    memset(g_ds_prog, 0, sizeof(g_ds_prog));
    g_ds_prog_count = g_ds_prog_loaded = g_ds_prog_read_error = 0;
    ds_prog_load();
}

#ifndef EQUALS_BASELINE
static void round_trip(const char *title) {
    int writes;
    reset("", 0);
    ds_prog_record(title, 1, 10.5f);
    assert(output_opens == 1 && attempted_renames == 1);
    reload_cache();
    assert(g_ds_prog_count == 1 && !g_ds_prog_read_error);
    assert(!strcmp(g_ds_prog[0].title, title));
    assert(g_ds_prog[0].grade == 1 && g_ds_prog[0].best_time == 10.5f);
    ds_prog_record(title, 2, 9.25f);
    assert(g_ds_prog_count == 1 && attempted_renames == 2);
    writes = attempted_renames;
    ds_prog_record(title, 1, 12.0f);
    assert(attempted_renames == writes && g_ds_prog_count == 1);
    reload_cache();
    assert(g_ds_prog_count == 1 && !strcmp(g_ds_prog[0].title, title));
    assert(g_ds_prog[0].grade == 2 && g_ds_prog[0].best_time == 9.25f);
}
#endif

int main(void) {
#ifdef EQUALS_BASELINE
    reset("", 0);
    ds_prog_record("School - Turn=2", 1, 10.5f);
    assert(attempted_renames == 1);
    reload_cache();
    assert(g_ds_prog_count == 1);
    assert(!strcmp(g_ds_prog[0].title, "School - Turn"));
    assert(g_ds_prog[0].grade == 2); /* atoi("2=1") reads the title's suffix */
    assert(strcmp(g_ds_prog[0].title, "School - Turn=2"));
    puts("baseline: engine-written equals title reloads under a different name");
#else
    char longest[128];
    memset(longest, 'x', sizeof(longest) - 1);
    longest[62] = '=';
    longest[sizeof(longest) - 1] = '\0';
    assert(strlen(longest) == 127);
    round_trip("School - Turn 1");
    round_trip("School - Turn=1");
    round_trip("School=Tour - Turn=1");
    round_trip("School,Training - Turn=1,Level 2");
    round_trip(longest);
    reset("not-a-row\nno-comma=1\n", 1);
    ds_prog_load();
    assert(!g_ds_prog_count && g_ds_prog_read_error);
    assert(!output_opens && !attempted_renames && !remove_calls);
    puts("round trips: plain/equals/multiple/commas/127 bytes; malformed no-comma marked unsafe");
#endif
    return 0;
}
