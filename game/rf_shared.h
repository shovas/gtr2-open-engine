/* rf_shared.h — the rFactor-compatible shared-memory layout: the common telemetry schema.
 *
 * WHICH LAYOUT: the one the plugin SHIPPED WITH GTR2 actually produces — dallongo/
 * rFactorSharedMemoryMap **v2.0.0.0**, built 2016-05-12 (the DLL's PE TimeDateStamp; commit
 * 93f68e2, one day after the v2.0.0.0 release). That is the contract every reader of this
 * install's map (e.g. gtr2-agent-tools' telemetry tooling) sees, so it is what game/rfmap.c
 * must emit for the port to interop. It DIFFERS from the repo's current master (whose
 * rfSharedStruct.hpp evolved later): no leading version[8] (added 2016-07-25), an extra
 * vehicleName[64] before trackName, plrFileName[64] after playerName, 128 vehicles (not 64),
 * and each vehicle carries the full derivative set (localVel/localAccel/oriX..localRotAccel).
 *
 * Provenance: layout FACTS taken from the published interface of dallongo/rFactorSharedMemoryMap
 * (GPL-2.0) — the project whose plugin GTR2 ships as Plugins/rFactorSharedMemoryMap.dll (PDB
 * path + exports GetPluginName/GetPluginObjectCount/GetPluginObjectInfo/GetPluginVersion).
 * This is our own definition written from those facts; no code was copied. The byte layout IS
 * the interoperability contract: game/rfmap.c writes it, tools/telemread.c reads it, and the
 * original GTR2's plugin produces the same bytes — one reader, both engines.
 * Rationale and coverage: knowledge/topics/gtr2-shared-telemetry.md.
 *
 * World frame: left-handed, +y up. Local car frame: +x out the left, +y out the roof, +z out
 * the back. Rotations: +x pitch up, +y yaw right, +z roll right.
 */
#pragma once

#include <stdint.h>

#define RF_SHARED_MEMORY_NAME     "$rFactorShared$"
#define RF_SHARED_MEMORY_VERSION  "2.0.0.0"   /* the shipped plugin's build era (no version field in the map) */
#define RF_SHARED_MEMORY_MAX_VSI  128         /* the v2 layout's vehicle array cap */

#pragma pack(push, 1)   /* the shipped plugin's layout is byte-packed — padding breaks interop */
typedef struct rfVec3 { float x, y, z; } rfVec3;

typedef struct rfWheel {
    float rotation;               /* rad/s */
    float suspensionDeflection;   /* m, compression from static */
    float rideHeight;             /* m */
    float tireLoad;               /* N */
    float lateralForce;           /* N, positive to the car's left */
    float gripFract;              /* contact patch sliding fraction */
    float brakeTemp;              /* C */
    float pressure;               /* kPa */
    float temperature[3];         /* C, left/centre/right tread zones */
    float wear;                   /* 0..1 */
    char  terrainName[16];        /* TDF material prefixes */
    unsigned char surfaceType;    /* 0 dry, 1 wet, 2 grass, 3 dirt, 4 gravel, 5 kerb */
    unsigned char flat, detached;
} rfWheel;

typedef struct rfVehicleInfo {
    char driverName[32];
    char vehicleName[64];         /* v2 only (master dropped it) */
    short totalLaps;
    signed char sector;           /* spec: 0 sector3, 1 sector1, 2 sector2 */
    signed char finishStatus;     /* 0 none, 1 finished, 2 dnf, 3 dq */
    float lapDist, pathLateral, trackEdge;
    float bestSector1, bestSector2, bestLapTime;
    float lastSector1, lastSector2, lastLapTime;
    float curSector1, curSector2;
    short numPitstops, numPenalties;
    unsigned char isPlayer;
    signed char control;          /* -1 nobody, 0 player, 1 ai, 2 remote */
    unsigned char inPits, place;
    char vehicleClass[32];
    float timeBehindNext;
    int32_t lapsBehindNext;
    float timeBehindLeader;
    int32_t lapsBehindLeader;
    float lapStartET;
    rfVec3 pos;
    rfVec3 localVel, localAccel;  /* v2: the full derivative set per vehicle */
    rfVec3 oriX, oriY, oriZ, localRot, localRotAccel;
    float speed;
} rfVehicleInfo;

typedef struct rfShared {
    float deltaTime;              /* s since the last scoring update */
    int32_t lapNumber;
    float lapStartET;
    char vehicleName[64];         /* v2 only — the "etyCar" misread that gave the drift away */
    char trackName[64];
    rfVec3 pos, localVel, localAccel;
    rfVec3 oriX, oriY, oriZ, localRot, localRotAccel;
    float speed;                  /* m/s */
    int32_t gear;                    /* -1 reverse, 0 neutral, 1+ forward */
    float engineRPM, engineWaterTemp, engineOilTemp, clutchRPM;
    float unfilteredThrottle, unfilteredBrake, unfilteredSteering, unfilteredClutch;
    float steeringArmForce;
    float fuel;                   /* litres */
    float engineMaxRPM;
    unsigned char scheduledStops;
    unsigned char overheating, detached;
    unsigned char dentSeverity[8];
    float lastImpactET, lastImpactMagnitude;
    rfVec3 lastImpactPos;
    rfWheel wheel[4];             /* FL, FR, RL, RR */
    int32_t session;                 /* the exe's numbering: 0 test day, 1-4 practice, 5 qualifying, 6 warm-up, 7 race */
    float currentET, endET, maxLaps, lapDist;
    int32_t numVehicles;
    unsigned char gamePhase;      /* 0 garage .. 4 countdown, 5 greenFlag, 8 sessionOver */
    signed char yellowFlagState;
    signed char sectorFlag[3];
    unsigned char startLight, numRedLights;
    unsigned char inRealtime;
    char playerName[32];
    char plrFileName[64];         /* v2 only (master dropped it) */
    float ambientTemp, trackTemp; /* C */
    rfVec3 wind;
    rfVehicleInfo vehicle[RF_SHARED_MEMORY_MAX_VSI];
} rfShared;
#pragma pack(pop)

/* The packed layout must match the shipped plugin byte-for-byte; any drift breaks interop
 * (sizes computed field-by-field: pack(1), Win32 long = 4 B). */
_Static_assert(sizeof(rfVec3) == 12, "rfVec3");
_Static_assert(sizeof(rfWheel) == 67, "rfWheel");
_Static_assert(sizeof(rfVehicleInfo) == 304, "rfVehicleInfo");
_Static_assert(sizeof(rfShared) == 39647, "rfShared");
