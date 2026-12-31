/* telemread.c — Open-GTR2 telemetry PoC reader (AR5/AP2, 2026-12-16).
 *
 * Reads the rFactor-compatible shared memory map that GTR2's shipped plugin
 * (Plugins/rFactorSharedMemoryMap.dll) creates — and that our port can emit with the
 * same layout (game/rfmap.c) — and writes CSV rows. One reader, both engines: the
 * common structured schema the differential harness needs (no more speedo screenshots).
 *
 * Layout provenance: the memory-map SPECIFICATION (mapping name "$rFactorShared$",
 * packed field order/types, version "3.0.0.0", 64-vehicle cap) is taken as FACTS from the
 * published interface of dallongo/rFactorSharedMemoryMap (GPL-2.0, the project GTR2 ships);
 * this file is our own implementation written from those facts — no code was copied.
 * Recorded in knowledge/topics/gtr2-shared-telemetry.md.
 *
 * Build (win64, runs under Wine next to either engine):
 *   python3 -m ziglang cc -target x86_64-windows-gnu -O2 -o build/telemread.exe tools/telemread.c
 * Run:
 *   wine build/telemread.exe out.csv [--vehicles] [--pit-state] [--seconds N] [--hz F]
 * Waits up to 150 s for the map and a non-empty session track name.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <math.h>
#ifndef TELEMREAD_PIT_STATE_TEST
#include <windows.h>
#endif

/* The schema itself lives with the engine that must emit it: one definition, both sides. */
#include "../game/rf_shared.h"

#define RF_MAP_NAME_LOCAL "Local\\" RF_SHARED_MEMORY_NAME

#ifndef TELEMREAD_PIT_STATE_TEST
static void die(const char *m) { fprintf(stderr, "telemread: %s (err=%lu)\n", m, GetLastError()); exit(1); }
#endif

/* Return 1 only for exactly one active player slot; never turn an absent or
 * ambiguous player into a false inPits=0. Other return values distinguish
 * missing (0), duplicate (2), malformed numVehicles (-1), and malformed
 * inPits byte (-2). */
static int unique_player_pit_state(const rfShared *s, int *pit_state, int *player_index, int *match_count) {
    if (match_count) *match_count = -1;
    if (s->numVehicles < 0 || s->numVehicles > RF_SHARED_MEMORY_MAX_VSI) return -1;
    int matches = 0;
    int selected = -1;
    for (int i = 0; i < s->numVehicles; i++) {
        const rfVehicleInfo *v = &s->vehicle[i];
        if (v->isPlayer == 1 && v->control == 0) {
            matches++;
            selected = i;
        }
    }
    if (match_count) *match_count = matches;
    if (!matches) return 0;
    if (matches != 1) return 2;
    if (s->vehicle[selected].inPits > 1) return -2;
    *pit_state = (int)s->vehicle[selected].inPits;
    *player_index = selected;
    return 1;
}

static const char *pit_state_error(int status) {
    if (status == 0) return "no player slot matches isPlayer=1 and control=0";
    if (status == 2) return "multiple player slots match isPlayer=1 and control=0";
    if (status == -1) return "numVehicles is outside the declared map bounds";
    if (status == -2) return "unique player inPits byte is not boolean";
    return "unknown player-slot error";
}

static void write_csv_header(FILE *f, int include_pit_state) {
    fprintf(f, "et,session,lap,lapDist,track,x,y,z,speed,gear,rpm,thr,brk,steer,clutch,"
               "ax,ay,az,fuel,phase,w_fl,w_fr,w_rl,w_rr,"
               "grip_fl,grip_fr,grip_rl,grip_rr,surf_fl,surf_fr,surf_rl,surf_rr,"
               "sus_fl,sus_fr,sus_rl,sus_rr,wear_fl,wear_fr,wear_rl,wear_rr,"
               "tfl_c,tfr_c,trl_c,trr_c,bt_fl,bt_fr,bt_rl,bt_rr,nveh,ambient,tracktemp,"
               "yaw_deg,slip_deg,"
               "latf_fl,latf_fr,latf_rl,latf_rr,load_fl,load_fr,load_rl,load_rr");
    if (include_pit_state) fputs(",inPits", f);
    fputc('\n', f);
}

