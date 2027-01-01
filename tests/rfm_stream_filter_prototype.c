/* SPDX-License-Identifier: MPL-2.0 */
/* Test-only: unbounded filter terms; legacy first-48 property span limit. */
#include <stddef.h>
#include <string.h>
#include <strings.h>

typedef struct { const char *text; size_t len; } StreamSpan;
int stream_filter_prototype(const char *filter, const char *properties) {
    StreamSpan props[48];
    size_t count = 0;
    const char *p = properties ? properties : "";
    int or_match = 0, and_seen = 0, and_failed = 0, veto = 0;
    char mode = '|';
    while (*p && count < 48) {
        size_t n;
        p += strspn(p, " ,\t");
        if (!*p) break;
        n = strcspn(p, " ,\t");
        props[count].text = p; props[count].len = n; count++;
        p += n;
    }
    p = filter ? filter : "";
    while (*p) {
        size_t n, i;
        int found = 0;
        while (*p && strchr(" ,\t|&!", *p)) {
            if (*p == '|' || *p == '&' || *p == '!') mode = *p;
            p++;
        }
        if (!*p) break;
        n = strcspn(p, " ,\t|&!");
        if (n == 3 && !strncasecmp(p, "OR:", 3)) mode = '|';
        else if (n == 4 && !strncasecmp(p, "AND:", 4)) mode = '&';
        else if (n == 4 && !strncasecmp(p, "NOT:", 4)) mode = '!';
        else {
            for (i = 0; i < count; i++) {
                if ((props[i].len == n && !strncasecmp(props[i].text, p, n)) || (n == 1 && *p == '*')) {
                    found = 1;
                    break;
                }
            }
            if (mode == '|' && found) or_match = 1;
            if (mode == '&') { and_seen = 1; if (!found) and_failed = 1; }
            if (mode == '!' && found) veto = 1;
        }
        p += n;
    }
    return !veto && (or_match || (and_seen && !and_failed));
}
