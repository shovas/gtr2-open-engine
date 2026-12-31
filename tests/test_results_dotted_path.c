/* SPDX-License-Identifier: MPL-2.0
 * Focused tests of actual GTR2 INI exporter and its internal path formatter.
 * Build with -ffunction-sections -fdata-sections -Wl,--gc-sections.
 */
#include "../game/results.c"

static const char *test_gdb;
const char *track_gdb_path(void) { return test_gdb; }
float settings_value(const char *key, float fallback) { (void)key; return fallback; }
int net_active(void) { return 0; }
void *xrealloc(void *p, size_t n) {
    void *q = realloc(p, n);
    if (!q) abort();
    return q;
}
void str_copy(char *dst, size_t cap, const char *src) {
    if (cap) snprintf(dst, cap, "%s", src ? src : "");
}

static int expect(int ok, const char *what) {
    if (!ok) fprintf(stderr, "FAIL: %s\n", what);
    return ok;
}

static int exporter(const char *gdb, const char *scene, const char *aidb) {
    Buf b = {0};
    char want_scene[640], want_aidb[640];
    int ok;
    test_gdb = gdb;
    snprintf(want_scene, sizeof(want_scene), "\r\nScene=%s\r\n", scene);
    snprintf(want_aidb, sizeof(want_aidb), "\r\nAIDB=%s\r\n", aidb);
    gtr2_ini(&b, NULL, 0);
    ok = expect(b.p && strstr(b.p, want_scene) && strstr(b.p, want_aidb),
                "actual exporter Scene and AIDB paths");
    buf_free(&b);
    return ok;
}

int main(int argc, char **argv) {
    int ok = 1;
    char out[64];
    char tiny[5] = {'X', 'X', 'X', 'X', 'X'};
    if (argc == 2 && strcmp(argv[1], "zero-null") == 0) {
        ini_game_path("GameData/a.gdb", NULL, 0, ".TRK");
        return 0;
    }
    ok &= exporter("C:/sim/GameData/Locations/Imola/4Imol.gdb",
                   "GAMEDATA\\LOCATIONS\\IMOLA\\4IMOL.TRK",
                   "GAMEDATA\\LOCATIONS\\IMOLA\\4IMOL.AIW");
    ok &= exporter("C:/sim/GameData/Locations/Track.v2/fast.v3.gdb",
                   "GAMEDATA\\LOCATIONS\\TRACK.V2\\FAST.V3.TRK",
                   "GAMEDATA\\LOCATIONS\\TRACK.V2\\FAST.V3.AIW");
    ok &= exporter("C:\\sim\\GameData\\Locations\\Track.v2\\fast.v3.gdb",
                   "GAMEDATA\\LOCATIONS\\TRACK.V2\\FAST.V3.TRK",
                   "GAMEDATA\\LOCATIONS\\TRACK.V2\\FAST.V3.AIW");
    ini_game_path("GameData/track/name", out, sizeof(out), ".TRK");
    ok &= expect(strcmp(out, "GAMEDATA\\TRACK\\NAME.TRK") == 0, "no-extension path");
    ini_game_path("Local/track.v2/name.gdb", out, sizeof(out), ".AIW");
    ok &= expect(strcmp(out, "LOCAL\\TRACK.V2\\NAME.AIW") == 0, "path without GameData");
    ini_game_path("GameData/a.gdb", out, 13, ".TRK");
    ok &= expect(strcmp(out, "GAMEDATA\\A.T") == 0, "short capacity inside extension");
    ini_game_path("GameData/a.gdb", tiny, 0, ".TRK");
    ok &= expect(tiny[0] == 'X' && tiny[1] == 'X', "zero capacity leaves canary unchanged");
    memset(tiny, 'X', sizeof(tiny));
    ini_game_path("GameData/a.gdb", tiny, 1, ".TRK");
    ok &= expect(tiny[0] == 0 && tiny[1] == 'X', "capacity one writes only terminator");
    memset(tiny, 'X', sizeof(tiny));
    ini_game_path("GameData/a.gdb", tiny, 4, ".TRK");
    ok &= expect(strcmp(tiny, "GAM") == 0 && tiny[4] == 'X', "short capacity and canary");
    if (!ok) return 1;
    puts("PASS: GTR2 results dotted paths and capacity");
    return 0;
}
