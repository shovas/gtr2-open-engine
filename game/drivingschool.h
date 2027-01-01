/* SPDX-License-Identifier: MPL-2.0 */
/* Copyright (c) 2026 retromodding90 and the Open-GTR2 contributors */
/* Clean-room GTR2 Driving School plain-ASCII .dst / .ds lesson scanner, parser, description reader,
   and trajectory progress evaluator (Slice 1 — B8 / Row 13). */
#pragma once

#include <stddef.h>

enum {
    DS_MODE_NONE = 0,
    DS_MODE_OBSERVE = 1,
    DS_MODE_TRAIN = 2,
    DS_MODE_ATTEMPT = 3
};

#define DS_MAX_ENTRIES 256
#define DS_MAX_SAMPLES 4096

typedef struct DsSample {
    float pos[3];
    float perp[3];
    float ori[3];
    float time;
    float speed;
    float brake;
    float throttle;
    int gear;
} DsSample;

typedef struct DsEntry {
    char title[128];
    char category[96];
    char ds_path[256];
    char txt_path[256];
    char track[64];
    char car[128];
    char filter[32];
    int track_overflow, car_overflow; /* category defaults were clipped */
} DsEntry;

typedef struct DsLesson {
    char title[128];
    char track_name[64];
    char car_file[256];
    char setup_file[256];
    char vehicle_name[64];
    char team_name[64];
    int weather_mode;
    int ghostline;
    int disable_observe;
    int suggested_stats;
    float time_of_day;
    float start_speed;
    float goal_x_offset;
    float goal_y_offset;
    float ghost_rel_time;
    float line_time_tol;
    float max_ghost_impulse;
    float max_track_impulse;
    float weather_rain;
    float weather_wet;
    float weather_ambient;
    float tires_surface_temp;
    DsSample *samples;
    int sample_count;
} DsLesson;

typedef struct DsStatus {
    int mode;
    int active;
    int completed;
    int failed;
    int gold;
    int hit_failed;
    int nearest_idx;
    int cue_gear;
    float elapsed;
    float ghost_time;
    float ghost_delta;
    float lat_err;
    float dist_to_end;
    float last_impact;
    float cue_throttle;
    float cue_brake;
    float cue_speed;
    char verdict[96];
} DsStatus;

struct RaceInput;

int ds_scan(const char *game_root);
int ds_count(void);
int ds_categories(void);
const DsEntry *ds_entry(int index);
int ds_find_by_name(const char *query);
int ds_pick(void);
void ds_set_pick(int index);
int ds_describe(int index, char *out, size_t cap);
int ds_best_grade(int index); /* 0=none, 1=pass, 2=gold */
float ds_best_time(int index); /* 0 if unrecorded */
/* Category completion totals derived from canonical per-lesson best grades. */
void ds_category_totals(int index, int *passed, int *gold, int *total);
int ds_classify_attempt(float elapsed, float ref_time, float tol); /* 0=fail, 1=pass, 2=gold */

int ds_start(int index, int mode);
void ds_stop(void);
const DsLesson *ds_current(void);
const DsStatus *ds_status(void);
void ds_eval_step(float dt, const float pos[3], float speed);
void ds_frame_tick(void);
void ds_test_follow_mode(int mode);
void ds_test_follow_input(struct RaceInput *in);
