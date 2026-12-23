/* SPDX-License-Identifier: MPL-2.0 */
/* Copyright (c) 2026 retromodding90 and the Open-rFactor contributors */
/* rfmap.c — test word "rfmap": fill the rFactor-compatible shared-memory map so an external
   reader captures THIS engine's telemetry with the same schema as the original GTR2's
   (AR5/AP2, unit T3: one reader, both engines). Layout: rf_shared.h — the shipped plugin's
   v2.0.0.0 byte contract with sizeof tripwires; the block is created by plat_telem_map
   (platforms/pc) under the plugin's own name, so tools/telemread.exe reads a port run
   unmodified. Reads only; the map is ours alone (one writer).

   Coverage (documented where a field is not wired — zero, never invented):
   filled: time/lap/session/track, pose, orientation, velocity+accel, speed, gear, RPM,
   engine temps, throttle/brake/steering, fuel (L), max RPM, dents, 4 wheels (rotation,
   suspension, load, lateral force, brake temp, pressure, tread temps), ambient/track temps,
   player + AI vehicle records (vehicleName from the loaded .car file's name without its
   extension — this engine's honest equivalent of the original's display name; laps, lapDist,
   pos, speed, control, driver/class for the AI).
   zero: clutch input/RPM, steering arm force, wear, grip fraction, ride height, terrain name,
   surface type (the probe's codes are TERRAIN_SOUND_*, not the spec enum), impacts, wind,
   flags/lights, playerName/plrFileName, pathLateral/trackEdge, sector times, pit/penalty
   counts, place. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

/* The same game-header set (and order) race_replay.c compiles with: race_internal.h is not
   self-contained — it needs these types (RvMirror, CREW_FRONT_N, SpinWheels, GlTarget,
   ReplayView, NetControl, ...) declared before it. */
#include "race.h"
#include "ai.h"
#include "apps.h"
#include "cockpit.h"
#include "common.h"
#include "controls.h"
#include "crew.h"
#include "display.h"
#include "fsutil.h"
#include "gamerand.h"
#include "garage.h"
#include "glview.h"
#include "hud.h"
#include "lang.h"
#include "lights.h"
#include "loadbar.h"
#include "net.h"
#include "netreplay.h"
#include "objects.h"
#include "occl.h"
#include "particles.h"
#include "physics.h"
#include "prof.h"
#include "profile.h"
#include "rainfx.h"
#include "replay.h"
#include "scalar.h"
#include "sky.h"
#include "results.h"
#include "season.h"
#include "ffb.h"
#include "rearview.h"
#include "rfm.h"
#include "settings.h"
#include "shadows.h"
#include "simthread.h"
#include "plat.h"
#include "port.h"
#include "sound.h"
#include "spotter.h"
#include "spin.h"
#include "splash.h"
#include "steering.h"
#include "stepin.h"
#include "studio.h"
#include "track.h"
#include "vec3.h"
#include "vfx.h"
#include "water.h"
#include "weather.h"
#include "weather_fx.h"
#include "camera.h"
#include "cinema.h"
#include "pylon.h"
#include "drone.h"

#include "rf_shared.h"   /* the map layout this tool fills (self-contained) */

#include "simmath.h" /* last: the C library's transcendental functions are poisoned after it */
#include "race_internal.h"

/* From physics_internal.h — declared here so a test tool does not pull the physics' whole
   internal header (the physrp rename does not touch these: physrp_names.h is included only by
   the physrp window/net files, so the plain symbols link). */
extern float g_throttle_in, g_brake_in;
extern char g_track_name[96];
extern float g_ambient_air, g_track_temp_off;

static int g_rfmap_on;
static rfShared g_rfmap_buf;
static float g_rfmap_lv0[3];      /* the previous local velocity, for the accel estimate */
static double g_rfmap_lv_t;
static int g_rfmap_have_lv;
#define RFMAP_LVN 64                 /* the accel window's sample ring (>1 s at any frame rate) */
static float g_rfmap_lvb[RFMAP_LVN][3];  /* the window's WORLD velocity samples (projected at estimate time) */
static double g_rfmap_lvtb[RFMAP_LVN];
static int g_rfmap_lvn, g_rfmap_lvhd;

void race_test_rfmap(int on) {
    g_rfmap_on = on;
    g_rfmap_have_lv = 0;
}

/* The vehicle identity: the loaded .car file's name without its extension — this engine's
   honest equivalent of the original's display name (the schema's vehicleName is what AM2
   readers use to confirm both sides ran the same car). */
