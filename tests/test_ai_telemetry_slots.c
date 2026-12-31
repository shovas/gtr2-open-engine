/* SPDX-License-Identifier: MPL-2.0 */
#include "common.h"
#include "fsutil.h"
#include "plat.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static struct { int on, fd; double t; } g_telem;
static int probes, opens, writes, available, fail_open, mkdirs, flags_seen;
static char opened[PATH_CAP + 32], output[4096];
static const char *apps_root(void) { return "root"; }
const char *plat_own_root(const char *root) { return root; }
void make_dirs(const char *path) { assert(!strcmp(path, "root/UserData/LOG")); mkdirs++; }
int fs_stamp(const char *path, FsStamp *st) {
    int i = -1;
    (void)st;
    assert(sscanf(path, "root/UserData/LOG/rfvita_telem_%d.csv", &i) == 1);
    assert(i == probes++);
    return i != available;
}
int plat_open(const char *path, int flags) {
    opens++; flags_seen = flags; snprintf(opened, sizeof(opened), "%s", path);
    return fail_open ? -1 : 17;
}
int plat_write(int fd, const void *data, size_t bytes) {
    size_t n = strlen(output);
    assert(fd == 17 && n + bytes < sizeof(output));
    memcpy(output + n, data, (size_t)bytes); output[n + bytes] = 0; writes++; return bytes;
}
#include "telem_open.inc"
static void reset(int free_slot, int open_fails) {
    g_telem.on = 1; g_telem.fd = -1; g_telem.t = 99;
    probes = opens = writes = mkdirs = flags_seen = 0;
    available = free_slot; fail_open = open_fails; opened[0] = output[0] = 0;
}
int main(void) {
    reset(-1, 0); telem_open();
    assert(probes == 1000 && !opens && !writes && mkdirs == 1);
    assert(g_telem.on == 0 && g_telem.fd == -1 && g_telem.t == 0);
    reset(0, 0); telem_open();
    assert(probes == 1 && opens == 1 && g_telem.on && g_telem.fd == 17 && g_telem.t == 0);
    assert(!strcmp(opened, "root/UserData/LOG/rfvita_telem_000.csv"));
    assert(flags_seen == (PLAT_O_WRITE | PLAT_O_CREATE | PLAT_O_TRUNC));
    assert(writes == 6 && strstr(output, "t,dt,vehicle,track,") == output && strstr(output, ",rr_wear\n"));
    reset(999, 0); telem_open();
    assert(probes == 1000 && opens == 1 && g_telem.fd == 17 && g_telem.on);
    assert(!strcmp(opened, "root/UserData/LOG/rfvita_telem_999.csv"));
    reset(4, 1); telem_open();
    assert(probes == 5 && opens == 1 && !writes && g_telem.fd == -1 && !g_telem.on && g_telem.t == 0);
    puts("AI telemetry slots: ok");
    return 0;
}
