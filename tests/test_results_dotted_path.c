/* SPDX-License-Identifier: MPL-2.0
 * Focused tests of actual GTR2 INI exporter and its internal path formatter.
 * Build with -ffunction-sections -fdata-sections -Wl,--gc-sections.
 */
#ifndef RESULTS_SOURCE
#define RESULTS_SOURCE "../game/results.c"
#endif
#include RESULTS_SOURCE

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

static int contains_bytes(const Buf *b, const char *needle) {
    size_t i, n = strlen(needle);
    if (n > b->n) return 0;
    for (i = 0; i <= b->n - n; i++) if (!memcmp(b->p + i, needle, n)) return 1;
    return 0;
}

static int header_and_slot(int dump) {
    static const char prefix[] = "//[[gMa1.000f (c)2004    ]] [[";
    static const char suffix[] = "]]\r\n[Header]\r\n";
    ResCar car = {0}; ResultsDriver d = {0}; Buf b = {0}; size_t i, nuls = 0, off = sizeof(prefix) - 1;
    int ok = 1;
    /* Force growth while writing prefix and the in-span NUL sequence. */
    b.p=malloc(1);if(!b.p)abort();b.p[0]=0;b.cap=1;
    car.used=1;car.slot=0;str_copy(car.name,sizeof(car.name),"Synthetic Driver");
    str_copy(car.veh_name,sizeof(car.veh_name),"Synthetic Car");str_copy(car.number,sizeof(car.number),"7");
    str_copy(car.team,sizeof(car.team),"Synthetic Team");car.last_lap_dist=100;
    g_cars=&car;g_cars_room=1;d.slot=0;d.laps=1;d.best=90;d.finish_t=100;
    test_gdb="C:/sim/GameData/Locations/Imola/4Imol.gdb";g_ses.kind=7;
    str_copy(g_ses.date_str,sizeof(g_ses.date_str),"2000/01/01 00:00:00");g_wk.w.track_length=100;
    gtr2_ini(&b,&d,1);
    ok &= expect(b.p && b.n >= off+12+sizeof(suffix)-1 && !memcmp(b.p,prefix,off),"header prefix bytes");
    if (!ok) {buf_free(&b);g_cars=NULL;g_cars_room=0;return 0;}
    for(i=0;i<12;i++)ok &= expect(b.p[off+i]==0,"twelve in-span NUL bytes");
    ok &= expect(!memcmp(b.p+off+12,suffix,sizeof(suffix)-1),"closing header and Header section");
    for(i=0;i<b.n;i++)if(!b.p[i])nuls++;
    ok &= expect(nuls==12 && b.p[b.n]==0 && b.n==off+12+strlen(b.p+off+12),"total length and sentinel");
    ok &= expect(contains_bytes(&b,"Scene=GAMEDATA\\LOCATIONS\\IMOLA\\4IMOL.TRK\r\n") &&
                 contains_bytes(&b,"AIDB=GAMEDATA\\LOCATIONS\\IMOLA\\4IMOL.AIW\r\n") &&
                 contains_bytes(&b,"[Slot000]\r\nDriver=Synthetic Driver\r\n") &&
                 contains_bytes(&b,"\r\n[END]\r\n"),"length-aware downstream fields");
    if(dump && ok)ok &= expect(fwrite(b.p,1,b.n,stdout)==b.n,"length-aware output write");
    buf_free(&b);g_cars=NULL;g_cars_room=0;return ok;
}

static int exporter(const char *gdb, const char *scene, const char *aidb) {
    Buf b = {0};
    char want_scene[640], want_aidb[640];
    int ok;
    test_gdb = gdb;
    snprintf(want_scene, sizeof(want_scene), "\r\nScene=%s\r\n", scene);
    snprintf(want_aidb, sizeof(want_aidb), "\r\nAIDB=%s\r\n", aidb);
    gtr2_ini(&b, NULL, 0);
    ok = expect(b.p && contains_bytes(&b, want_scene) && contains_bytes(&b, want_aidb),
                "actual exporter Scene and AIDB paths");
    buf_free(&b);
    return ok;
}

int main(int argc, char **argv) {
    int ok = 1;
    char out[64];
    char tiny[5] = {'X', 'X', 'X', 'X', 'X'};
    if (argc == 2 && strcmp(argv[1], "--dump") == 0) return header_and_slot(1) ? 0 : 1;
    if (argc == 2 && strcmp(argv[1], "zero-null") == 0) {
        ini_game_path("GameData/a.gdb", NULL, 0, ".TRK");
        return 0;
    }
    ok &= header_and_slot(0);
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