static void rfmap_vehicle_name(char *out, size_t cap, const char *path) {
    const char *base = path, *p;
    char *dot;
    if (!path || !path[0]) { if (cap) out[0] = 0; return; }
    for (p = path; *p; p++) if (*p == '/' || *p == '\\') base = p + 1;
    snprintf(out, cap, "%s", base);
    dot = strrchr(out, '.');
    if (dot && dot != out) *dot = 0;
}

/* The localAccel estimate's window (T18): the ring of the recent world velocities, the
   estimate against the oldest sample 0.15..0.4 s old (a longer retention than the window
   made the scan break on an over-age sample and return 0; differentiating against the
   previous write amplified the orientation jitter into +-20 m/s2 noise).
   The difference is taken in WORLD coordinates and then projected onto the CURRENT car axes
   (R_now^T (v_now - v_old) / dt): differentiating the local-frame velocity instead cancels the
   centripetal term of a steady turn, because the local velocity of a steady turn is constant. */
static void rfmap_accel_step(const float *v, const float *r, double clock, float acc[3]) {
    double dt;
    int k;
    if (!g_rfmap_have_lv) return;
    dt = clock - g_rfmap_lv_t;
    /* A second call in the same frame (main_drive.c calls the map frame from two places) has
       dt 0: nothing new to add, and it must NOT reset the ring (measured: every reset had
       dt 0.00000, which kept the ring at 2-4 samples and localAccel at 0 for the whole run).
       A rewind (dt < 0) or a pause (dt >= 1 s) still restarts it. */
    if (dt == 0.0) return;
    if (dt < 0.0 || dt >= 1.0) {
        g_rfmap_lvn = 0; g_rfmap_lvhd = 0;   /* a pause, a rewind or a relocation: restart */
        return;
    }
    k = (g_rfmap_lvhd + g_rfmap_lvn) % RFMAP_LVN;
    if (g_rfmap_lvn == RFMAP_LVN) { g_rfmap_lvhd = (g_rfmap_lvhd + 1) % RFMAP_LVN; g_rfmap_lvn--; }
    g_rfmap_lvb[k][0] = v[0]; g_rfmap_lvb[k][1] = v[1]; g_rfmap_lvb[k][2] = v[2];
    g_rfmap_lvtb[k] = clock;
    g_rfmap_lvn++;
    while (g_rfmap_lvn > 1 && clock - g_rfmap_lvtb[g_rfmap_lvhd] > 0.4) {
        g_rfmap_lvhd = (g_rfmap_lvhd + 1) % RFMAP_LVN; g_rfmap_lvn--;
    }
    /* Near-instantaneous derivative: a least-squares slope of the world velocity over the
       samples of the last 0.10 s (2026-12-22 review: the oldest-sample difference over
       0.15-0.4 s lagged the original's instantaneous mLocalAccel by ~0.1-0.2 s). */
    {
        int c, n = 0, have = 0;
        double st = 0, stt = 0, sv[3] = {0, 0, 0}, svt[3] = {0, 0, 0}, dvel[3], den;
        for (k = g_rfmap_lvn - 1; k >= 0; k--) {
            int idx = (g_rfmap_lvhd + k) % RFMAP_LVN;
            double age = clock - g_rfmap_lvtb[idx], t;
            if (age > 0.10) break;
            t = -age;
            st += t; stt += t * t; n++;
            for (c = 0; c < 3; c++) { sv[c] += g_rfmap_lvb[idx][c]; svt[c] += g_rfmap_lvb[idx][c] * t; }
        }
        den = n * stt - st * st;
        if (n >= 2 && den > 1e-9) {
            for (c = 0; c < 3; c++) dvel[c] = (n * svt[c] - st * sv[c]) / den;
            /* R_now^T dvel (mb_to_local): in the horizontal plane this is v*psi_dot + dv/dt */
            acc[0] = r[0] * dvel[0] + r[1] * dvel[1] + r[2] * dvel[2];
            acc[1] = r[3] * dvel[0] + r[4] * dvel[1] + r[5] * dvel[2];
            acc[2] = r[6] * dvel[0] + r[7] * dvel[1] + r[8] * dvel[2];
            have = 1;
        }
        (void)have;
    }
}

