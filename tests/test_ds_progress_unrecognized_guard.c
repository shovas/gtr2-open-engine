/* SPDX-License-Identifier: MPL-2.0 */
/* Production progress bodies with existing synthetic fopencookie storage. */
#define main existing_progress_regressions
#include "test_ds_progress_failure_model.c"
#undef main

static void malformed(const char *input) {
    size_t size = strlen(input);
    assert(size < CAP);
    reset(input, 1);
    ds_prog_record("A", 2, 4);
    /* Both valid rows are loaded even if an unknown fragment lies between them. */
    assert(g_ds_prog_count == 2);
    assert(!strcmp(g_ds_prog[0].title, "A") && g_ds_prog[0].grade == 2);
    assert(!strcmp(g_ds_prog[1].title, "B") && g_ds_prog[1].grade == 2);
#ifdef UNRECOGNIZED_BASELINE
    assert(!g_ds_prog_read_error && output_opens == 1 && attempted_renames == 1);
    assert(target_size != size || memcmp(target, input, size));
    assert(!strstr(target, "unrecognized") && !strstr(target, "// comment") && !strstr(target, "broken=1") && !strstr(target, "\xff"));
#else
    assert(g_ds_prog_read_error && !output_opens && !attempted_renames && !remove_calls);
    assert(target_size == size && !memcmp(target, input, size));
    ds_prog_record("B", 2, 2); /* a second changed value does not bypass sticky guard */
    assert(g_ds_prog[1].best_time == 2 && g_ds_prog_read_error);
    assert(!output_opens && !attempted_renames && !remove_calls);
    assert(target_size == size && !memcmp(target, input, size));
#endif
}

int main(void) {
    malformed("unrecognized\nA=1,5\nB=2,3\n");
    malformed("A=1,5\nunrecognized\nB=2,3\n");
    malformed("A=1,5\nB=2,3\nunrecognized\n");
    malformed("A=1,5\n// comment to preserve\nB=2,3\n");
    malformed("A=1,5\nbroken=1\nB=2,3\n");
    malformed("A=1,5\n\xff" "invalid\nB=2,3\n");
#ifndef UNRECOGNIZED_BASELINE
    /* Blank ASCII/CRLF fragments remain benign; saving normalizes them away. */
    reset(" \t\r\nA=1,5\n\nB=2,3\n", 1);
    ds_prog_record("A", 2, 4);
    assert(!g_ds_prog_read_error && g_ds_prog_count == 2);
    assert(output_opens == 1 && attempted_renames == 1 && !remove_calls);
    assert(strstr(target, "A=2,4.000\n") && strstr(target, "B=2,3.000\n"));
    reset("A=1,5\nB=2,3\n", 1);
    ds_prog_record("A", 2, 4);
    assert(!g_ds_prog_read_error && output_opens == 1 && attempted_renames == 1);
    puts("unknown fragments suppressed; whitespace and ordinary rows saved");
#else
    puts("baseline: unrecognized fragments omitted from published snapshot");
#endif
    return 0;
}