/* Return 0 on success, otherwise the unique-player selection status above. */
static int write_csv_row(FILE *f, const rfShared *snap, int include_pit_state) {
    int pit_state = 0, player_index = -1;
    if (include_pit_state) {
        int matches = -1;
        int status = unique_player_pit_state(snap, &pit_state, &player_index, &matches);
        if (status != 1) return status;
    }
    const rfWheel *w = snap->wheel;
    fprintf(f,
        "%.3f,%d,%d,%.2f,\"%.64s\",%.2f,%.2f,%.2f,%.2f,%d,%.0f,%.3f,%.3f,%.3f,%.3f,"
        "%.2f,%.2f,%.2f,%.3f,%u,"
        "%.1f,%.1f,%.1f,%.1f,%.2f,%.2f,%.2f,%.2f,%.1f,%.1f,%.1f,%.1f,"
        "%.4f,%.4f,%.4f,%.4f,%.3f,%.3f,%.3f,%.3f,%.1f,%.1f,%.1f,%.1f,"
        "%.1f,%.1f,%.1f,%.1f,%d,%.1f,%.1f,"
        "%.2f,%.2f,"
        "%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f,%.1f",
        snap->currentET, (int)snap->session, (int)snap->lapNumber, snap->lapDist, snap->trackName,
        snap->pos.x, snap->pos.y, snap->pos.z, snap->speed, (int)snap->gear, snap->engineRPM,
        snap->unfilteredThrottle, snap->unfilteredBrake, snap->unfilteredSteering,
        snap->unfilteredClutch, snap->localAccel.x, snap->localAccel.y, snap->localAccel.z,
        snap->fuel, snap->gamePhase,
        w[0].rotation, w[1].rotation, w[2].rotation, w[3].rotation,
        w[0].gripFract, w[1].gripFract, w[2].gripFract, w[3].gripFract,
        (double)w[0].surfaceType, (double)w[1].surfaceType,
        (double)w[2].surfaceType, (double)w[3].surfaceType,
        w[0].suspensionDeflection, w[1].suspensionDeflection,
        w[2].suspensionDeflection, w[3].suspensionDeflection,
        w[0].wear, w[1].wear, w[2].wear, w[3].wear,
        w[0].temperature[1], w[1].temperature[1], w[2].temperature[1], w[3].temperature[1],
        w[0].brakeTemp, w[1].brakeTemp, w[2].brakeTemp, w[3].brakeTemp,
        snap->numVehicles, snap->ambientTemp, snap->trackTemp,
        atan2f(-snap->oriZ.x, -snap->oriZ.z) * 57.2957795f,
        atan2f(snap->localVel.x, -snap->localVel.z) * 57.2957795f,
        w[0].lateralForce, w[1].lateralForce, w[2].lateralForce, w[3].lateralForce,
        w[0].tireLoad, w[1].tireLoad, w[2].tireLoad, w[3].tireLoad);
    if (include_pit_state) fprintf(f, ",%d", pit_state);
    fputc('\n', f);
    return 0;
}

static void parse_output_flags(int *argc, char **argv, int *show_vehicles, int *show_pit_state) {
    for (int i = 1; i < *argc; i++) {
        int *enabled = NULL;
        if (!strcmp(argv[i], "--vehicles")) enabled = show_vehicles;
        else if (!strcmp(argv[i], "--pit-state")) enabled = show_pit_state;
        if (!enabled) continue;
        *enabled = 1;
        for (int j = i; j + 1 < *argc; j++) argv[j] = argv[j + 1];
        (*argc)--;
        i--;
    }
}