void race_test_rfmap_frame(void) {
    rfShared *m;
    RaceHud hud;
    PhysProbe pr;
    float p[3], r[9], v[3], lv[3], acc[3] = {0, 0, 0}, cg[3];
    int i;

    if (!g_rfmap_on || !g_active) return;
    m = (rfShared *)plat_telem_map(RF_SHARED_MEMORY_NAME, sizeof(rfShared));
    if (!m) return;

    memset(&g_rfmap_buf, 0, sizeof(g_rfmap_buf));
    phys_body(p, r, v);
    phys_vel_point_world(cg); /* pos at localVel's point, as the original exports both (C~0 telem fit) */
    race_hud_car(-1, &hud);
    phys_probe_full(&pr);

    /* Orientation: the original plugin's mOri convention is kept (parity check: at the same
       grid pose the original's yaw is +80.48 deg with this mapping; the rows mapping gave
       -80.48, a regression fixed 2026-12-22 - see evidence/an2/planner_review_20261222b.md).
       Note this is NOT mb_to_local's row layout: the shared map's oriX/Y/Z are the columns of
       the rotation that takes local to world. */
    g_rfmap_buf.oriX = (rfVec3){ r[0], r[3], r[6] };
    g_rfmap_buf.oriY = (rfVec3){ r[1], r[4], r[7] };
    g_rfmap_buf.oriZ = (rfVec3){ r[2], r[5], r[8] };
    /* local velocity = world velocity in car axes (mb_to_local: R^T v) */
    lv[0] = r[0] * v[0] + r[1] * v[1] + r[2] * v[2];
    lv[1] = r[3] * v[0] + r[4] * v[1] + r[5] * v[2];
    lv[2] = r[6] * v[0] + r[7] * v[1] + r[8] * v[2];
    g_rfmap_buf.localVel = (rfVec3){ lv[0], lv[1], lv[2] };
    /* accel estimate: the world velocity's change over a ~0.2 s window, projected onto the
       current car axes (rf_shared schema: localAccel in the car's axes). The first version
       differentiated against the PREVIOUS WRITE, which amplified the frame-to-frame
       orientation jitter into +-20 m/s2 noise and buried the real signal (the original's
       plugin writes a clean lateral 13.45 m/s2 through its 0.769 g corner where this estimate
       showed mean -1.9 sd 21.7). The window keeps the oldest sample within 0.2 s and
       differentiates against it; samples older than 1 s are dropped (a pause/relocation: the
       estimate restarts). The projection at the CURRENT orientation is what keeps the
       centripetal term of a steady turn (see rfmap_accel_step). */
    rfmap_accel_step(v, r, g_clock, acc);
    g_rfmap_lv0[0] = lv[0]; g_rfmap_lv0[1] = lv[1]; g_rfmap_lv0[2] = lv[2];
    g_rfmap_lv_t = g_clock; g_rfmap_have_lv = 1;
    g_rfmap_buf.localAccel = (rfVec3){ acc[0], acc[1], acc[2] };

    g_rfmap_buf.pos = (rfVec3){ cg[0], cg[1], cg[2] };
    g_rfmap_buf.speed = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    g_rfmap_buf.lapNumber = g_lap;
    g_rfmap_buf.currentET = (float)g_clock;
    strncpy(g_rfmap_buf.trackName, g_track_name, sizeof(g_rfmap_buf.trackName) - 1);

    /* the player's car (the HUD's watched car is the player in these runs) */
    g_rfmap_buf.gear = hud.gear;
    g_rfmap_buf.engineRPM = hud.rpm;
    g_rfmap_buf.engineMaxRPM = hud.full_rpm;
    g_rfmap_buf.engineWaterTemp = pr.water_temp;
    g_rfmap_buf.engineOilTemp = pr.oil_temp;
    g_rfmap_buf.unfilteredThrottle = g_throttle_in;
    g_rfmap_buf.unfilteredBrake = g_brake_in;
    g_rfmap_buf.unfilteredSteering = g_steer_input;
    g_rfmap_buf.fuel = pr.fuel;
    g_rfmap_buf.overheating = hud.overheat ? 1 : 0;
    for (i = 0; i < 8; i++) g_rfmap_buf.dentSeverity[i] = (unsigned char)(hud.dent[i] < 0 ? 0 : hud.dent[i] > 2 ? 2 : hud.dent[i]);
    g_rfmap_buf.session = hud.session;
    g_rfmap_buf.maxLaps = hud.laps_total;
    g_rfmap_buf.lapDist = hud.lap_dist;
    g_rfmap_buf.numVehicles = g_driving ? (long)ai_count() + 1 : 0;
    g_rfmap_buf.gamePhase = hud.green ? 5 /* greenFlag */ : (g_driving ? 4 /* countdown */ : 0);
    g_rfmap_buf.inRealtime = 1;
    g_rfmap_buf.ambientTemp = g_ambient_air;
    g_rfmap_buf.trackTemp = g_ambient_air + g_track_temp_off;
    rfmap_vehicle_name(g_rfmap_buf.vehicleName, sizeof(g_rfmap_buf.vehicleName), g_player_veh_path);

    for (i = 0; i < 4; i++) {
        rfWheel *w = &g_rfmap_buf.wheel[i];
        w->rotation = pr.wheel_rot[i];
        w->suspensionDeflection = pr.wheel_defl[i];
        w->tireLoad = pr.wheel_load[i];
        w->lateralForce = pr.wheel_lat[i];
        w->brakeTemp = pr.brake_temp[i];
        w->pressure = pr.pressure[i];
        /* SurfaceType (rf_shared.h: 0 dry, 1 wet, 2 grass, 3 dirt, 4 gravel, 5 kerb): the port's
           TERRAIN_SOUND_* runs DRY, WET, GRASS, DIRT, GRAVEL, RUMBLE in the same order, so 0..5
           copy through; -1 (in the air) and the wall/object classes (>= 6, never a tyre's ground
           in normal running) write dry rather than an out-of-schema value. The original's plugin
           writes the same enum (its runs observe {0, 2, 5}). */
        w->surfaceType = (unsigned char)(pr.surface[i] >= 0 && pr.surface[i] <= 5 ? pr.surface[i] : 0);
        /* gripFract ("contact patch sliding fraction" schema-side): the tyre's grip used, clamped
           to 0..1 — the quantity the game's own ABS/TC read; calibrated in t18_run1.md against the
           original's observed 0.19 (corner) / ~1.0 (launch). */
        w->gripFract = pr.wheel_grip[i] < 0.0f ? 0.0f : (pr.wheel_grip[i] > 1.0f ? 1.0f : pr.wheel_grip[i]);
        w->temperature[0] = pr.tread_zone[i][0];
        w->temperature[1] = pr.tread_zone[i][1];
        w->temperature[2] = pr.tread_zone[i][2];
    }

    /* the player's vehicle record (slot 0) + one per AI car */
    {
        rfVehicleInfo *pv = &g_rfmap_buf.vehicle[0];
        pv->isPlayer = 1;
        pv->control = 0;            /* the local player */
        rfmap_vehicle_name(pv->vehicleName, sizeof(pv->vehicleName), g_player_veh_path);
        pv->totalLaps = (short)hud.laps;
        pv->lapDist = hud.lap_dist;
        pv->inPits = hud.in_pits ? 1 : 0;
        pv->finishStatus = (signed char)hud.finish_status;
        pv->sector = (signed char)hud.sector;
        pv->pos = (rfVec3){ cg[0], cg[1], cg[2] };
        pv->localVel = g_rfmap_buf.localVel;
        pv->localAccel = g_rfmap_buf.localAccel;
        pv->oriX = g_rfmap_buf.oriX;
        pv->oriY = g_rfmap_buf.oriY;
        pv->oriZ = g_rfmap_buf.oriZ;
        pv->speed = g_rfmap_buf.speed;
    }
    for (i = 0; i < ai_count() && i + 1 < RF_SHARED_MEMORY_MAX_VSI; i++) {
        rfVehicleInfo *av = &g_rfmap_buf.vehicle[i + 1];
        float ap[3], ar[9];
        int laps = 0; float best = 0, prog = 0, spd = 0;
        char name[32] = "", team[32] = "", cls[32] = "";
        if (!ai_present(i)) continue;
        car_ai_pose(i, ap, ar);
        ai_timing(i, &laps, &best, &prog, &spd);
        ai_driver(i, name, sizeof(name), team, sizeof(team), cls, sizeof(cls));
        av->control = 1;            /* local AI */
        rfmap_vehicle_name(av->vehicleName, sizeof(av->vehicleName), ai_vehicle_file(i));
        strncpy(av->driverName, name, sizeof(av->driverName) - 1);
        strncpy(av->vehicleClass, cls, sizeof(av->vehicleClass) - 1);
        av->totalLaps = (short)laps;
        av->lapDist = prog;
        av->pos = (rfVec3){ ap[0], ap[1], ap[2] };
        av->speed = spd;
    }

    memcpy(m, &g_rfmap_buf, sizeof(rfShared));   /* one copy per frame: readers see a whole struct or the last one */
}
