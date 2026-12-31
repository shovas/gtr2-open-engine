/* SPDX-License-Identifier: MPL-2.0
 * Production profile scanner with deterministic, non-mutating directory fakes. */
#include "profile.h"
#include "plat.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

enum { NORMAL, MANY, DEEP, LONG_PATH, OPEN_FAIL, READ_FAIL, CLOSE_FAIL, EXTRA_INELIGIBLE, CHILD_OPEN_FAIL, EXTRA_SERVER };
static int mode, count, next_index[16], open_calls, close_calls, fail_root_format;
int __wrap_snprintf(char *out, size_t cap, const char *format, ...) {
    va_list ap; int n;
    if (fail_root_format && !strcmp(format, "%s/UserData")) return -1;
    va_start(ap, format); n = vsnprintf(out, cap, format, ap); va_end(ap); return n;
}
const char *plat_own_root(const char *root) { return root; }
int plat_dir_open(const char *path) {
    int fd;
    (void)path;
    if (mode == OPEN_FAIL || (mode == CHILD_OPEN_FAIL && strstr(path, "/denied"))) return -1;
    fd = ++open_calls;
    if (fd >= (int)(sizeof(next_index) / sizeof(next_index[0]))) return -1;
    next_index[fd] = 0;
    return fd;
}
int plat_dir_read(int fd, PlatDirEntry *ent) {
    int i = next_index[fd]++;
    memset(ent, 0, sizeof(*ent));
    if (mode == EXTRA_SERVER && fd == 2) {
        if (i) return 0;
        strcpy(ent->name, "DedicatedServer.plr"); return 1;
    }
    if (mode == EXTRA_SERVER && i == count) {
        strcpy(ent->name, "DedicatedServer"); ent->st.is_dir = 1; return 1;
    }
    if (mode == DEEP) {
        if (i) return 0;
        strcpy(ent->name, "d"); ent->st.is_dir = 1; return 1;
    }
    if (mode == CHILD_OPEN_FAIL) {
        if (i == 0) { strcpy(ent->name, "denied"); ent->st.is_dir = 1; return 1; }
        if (i == 1) { strcpy(ent->name, "kept.plr"); return 1; }
        return 0;
    }
    if (mode == LONG_PATH) {
        if (i == 0) { memset(ent->name, 'x', 250); strcpy(ent->name + 250, ".plr"); return 1; }
        if (i == 1) { strcpy(ent->name, "ok.plr"); return 1; }
        return 0;
    }
    if (mode == READ_FAIL && i == 2) return -1;
    if (i < count) { snprintf(ent->name, sizeof(ent->name), "p%03d.plr", i); return 1; }
    if (mode == EXTRA_INELIGIBLE && i == count) { strcpy(ent->name, ".hidden.plr"); return 1; }
    if (mode == EXTRA_INELIGIBLE && i == count + 1) {
        memset(ent->name, 'z', 64); strcpy(ent->name + 64, ".plr"); return 1;
    }
    return 0;
}
int plat_dir_close(int fd) { (void)fd; close_calls++; return mode == CLOSE_FAIL ? -1 : 0; }

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #x); return 1; } } while (0)
static void reset(int m, int n) { mode = m; count = n; open_calls = close_calls = 0; memset(next_index, 0, sizeof(next_index)); }
static int snapshot(int m, int n, const char *root) {
    int i, actual;
    reset(m, n); actual = profile_scan(root);
    printf("mode=%d count=%d open=%d close=%d", m, actual, open_calls, close_calls);
    for (i = 0; i < actual; i++) printf(" %s", profile_name(i));
    putchar('\n'); return 0;
}
int main(int argc, char **argv) {
    char root[700];
    if (argc > 1 && !strcmp(argv[1], "--snapshot")) {
        memset(root, 'r', 300); root[300] = 0;
        snapshot(NORMAL, 2, "R"); snapshot(MANY, 64, "R"); snapshot(MANY, 65, "R");
        snapshot(READ_FAIL, 4, "R"); snapshot(OPEN_FAIL, 0, "R"); snapshot(CLOSE_FAIL, 2, "R");
        snapshot(DEEP, 0, "R"); snapshot(LONG_PATH, 0, root); snapshot(EXTRA_INELIGIBLE, 64, "R");
        snapshot(CHILD_OPEN_FAIL, 0, "R"); snapshot(EXTRA_SERVER, 64, "R");
        return 0;
    }
#ifndef TEST_BASELINE
    reset(NORMAL, 2); CHECK(profile_scan("R") == 2 && profile_scan_issues() == 0);
    CHECK(!strcmp(profile_name(0), "p000") && !strcmp(profile_name(1), "p001"));
    reset(MANY, 64); CHECK(profile_scan("R") == 64 && profile_scan_issues() == 0);
    CHECK(!strcmp(profile_name(0), "p000") && !strcmp(profile_name(63), "p063"));
    reset(MANY, 65); CHECK(profile_scan("R") == 64 && profile_scan_issues() == PROFILE_SCAN_COUNT_LIMIT);
    CHECK(!strcmp(profile_name(0), "p000") && !strcmp(profile_name(63), "p063"));
    reset(EXTRA_INELIGIBLE, 64); CHECK(profile_scan("R") == 64 && profile_scan_issues() == 0);
    reset(EXTRA_SERVER, 64); CHECK(profile_scan("R") == 64 && profile_scan_issues() == 0 && close_calls == 2);
    reset(NORMAL, 2); fail_root_format = 1;
    CHECK(profile_scan("R") == 0 && profile_scan_issues() == PROFILE_SCAN_PATH_LIMIT && open_calls == 0);
    fail_root_format = 0;
    reset(OPEN_FAIL, 0); CHECK(profile_scan("R") == 0 && profile_scan_issues() == PROFILE_SCAN_OPEN_ERROR && close_calls == 0);
    reset(CHILD_OPEN_FAIL, 0); CHECK(profile_scan("R") == 1 && profile_scan_issues() == PROFILE_SCAN_OPEN_ERROR && !strcmp(profile_name(0), "kept"));
    reset(READ_FAIL, 4); CHECK(profile_scan("R") == 2 && profile_scan_issues() == PROFILE_SCAN_READ_ERROR && close_calls == 1);
    reset(CLOSE_FAIL, 2); CHECK(profile_scan("R") == 2 && profile_scan_issues() == PROFILE_SCAN_CLOSE_ERROR && close_calls == 1);
    reset(DEEP, 0); CHECK(profile_scan("R") == 0 && profile_scan_issues() == PROFILE_SCAN_DEPTH_LIMIT && close_calls == 7);
    memset(root, 'r', 300); root[300] = 0;
    reset(LONG_PATH, 0); CHECK(profile_scan(root) == 1 && profile_scan_issues() == PROFILE_SCAN_PATH_LIMIT && !strcmp(profile_name(0), "ok"));
    memset(root, 'r', sizeof(root)-1); root[sizeof(root)-1] = 0;
    reset(NORMAL, 0); CHECK(profile_scan(root) == 0 && profile_scan_issues() == PROFILE_SCAN_PATH_LIMIT && open_calls == 0);
    reset(NORMAL, 0); CHECK(profile_scan("R") == 0 && profile_scan_issues() == 0);
    puts("PASS: profile scan observed issues and reset"); return 0;
#else
    (void)root; return 2;
#endif
}