#ifndef TELEMREAD_PIT_STATE_TEST
int main(int argc, char **argv) {
    double seconds = 60.0, hz = 20.0;
    int show_veh = 0, show_pit_state = 0;
    /* --vehicles is a flag, not a pair: pull it out before the value-pair scan */
    parse_output_flags(&argc, argv, &show_veh, &show_pit_state);
    const char *out = argc > 1 ? argv[1] : "telem.csv";
    for (int i = 2; i + 1 < argc; i += 2) {
        if (!strcmp(argv[i], "--seconds")) seconds = atof(argv[i + 1]);
        else if (!strcmp(argv[i], "--hz")) hz = atof(argv[i + 1]);
    }
    /* wait for the map AND for the plugin to fill it: Startup() creates the block at game
     * startup, UpdateTelemetry fills it only once a session runs — a capture begun at map
     * existence reads all zeros (caught on the first attempt: the reader finished before the
     * nav reached the session). */
    HANDLE h = NULL;
    rfShared *s = NULL;
    for (int w = 0; w < 750; w++) {                  /* up to 150 s (nav to a session takes ~90 s) */
        if (!h) {
            h = OpenFileMappingA(FILE_MAP_READ, FALSE, RF_MAP_NAME_LOCAL);
            if (!h) h = OpenFileMappingA(FILE_MAP_READ, FALSE, RF_SHARED_MEMORY_NAME);
        }
        if (h && !s) s = (rfShared *)MapViewOfFile(h, FILE_MAP_READ, 0, 0, sizeof(rfShared));
        if (s && s->trackName[0]) break;   /* v2 has no version field; trackName fills with the session */
        Sleep(200);
    }
    if (!h) die("no $rFactorShared$ map (plugin not loaded?)");
    if (!s) die("MapViewOfFile");
    Sleep(500);   /* let the first full update land */
    if (show_pit_state) {
        rfShared initial = *s;
        int pit_state = 0, player_index = -1, matches = -1;
        int status = unique_player_pit_state(&initial, &pit_state, &player_index, &matches);
        if (status != 1) {
            fprintf(stderr, "telemread: --pit-state rejected: %s (matches=%d numVehicles=%d); no CSV opened\n", pit_state_error(status), matches, (int)initial.numVehicles);
            UnmapViewOfFile(s); CloseHandle(h); return 2;
        }
        fprintf(stderr, "telemread: --pit-state selected player slot=%d initial inPits=%d\n", player_index, pit_state);
    }
    /* round-trip layout assertion (layout review): the compiled offsets must be the spec's */
    fprintf(stderr, "telemread: layout sizeof=%u veh_size=%u track@%u speed@%u gear@%u vehicle@%u (spec 39647/304/76/236/240/735)\n",
        (unsigned)sizeof(rfShared), (unsigned)sizeof(rfVehicleInfo),
        (unsigned)offsetof(rfShared, trackName), (unsigned)offsetof(rfShared, speed),
        (unsigned)offsetof(rfShared, gear), (unsigned)offsetof(rfShared, vehicle));
    fprintf(stderr, "telemread: mapped+filled, track=%.64s vehicle=%.64s\n", s->trackName, s->vehicleName);
    /* --vehicles: the per-vehicle identity entries — the authoritative car identification
     * (Telemetry identity note: the top-level vehicleName alone is not enough; the player's car is the
     * entry with control==0 / isPlayer, plus the top-level plrFileName). */
    if (show_veh) {
        long n = s->numVehicles;
        if (n < 0 || n > RF_SHARED_MEMORY_MAX_VSI) n = RF_SHARED_MEMORY_MAX_VSI;
        fprintf(stderr, "telemread: plrFileName=%.64s numVehicles=%d\n", s->plrFileName, (int)s->numVehicles);
        for (long i = 0; i < n; i++) {
            rfVehicleInfo *v = &s->vehicle[i];
            fprintf(stderr,
                "telemread: veh[%ld] control=%d isPlayer=%d place=%u laps=%d driver='%.32s' vehicle='%.64s' class='%.32s'\n",
                i, (int)v->control, (int)v->isPlayer, (unsigned)v->place, (int)v->totalLaps,
                v->driverName, v->vehicleName, v->vehicleClass);
        }
    }
    /* --hex N: dump the first N raw bytes (layout forensics when the struct drifts) */
    for (int i = 2; i + 1 < argc; i += 2) {
        if (!strcmp(argv[i], "--hex")) {
            int n = atoi(argv[i + 1]);
            unsigned char *b = (unsigned char *)s;
            for (int k = 0; k < n; k++) {
                fprintf(stderr, "%02x%s", b[k], ((k + 1) % 32) ? " " : "\n");
            }
            fprintf(stderr, "\n");
        }
    }

    FILE *f = fopen(out, "w");
    if (!f) { fprintf(stderr, "telemread: cannot write %s\n", out); return 1; }
    write_csv_header(f, show_pit_state);
    double period = 1000.0 / hz;
    DWORD t0 = GetTickCount();
    while ((double)(GetTickCount() - t0) / 1000.0 < seconds) {
        rfShared snap = *s;      /* one read per row (the engine writes concurrently) */
        int row_status = write_csv_row(f, &snap, show_pit_state);
        if (row_status != 0) {
            int matches = -1, state = 0, player_index = -1;
            (void)unique_player_pit_state(&snap, &state, &player_index, &matches);
            fprintf(stderr, "telemread: --pit-state rejected at sample: %s (matches=%d numVehicles=%d); CSV is incomplete\n", pit_state_error(row_status), matches, (int)snap.numVehicles);
            fclose(f); UnmapViewOfFile(s); CloseHandle(h); return 2;
        }
        fflush(f);
        Sleep((DWORD)period);
    }
    fclose(f);
    UnmapViewOfFile(s);
    CloseHandle(h);
    fprintf(stderr, "telemread: wrote %s\n", out);
    return 0;
}
#endif
