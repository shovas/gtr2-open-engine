/* SPDX-License-Identifier: MPL-2.0
 * Focused regression for game/common.c:str_unquote.
 * Build on a POSIX host with:
 *   cc -std=c99 -O0 -ffunction-sections -fdata-sections -Igame \
 *      game/common.c tests/test_str_unquote.c -Wl,--gc-sections \
 *      -o "${TMPDIR:-/tmp}/test_str_unquote"
 */
#include "common.h"

#include <stdio.h>
#include <string.h>

static int check(const char *name, const char *actual, const char *expected) {
    if (strcmp(actual, expected) == 0) return 1;
    fprintf(stderr, "FAIL %s: got <%s>, expected <%s>\n", name, actual, expected);
    return 0;
}

int main(void) {
    char payload[561], quoted[564], out[600];
    char small[5];
    char alias_before[32] = "  \"overlap\"  ";
    char alias_after[32] = "\"overlap\"      ";
    char cap_zero[2] = {'x', '\0'};
    size_t i;
    int ok = 1;

    for (i = 0; i < 560; i++) payload[i] = (char)('A' + (i % 26));
    payload[560] = 0;
    quoted[0] = '"';
    memcpy(quoted + 1, payload, 560);
    quoted[561] = '"';
    quoted[562] = 0;
    str_unquote(out, sizeof(out), quoted);
    ok &= check("560-byte quoted value", out, payload);

    str_unquote(out, sizeof(out), "  \"hello world\" \t");
    ok &= check("short quoted value and outer trim", out, "hello world");
    str_unquote(out, sizeof(out), "  unquoted value \t");
    ok &= check("unquoted value and trim", out, "unquoted value");
    str_unquote(out, sizeof(out), "\"missing close  \t");
    ok &= check("missing closing quote", out, "missing close");
    str_unquote(out, sizeof(out), "\"first\" ignored \"later\"");
    ok &= check("first closing quote semantics", out, "first");

    small[0] = 'x'; small[1] = 'x'; small[2] = 'x'; small[3] = 'x'; small[4] = '\0';
    str_unquote(small, sizeof(small), "\"abcdef\"");
    ok &= check("small destination cap", small, "abcd");
    str_unquote(cap_zero, 0, "changed");
    ok &= check("zero destination cap", cap_zero, "x");

    str_unquote(alias_before, sizeof(alias_before), alias_before);
    ok &= check("same-buffer alias", alias_before, "overlap");
    str_unquote(alias_after + 3, sizeof(alias_after) - 3, alias_after);
    ok &= check("overlapping destination after source", alias_after + 3, "overlap");
    str_unquote(out, sizeof(out), 0);
    ok &= check("null source", out, "");

    if (!ok) return 1;
    puts("PASS: str_unquote preserves long values, quoting/trim semantics, destination caps, and overlap safety");
    return 0;
}
