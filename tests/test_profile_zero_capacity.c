/* SPDX-License-Identifier: MPL-2.0
 * Isolated host regression using the production profile reader and a temporary
 * test profile. The caller supplies its root and a mode for subprocess tests.
 */
#include "profile.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    char canary[4] = {'X', 'Y', 'Z', 'Q'};
    char small[4] = {'X', 'Y', 'Z', 'Q'};
    char full[16];
    if (argc != 3 || !profile_open(argv[1], "test")) {
        fprintf(stderr, "FAIL: open temporary test profile\n");
        return 2;
    }
    if (strcmp(argv[2], "zero-null") == 0) {
        if (!profile_get("Value", NULL, 0)) return 1;
        if (!profile_get("Empty", NULL, 0)) return 1;
        if (profile_get("Missing", NULL, 0)) return 1;
    } else if (strcmp(argv[2], "zero-canary") == 0) {
        if (!profile_get("Value", canary, 0) || memcmp(canary, "XYZQ", 4)) return 1;
        if (!profile_get("Empty", canary, 0) || memcmp(canary, "XYZQ", 4)) return 1;
        if (profile_get("Missing", canary, 0) || memcmp(canary, "XYZQ", 4)) return 1;
    } else if (strcmp(argv[2], "normal") == 0) {
        if (!profile_get("Value", small, 1) || small[0] != 0 || small[1] != 'Y') return 1;
        small[0] = 'X';
        if (profile_get("Missing", small, 1) || small[0] != 0 || small[1] != 'Y') return 1;
        if (!profile_get("Value", small, sizeof(small)) || strcmp(small, "alp")) return 1;
        if (!profile_get("Value", full, sizeof(full)) || strcmp(full, "alphabet")) return 1;
        if (profile_get("Missing", full, sizeof(full)) || full[0] != 0) return 1;
    } else {
        return 2;
    }
    puts("PASS: profile capacity case");
    return 0;
}
