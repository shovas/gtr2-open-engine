/* SPDX-License-Identifier: MPL-2.0 */
/* Reuse the existing fault-injection storage seam; the extracted bodies are production. */
#define main existing_progress_regressions
#include "test_ds_progress_failure_model.c"
#undef main

static void make_full(char *out, size_t cap, const char *tail) {
    size_t used = 0;
    int i;
    for (i = 0; i < DS_MAX_ENTRIES; i++) {
        int n = snprintf(out + used, cap - used, "R%03d=1,5\n", i);
        assert(n > 0 && (size_t)n < cap - used);
        used += (size_t)n;
    }
    assert(strlen(tail) < cap - used);
    strcpy(out + used, tail);
}

int main(void) {
    char input[CAP];
    make_full(input, sizeof(input), "EXTRA=2,3\n");
    reset(input, 1);
    ds_prog_record("R000", 2, 4);
    assert(g_ds_prog_count == DS_MAX_ENTRIES);
#ifdef CAPACITY_BASELINE
    /* Historical pre-fix production code loses the extra line on a changed grade. */
    assert(!g_ds_prog_read_error && output_opens == 1 && attempted_renames == 1);
    assert(!strstr(target, "EXTRA=") && strcmp(target, input));
    puts("baseline: extra entry omitted during publication");
#else
    assert(g_ds_prog_read_error && !output_opens && !attempted_renames && !remove_calls);
    assert(!strcmp(target, input));
    ds_prog_record("R001", 2, 4); /* unsafe state remains sticky */
    assert(!output_opens && !attempted_renames && !remove_calls && !strcmp(target, input));

    for (int i = 0; i < 2; i++) {
        make_full(input, sizeof(input), "");
        if (i) input[strlen(input) - 1] = '\0'; /* final record without newline */
        reset(input, 1);
        ds_prog_record("R000", 2, 4);
        assert(g_ds_prog_count == DS_MAX_ENTRIES && !g_ds_prog_read_error);
        assert(output_opens == 1 && attempted_renames == 1 && !remove_calls);
        assert(strstr(target, "R000=2,4.000\n") && strstr(target, "R255=1,5.000\n"));
    }
    /* A stream error encountered on the first read after capacity stays unsafe. */
    make_full(input, sizeof(input), "");
    reset(input, 1);
    read_failure = 1;
    read_fail_after = target_size;
    ds_prog_record("R000", 2, 4);
    assert(observed_read_fault && g_ds_prog_read_error && !output_opens && !attempted_renames && !remove_calls);
    assert(!strcmp(target, input));

    /* fgets can succeed when its first byte is NUL; don't use strlen for the tail. */
    make_full(input, sizeof(input), "");
    reset(input, 1);
    { size_t original = target_size;
      assert(original + 2 < CAP);
      target[original] = '\0'; target[original + 1] = '\n'; target[original + 2] = '\0';
      target_size += 2;
      ds_prog_record("R000", 2, 4);
      assert(g_ds_prog_read_error && !output_opens && !attempted_renames && !remove_calls);
      assert(target_size == original + 2 && !memcmp(target, input, original));
      assert(target[original] == '\0' && target[original + 1] == '\n');
    }

    for (int i = 0; i < 2; i++) {
        make_full(input, sizeof(input), i ? "not-a-record\n" : "\n");
        reset(input, 1);
        ds_prog_record("R000", 2, 4);
        assert(g_ds_prog_read_error && !output_opens && !attempted_renames && !remove_calls);
        assert(!strcmp(target, input));
    }
    reset("A=1,5\nB=2,3\n", 1);
    ds_prog_record("A", 2, 4);
    assert(!g_ds_prog_read_error && output_opens == 1 && attempted_renames == 1);
    assert(strstr(target, "A=2,4.000\n") && strstr(target, "B=2,3.000\n"));
    puts("capacity: exact EOF, extra row/blank/invalid and ordinary controls pass");
#endif
    return 0;
}
