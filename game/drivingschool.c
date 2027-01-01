/* SPDX-License-Identifier: MPL-2.0 */
/* Copyright (c) 2026 retromodding90 and the Open-GTR2 contributors */
/* Clean-room GTR2 Driving School plain-ASCII .dst / .ds scanner, parser, and trajectory evaluator.
   Reads GameData/DrivingSchool category descriptors and filtered lesson files
   (metadata + instructor ghost trajectory Pos/Perp/Ori/Time/Gear/Speed/Pedals). */
#include "drivingschool.h"

#include "common.h"
#include "fsutil.h"
#include "glview.h"
#include "modfs.h"
#include "physics.h"
#include "plat.h"
#include "race.h"
#include "settings.h"
#include "stepin.h"

#include <ctype.h>
#include <stdarg.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

typedef struct DsCategory {
    char name[96];
    char track[64];
    char car[128];
    char filter[32];
    char txt_path[256];
    int track_overflow, car_overflow;
} DsCategory;

static DsEntry g_entries[DS_MAX_ENTRIES];
static int g_entry_count;
static int g_cat_count;
static int g_scanned;
/* Only failures before the first directory handle opens can be retried. */
static int g_scan_early_failed;
static unsigned g_scan_attempt_generation;
static int g_pick;
static DsLesson g_lesson;
static DsStatus g_status;
static int g_pose_started;
static int g_test_follow_mode;
static int g_clock_set;
static double g_last_clock;
static float g_next_log_t;
static float g_next_follow_log;
static float g_ds_prev_psi, g_ds_prev_time;
static int g_ds_have_prev;
static float g_ds_setup_lock, g_ds_setup_base, g_ds_setup_step;
static int g_ds_setup_setting, g_ds_setup_count;

static void ds_log(const char *fmt, ...) {
    char line[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    glview_log(line);
}

static char *trim_line(char *s) {
    char *c = strstr(s, "//");
    char *e;
    if (c) *c = 0;
    while (*s && isspace((unsigned char)*s)) s++;
    e = s + strlen(s);
    while (e > s && isspace((unsigned char)e[-1])) *--e = 0;
    return s;
}

static int split_kv(char *line, char **key, char **val) {
    char *eq = strchr(line, '=');
    char *ke;
    if (!eq) return 0;
    *eq = 0;
    ke = eq;
    while (ke > line && isspace((unsigned char)ke[-1])) *--ke = 0;
    eq++;
    while (*eq && isspace((unsigned char)*eq)) eq++;
    *key = line;
    *val = eq;
    return (*key)[0] != 0;
}

/* A complete basename stem, using path_stem's last-dot rule without clipping. */
static int ds_stem(const char *path, char *out, size_t cap) {
    const char *base = path_base(path), *dot = strrchr(base, '.');
    size_t n = dot && dot != base ? (size_t)(dot - base) : strlen(base);
    if (!cap || n >= cap) return 0;
    memcpy(out, base, n);
    out[n] = 0;
    return 1;
}

static int parse_dst(const char *path, DsCategory *out) {
    uint8_t *buf = 0;
    size_t sz = 0;
    char *p;
    int filter_too_long = 0;
    memset(out, 0, sizeof(*out));
    if (!ds_stem(path, out->name, sizeof(out->name))) return 0;
    if (!read_file(path, &buf, &sz) || !buf) return 0;
    p = (char *)buf;
    while (*p) {
        char *nl = strpbrk(p, "\r\n");
        char *k, *v, *line;
        if (nl) *nl++ = 0;
        line = trim_line(p);
        if (split_kv(line, &k, &v)) {
            if (strcasecmp(k, "Track") == 0) {
                out->track_overflow = strlen(v) >= sizeof(out->track);
                str_copy(out->track, sizeof(out->track), v);
            }
            else if (strcasecmp(k, "Car") == 0) {
                out->car_overflow = strlen(v) >= sizeof(out->car);
                str_copy(out->car, sizeof(out->car), v);
            }
            else if (strcasecmp(k, "Filter") == 0) {
                filter_too_long = strlen(v) >= sizeof(out->filter);
                str_copy(out->filter, sizeof(out->filter), v);
            }
        }
        if (!nl) break;
        p = nl;
    }
    free(buf);
    return !filter_too_long && out->filter[0] != 0;
}

static void add_entry_from_ds(const DsCategory *cat, const char *subdir, const char *fname) {
    DsEntry entry;
    char stem[96], txt_cand[256];
    int n;
    PlatStat st;
    if (g_entry_count >= DS_MAX_ENTRIES || !ds_stem(fname, stem, sizeof(stem))) return;
    memset(&entry, 0, sizeof(entry));
    n = snprintf(entry.title, sizeof(entry.title), "%s - %s", cat->name, stem);
    if (n < 0 || (size_t)n >= sizeof(entry.title)) return;
    n = snprintf(entry.ds_path, sizeof(entry.ds_path), "%s/%s", subdir, fname);
    if (n < 0 || (size_t)n >= sizeof(entry.ds_path)) return;
    str_copy(entry.category, sizeof(entry.category), cat->name);
    n = snprintf(txt_cand, sizeof(txt_cand), "%s/%s.txt", subdir, stem);
    if (n >= 0 && (size_t)n < sizeof(txt_cand) && plat_stat(txt_cand, &st) == 0 && !st.is_dir)
        str_copy(entry.txt_path, sizeof(entry.txt_path), txt_cand);
    else
        str_copy(entry.txt_path, sizeof(entry.txt_path), cat->txt_path);
    str_copy(entry.track, sizeof(entry.track), cat->track);
    str_copy(entry.car, sizeof(entry.car), cat->car);
    str_copy(entry.filter, sizeof(entry.filter), cat->filter);
    entry.track_overflow = cat->track_overflow;
    entry.car_overflow = cat->car_overflow;
    g_entries[g_entry_count++] = entry;
}

static void scan_subdir_for_cats(const char *subdir, const DsCategory *cats, int ncats) {
    int d = plat_dir_open(subdir);
    PlatDirEntry de;
    if (d < 0) return;
    while (plat_dir_read(d, &de) > 0) {
        int i;
        if (de.st.is_dir || !str_ends_ci(de.name, ".ds")) continue;
        for (i = 0; i < ncats; i++) {
            size_t flen = strlen(cats[i].filter);
            if (flen > 0 && strncasecmp(de.name, cats[i].filter, flen) == 0) {
                add_entry_from_ds(&cats[i], subdir, de.name);
                break;
            }
        }
    }
    plat_dir_close(d);
}

static int cmp_entry(const void *a, const void *b) {
    const DsEntry *ea = (const DsEntry *)a;
    const DsEntry *eb = (const DsEntry *)b;
    return strcasecmp(ea->title, eb->title);
}

int ds_scan(const char *game_root) {
    char ds_root[256];
    DsCategory cats[64];
    int d, ncats = 0;
    PlatDirEntry de;
    if (!game_root || !game_root[0]) return 0;
    if (g_scanned && (!g_scan_early_failed || g_scan_attempt_generation == modfs_generation())) return g_entry_count;
    g_scan_attempt_generation = modfs_generation();
    g_scanned = 1;
    g_scan_early_failed = 0;
    g_entry_count = 0;
    g_cat_count = 0;
    g_pick = 0;
    if (!resolve_from(game_root, "GameData/DrivingSchool", ds_root, sizeof(ds_root))) {
        g_scan_early_failed = 1;
        return 0;
    }
    d = plat_dir_open(ds_root);
    if (d < 0) {
        g_scan_early_failed = 1;
        return 0;
    }
    while (plat_dir_read(d, &de) > 0) {
        if (!de.st.is_dir && str_ends_ci(de.name, ".dst") && ncats < 64) {
            char p[256], stem[96];
            int n = snprintf(p, sizeof(p), "%s/%s", ds_root, de.name);
            if (n < 0 || (size_t)n >= sizeof(p) || !ds_stem(de.name, stem, sizeof(stem))) continue;
            if (parse_dst(p, &cats[ncats])) {
                n = snprintf(cats[ncats].txt_path, sizeof(cats[ncats].txt_path), "%s/%s.txt", ds_root, stem);
                if (n < 0 || (size_t)n >= sizeof(cats[ncats].txt_path)) cats[ncats].txt_path[0] = 0;
                ncats++;
            }
        }
    }
    plat_dir_close(d);
    g_cat_count = ncats;
    d = plat_dir_open(ds_root);
    if (d >= 0) {
        while (plat_dir_read(d, &de) > 0) {
            if (de.st.is_dir && de.name[0] != '.') {
                char sub[256];
                int n = snprintf(sub, sizeof(sub), "%s/%s", ds_root, de.name);
                if (n >= 0 && (size_t)n < sizeof(sub)) scan_subdir_for_cats(sub, cats, ncats);
            }
        }
        plat_dir_close(d);
    }
    if (g_entry_count > 1) qsort(g_entries, (size_t)g_entry_count, sizeof(g_entries[0]), cmp_entry);
    ds_log("ds: scanned %d categories, %d lessons under %s", g_cat_count, g_entry_count, ds_root);
    return g_entry_count;
}

int ds_count(void) { return g_entry_count; }
int ds_categories(void) { return g_cat_count; }
const DsEntry *ds_entry(int index) {
    return (index >= 0 && index < g_entry_count) ? &g_entries[index] : 0;
}
int ds_pick(void) { return g_pick; }
void ds_set_pick(int index) {
    if (index >= 0 && index < g_entry_count) g_pick = index;
}

static int ds_name_eq_ci(const char *a, const char *b) {
    while (*a && *b) {
        int ca = *a == '_' ? ' ' : tolower((unsigned char)*a);
        int cb = *b == '_' ? ' ' : tolower((unsigned char)*b);
        if (ca != cb) return 0;
        a++;
        b++;
    }
    return *a == 0 && *b == 0;
}

static int ds_contains_norm_ci(const char *hay, const char *needle) {
    size_t nlen = strlen(needle);
    const char *p;
    if (!nlen) return 1;
    for (p = hay; *p; p++) {
        size_t j = 0;
        while (j < nlen && p[j]) {
            int ca = p[j] == '_' ? ' ' : tolower((unsigned char)p[j]);
            int cb = needle[j] == '_' ? ' ' : tolower((unsigned char)needle[j]);
            if (ca != cb) break;
            j++;
        }
        if (j == nlen) return 1;
    }
    return 0;
}

int ds_find_by_name(const char *query) {
    int i;
    if (!query || !query[0]) return -1;
    for (i = 0; i < g_entry_count; i++) {
        char stem[96];
        path_stem(g_entries[i].ds_path, stem, sizeof(stem));
        if (ds_name_eq_ci(stem, query) || ds_name_eq_ci(g_entries[i].title, query)) return i;
    }
    for (i = 0; i < g_entry_count; i++) {
        if (ds_contains_norm_ci(g_entries[i].ds_path, query) || ds_contains_norm_ci(g_entries[i].title, query)) return i;
    }
    return -1;
}

int ds_describe(int index, char *out, size_t cap) {
    const DsEntry *e = ds_entry(index);
    uint8_t *buf = 0;
    size_t sz = 0, w = 0;
    char *p;
    int skip_next = 0;
    if (!out || cap < 2) return 0;
    out[0] = 0;
    if (!e || !e->txt_path[0]) return 0;
    if (!read_file(e->txt_path, &buf, &sz) || !buf) {
        snprintf(out, cap, "%s\nTrack: %s\nCar: %s", e->title, e->track, e->car);
        return 1;
    }
    p = (char *)buf;
    while (*p && w + 2 < cap) {
        char *nl = strpbrk(p, "\r\n");
        char *line;
        if (nl) {
            if (nl[0] == '\r' && nl[1] == '\n') { *nl++ = 0; *nl++ = 0; }
            else *nl++ = 0;
        }
        line = p;
        while (*line && isspace((unsigned char)*line)) line++;
        if (skip_next) {
            if (line[0]) skip_next = 0;
        } else if (line[0] == '<') {
            if (strncasecmp(line, "<LOGO>", 6) == 0 || strncasecmp(line, "<SET_FONT>", 10) == 0) {
                skip_next = 1;
            } else if (strncasecmp(line, "<STATUS>", 8) == 0) {
                int g = ds_best_grade(index);
                const char *st = g == 2 ? "Status: GOLD" : g == 1 ? "Status: PASS" : "Status: Not completed";
                size_t len = strlen(st);
                if (w + len + 2 >= cap) len = cap - w - 2;
                memcpy(out + w, st, len);
                w += len;
                out[w++] = '\n';
                out[w] = 0;
            } else if (strncasecmp(line, "<BESTTIME>", 10) == 0) {
                float bt = ds_best_time(index);
                if (bt > 0.0f) {
                    char tb[64];
                    int len = snprintf(tb, sizeof(tb), "Best Time: %.2fs", bt);
                    if (len > 0) {
                        if (w + (size_t)len + 2 >= cap) len = (int)(cap - w - 2);
                        memcpy(out + w, tb, (size_t)len);
                        w += (size_t)len;
                        out[w++] = '\n';
                        out[w] = 0;
                    }
                }
            }
        } else if (line[0]) {
            size_t len = strlen(line);
            if (w + len + 2 >= cap) len = cap - w - 2;
            memcpy(out + w, line, len);
            w += len;
            out[w++] = '\n';
            out[w] = 0;
        }
        if (!nl) break;
        p = nl;
    }
    free(buf);
    return w > 0;
}

static void parse_ds_meta(DsLesson *l, const char *k, const char *v) {
    if (strcasecmp(k, "TrackName") == 0) str_copy(l->track_name, sizeof(l->track_name), v);
    else if (strcasecmp(k, "CarFile") == 0) str_copy(l->car_file, sizeof(l->car_file), v);
    else if (strcasecmp(k, "SetupFile") == 0) str_copy(l->setup_file, sizeof(l->setup_file), v);
    else if (strcasecmp(k, "VehicleName") == 0) str_copy(l->vehicle_name, sizeof(l->vehicle_name), v);
    else if (strcasecmp(k, "TeamName") == 0) str_copy(l->team_name, sizeof(l->team_name), v);
    else if (strcasecmp(k, "WeatherMode") == 0) l->weather_mode = atoi(v);
    else if (strcasecmp(k, "SuggestedStats") == 0) l->suggested_stats = atoi(v);
    else if (strcasecmp(k, "Ghostline") == 0) l->ghostline = atoi(v);
    else if (strcasecmp(k, "DisableObserve") == 0) l->disable_observe = atoi(v);
    else if (strcasecmp(k, "TimeOfDay") == 0) l->time_of_day = (float)atof(v);
    else if (strcasecmp(k, "StartSpeed") == 0) l->start_speed = (float)atof(v);
    else if (strcasecmp(k, "GoalXOffset") == 0) l->goal_x_offset = (float)atof(v);
    else if (strcasecmp(k, "GoalYOffset") == 0) l->goal_y_offset = (float)atof(v);
    else if (strcasecmp(k, "GhostRelativeTime") == 0) l->ghost_rel_time = (float)atof(v);
    else if (strcasecmp(k, "LineTimeTolerance") == 0) l->line_time_tol = (float)atof(v);
    else if (strcasecmp(k, "MaxGhostCollisionImpulse") == 0) l->max_ghost_impulse = (float)atof(v);
    else if (strcasecmp(k, "MaxTrackCollisionImpulse") == 0) l->max_track_impulse = (float)atof(v);
    else if (strcasecmp(k, "Weather_raining") == 0) l->weather_rain = (float)atof(v);
    else if (strcasecmp(k, "Weather_onPathWetness") == 0) l->weather_wet = (float)atof(v);
    else if (strcasecmp(k, "Weather_ambientTemp") == 0) l->weather_ambient = (float)atof(v);
    else if (strcasecmp(k, "TiresSurfaceTemp") == 0) l->tires_surface_temp = (float)atof(v);
}

static int parse_ds_file(const char *path, const DsEntry *e, DsLesson *l) {
    uint8_t *buf = 0;
    size_t sz = 0;
    char *p;
    DsSample *cur = 0;
    int track_override_overflow = 0, car_override_overflow = 0;
    if (!read_file(path, &buf, &sz) || !buf) return 0;
    l->samples = (DsSample *)calloc(DS_MAX_SAMPLES, sizeof(DsSample));
    if (!l->samples) { free(buf); return 0; }
    str_copy(l->title, sizeof(l->title), e->title);
    p = (char *)buf;
    while (*p) {
        char *nl = strpbrk(p, "\r\n");
        char *k, *v, *line;
        if (nl) *nl++ = 0;
        line = trim_line(p);
        if (split_kv(line, &k, &v)) {
            if (strcasecmp(k, "Pos") == 0 && l->sample_count < DS_MAX_SAMPLES) {
                cur = &l->samples[l->sample_count++];
                sscanf(v, "(%f,%f,%f)", &cur->pos[0], &cur->pos[1], &cur->pos[2]);
            } else if (cur && strcasecmp(k, "Perp") == 0) {
                sscanf(v, "(%f,%f,%f)", &cur->perp[0], &cur->perp[1], &cur->perp[2]);
            } else if (cur && strcasecmp(k, "Ori") == 0) {
                sscanf(v, "(%f,%f,%f)", &cur->ori[0], &cur->ori[1], &cur->ori[2]);
            } else if (cur && strcasecmp(k, "Time") == 0) {
                sscanf(v, "(%f)", &cur->time);
            } else if (cur && strcasecmp(k, "Gear") == 0) {
                sscanf(v, "(%d)", &cur->gear);
            } else if (cur && strcasecmp(k, "Speed") == 0) {
                sscanf(v, "(%f)", &cur->speed);
            } else if (cur && strcasecmp(k, "Pedals") == 0) {
                sscanf(v, "(%f,%f)", &cur->brake, &cur->throttle);
            } else {
                if (strcasecmp(k, "TrackName") == 0)
                    track_override_overflow = strlen(v) >= sizeof(l->track_name);
                else if (strcasecmp(k, "CarFile") == 0)
                    car_override_overflow = strlen(v) >= sizeof(l->car_file);
                parse_ds_meta(l, k, v);
            }
        }
        if (!nl) break;
        p = nl;
    }
    free(buf);
    /* Reject clipped effective overrides before considering category defaults. */
    if (track_override_overflow || car_override_overflow) return 0;
    /* A clipped category default must not select an unrelated track or car. */
    if ((!l->track_name[0] && e->track_overflow) || (!l->car_file[0] && e->car_overflow)) return 0;
    if (!l->track_name[0]) str_copy(l->track_name, sizeof(l->track_name), e->track);
    if (!l->car_file[0]) str_copy(l->car_file, sizeof(l->car_file), e->car);
    return l->sample_count > 0;
}

void ds_stop(void) {
    free(g_lesson.samples);
    memset(&g_lesson, 0, sizeof(g_lesson));
    memset(&g_status, 0, sizeof(g_status));
    g_pose_started = 0;
    g_test_follow_mode = 0;
    g_clock_set = 0;
    g_last_clock = 0.0;
    g_next_log_t = 0.0f;
    g_next_follow_log = 0.0f;
}

int ds_start(int index, int mode) {
    const DsEntry *e = ds_entry(index);
    float dur = 0.0f;
    ds_stop();
    if (!e || !parse_ds_file(e->ds_path, e, &g_lesson)) {
        ds_log("ds: failed to load lesson index=%d", index);
        ds_stop();
        return 0;
    }
    g_pick = index;
    g_status.mode = mode ? mode : DS_MODE_ATTEMPT;
    if (g_status.mode == DS_MODE_OBSERVE && g_lesson.disable_observe) {
        ds_log("ds: observe disabled for '%s'", g_lesson.title);
        ds_stop();
        return 0;
    }
    g_status.active = 1;
    g_clock_set = 0;
    g_last_clock = 0.0;
    g_next_log_t = 0.0f;
    phys_clear_impact_max();
    if (g_lesson.sample_count > 0) dur = g_lesson.samples[g_lesson.sample_count - 1].time;
    ds_log("ds: loaded '%s' mode=%d track=%s car=%s samples=%d dur=%.2fs tol=%.2fs max_imp=%.0f rel=%.3f ghost_imp=%.0f dis_obs=%d stats=%d",
               g_lesson.title, g_status.mode, g_lesson.track_name, path_base(g_lesson.car_file),
               g_lesson.sample_count, dur, g_lesson.line_time_tol, g_lesson.max_track_impulse,
               g_lesson.ghost_rel_time, g_lesson.max_ghost_impulse, g_lesson.disable_observe,
               g_lesson.suggested_stats);
    return 1;
}

typedef struct DsProgress {
    char title[128];
    int grade; /* 0=none, 1=pass, 2=gold */
    float best_time;
} DsProgress;

static DsProgress g_ds_prog[DS_MAX_ENTRIES];
static int g_ds_prog_count;
static int g_ds_prog_loaded;
/* A partially read or capacity-limited cache must not replace its source file. */
static int g_ds_prog_read_error;

static void ds_prog_path(char *out, size_t cap) {
    snprintf(out, cap, "%s/drivingschool.ini", plat_port_dir());
}

static void ds_prog_load(void) {
    char path[512], line[256];
    FILE *f;
    if (g_ds_prog_loaded) return;
    g_ds_prog_loaded = 1;
    ds_prog_path(path, sizeof(path));
    f = fopen(path, "r");
    if (!f) return;
    while (fgets(line, sizeof(line), f)) {
        char *eq, *c2;
        int grade;
        float bt;
        /* Any further line may hold an entry that would be lost on save. */
        if (g_ds_prog_count >= DS_MAX_ENTRIES) {
            g_ds_prog_read_error = 1;
            break;
        }
        /* The writer puts numeric grade/time after the last '='; titles may contain it. */
        eq = strrchr(line, '=');
        if (!eq) {
            const char *p = line;
            while (*p && isspace((unsigned char)*p)) p++;
            /* Do not use trim_line here: it also removes comment-like text. */
            if (*p) g_ds_prog_read_error = 1;
            continue;
        }
        *eq++ = 0;
        c2 = strchr(eq, ',');
        if (!c2) {
            g_ds_prog_read_error = 1;
            continue;
        }
        *c2++ = 0;
        grade = atoi(eq);
        bt = (float)atof(c2);
        str_copy(g_ds_prog[g_ds_prog_count].title, sizeof(g_ds_prog[0].title), trim_line(line));
        g_ds_prog[g_ds_prog_count].grade = grade;
        g_ds_prog[g_ds_prog_count].best_time = bt;
        g_ds_prog_count++;
    }
    if (ferror(f)) g_ds_prog_read_error = 1;
    fclose(f);
}

static void ds_prog_save(void) {
    char path[512], tmp[520];
    FILE *f;
    int i, write_failed = 0, flush_failed, close_failed;
    if (g_ds_prog_read_error) return;
    ds_prog_path(path, sizeof(path));
    snprintf(tmp, sizeof(tmp), "%s.tmp", path);
    f = fopen(tmp, "w");
    if (!f) return;
    for (i = 0; i < g_ds_prog_count; i++) {
        if (fprintf(f, "%s=%d,%.3f\n", g_ds_prog[i].title, g_ds_prog[i].grade, g_ds_prog[i].best_time) < 0 || ferror(f))
            write_failed = 1;
    }
    flush_failed = fflush(f) != 0;
    close_failed = fclose(f) != 0;
    /* The fixed temporary pathname is not proven ours. Do not remove it
       after a reported write/flush failure, even if close also fails. */
    if (write_failed || flush_failed) return;
    if (close_failed) {
        plat_remove(tmp);
        return;
    }
    if (plat_rename(tmp, path) != 0) plat_remove(tmp);
}

static void ds_prog_record(const char *title, int grade, float elapsed) {
    int i;
    if (grade <= 0 || !title || !title[0]) return;
    ds_prog_load();
    for (i = 0; i < g_ds_prog_count; i++) {
        if (strcasecmp(g_ds_prog[i].title, title) == 0) {
            int changed = 0;
            if (grade > g_ds_prog[i].grade) { g_ds_prog[i].grade = grade; changed = 1; }
            if (g_ds_prog[i].best_time <= 0.0f || elapsed < g_ds_prog[i].best_time) {
                g_ds_prog[i].best_time = elapsed;
                changed = 1;
            }
            if (changed) ds_prog_save();
            return;
        }
    }
    if (g_ds_prog_count < DS_MAX_ENTRIES) {
        str_copy(g_ds_prog[g_ds_prog_count].title, sizeof(g_ds_prog[0].title), title);
        g_ds_prog[g_ds_prog_count].grade = grade;
        g_ds_prog[g_ds_prog_count].best_time = elapsed;
        g_ds_prog_count++;
        ds_prog_save();
    }
}

int ds_best_grade(int index) {
    const DsEntry *e = ds_entry(index);
    int i;
    if (!e) return 0;
    ds_prog_load();
    for (i = 0; i < g_ds_prog_count; i++)
        if (strcasecmp(g_ds_prog[i].title, e->title) == 0) return g_ds_prog[i].grade;
    return 0;
}

float ds_best_time(int index) {
    const DsEntry *e = ds_entry(index);
    int i;
    if (!e) return 0.0f;
    ds_prog_load();
    for (i = 0; i < g_ds_prog_count; i++)
        if (strcasecmp(g_ds_prog[i].title, e->title) == 0) return g_ds_prog[i].best_time;
    return 0.0f;
}

void ds_category_totals(int index, int *passed, int *gold, int *total) {
    const DsEntry *sel = ds_entry(index);
    int i, p = 0, g = 0, n = 0;
    if (sel) {
        ds_prog_load();
        for (i = 0; i < g_entry_count; i++) {
            int gr;
            if (strcasecmp(g_entries[i].category, sel->category) != 0) continue;
            n++;
            gr = ds_best_grade(i);
            if (gr >= 1) p++;
            if (gr == 2) g++;
        }
    }
    if (passed) *passed = p;
    if (gold) *gold = g;
    if (total) *total = n;
}

const DsLesson *ds_current(void) { return g_status.active ? &g_lesson : 0; }
const DsStatus *ds_status(void) { return &g_status; }

static void ds_goal_point(const DsLesson *l, float out[3]) {
    int last = l->sample_count - 1;
    const DsSample *end_s = &l->samples[last];
    float fx = 0.0f, fz = 1.0f;
    if (last > 0) {
        float dx = end_s->pos[0] - l->samples[last - 1].pos[0];
        float dz = end_s->pos[2] - l->samples[last - 1].pos[2];
        float len = sqrtf(dx * dx + dz * dz);
        if (len > 0.01f) { fx = dx / len; fz = dz / len; }
    }
    out[0] = end_s->pos[0] + end_s->perp[0] * l->goal_x_offset + fx * l->goal_y_offset;
    out[1] = end_s->pos[1];
    out[2] = end_s->pos[2] + end_s->perp[2] * l->goal_x_offset + fz * l->goal_y_offset;
}

int ds_classify_attempt(float elapsed, float ref_time, float tol) {
    float diff = elapsed - ref_time;
    if (diff < 0.0f) return 2;
    if (tol <= 0.0f || diff <= tol) return 1;
    return 0;
}

static void ds_eval_impact(void) {
    float trk, imm, obj, car, imp = 0.0f;
    int kind = PHYS_REC_NONE;
    if (g_status.mode != DS_MODE_ATTEMPT || g_lesson.max_track_impulse <= 0.0f) return;
    trk = phys_take_impact_max(PHYS_REC_TRACK);
    imm = phys_take_impact_max(PHYS_REC_IMMOVABLE);
    obj = phys_take_impact_max(PHYS_REC_OBJECT);
    car = phys_take_impact_max(PHYS_REC_CAR);
    if (trk > imp) { imp = trk; kind = PHYS_REC_TRACK; }
    if (imm > imp) { imp = imm; kind = PHYS_REC_IMMOVABLE; }
    if (obj > imp) { imp = obj; kind = PHYS_REC_OBJECT; }
    if (car > 0.0f && imp <= 0.0f) {
        ds_log("ds: ignored car impact %.0f N s (max_track=%.0f)", car, g_lesson.max_track_impulse);
    }
    if (imp > g_status.last_impact) g_status.last_impact = imp;
    if (imp > g_lesson.max_track_impulse) {
        g_status.completed = 1;
        g_status.failed = 1;
        g_status.hit_failed = 1;
        snprintf(g_status.verdict, sizeof(g_status.verdict),
                 "FAIL (impact %.0f > %.0f N s)", imp, g_lesson.max_track_impulse);
        ds_log("ds: verdict %s kind=%d (trk=%.0f imm=%.0f obj=%.0f car=%.0f) '%s'",
               g_status.verdict, kind, trk, imm, obj, car, g_lesson.title);
    }
}

void ds_eval_step(float dt, const float pos[3], float speed) {
    int i, best, hi;
    float best_d2 = 1e30f, dx, dz, end_dx, end_dz, goal[3];
    const DsSample *s, *end_s;
    (void)speed;
    if (!g_status.active || g_status.completed || g_status.failed || g_lesson.sample_count <= 0) return;
    if (dt > 0.0f && dt < 1.0f) g_status.elapsed += dt;
    best = g_status.nearest_idx;
    hi = best + 24;
    if (hi >= g_lesson.sample_count) hi = g_lesson.sample_count - 1;
    for (i = best; i <= hi; i++) {
        dx = pos[0] - g_lesson.samples[i].pos[0];
        dz = pos[2] - g_lesson.samples[i].pos[2];
        if (dx * dx + dz * dz < best_d2) {
            best_d2 = dx * dx + dz * dz;
            best = i;
        }
    }
    g_status.nearest_idx = best;
    s = &g_lesson.samples[best];
    g_status.ghost_time = s->time + g_lesson.ghost_rel_time;
    g_status.ghost_delta = g_status.elapsed - g_status.ghost_time;
    g_status.cue_gear = s->gear;
    g_status.cue_throttle = s->throttle;
    g_status.cue_brake = s->brake;
    g_status.cue_speed = s->speed;
    dx = pos[0] - s->pos[0];
    dz = pos[2] - s->pos[2];
    g_status.lat_err = dx * s->perp[0] + dz * s->perp[2];
    end_s = &g_lesson.samples[g_lesson.sample_count - 1];
    ds_goal_point(&g_lesson, goal);
    end_dx = pos[0] - goal[0];
    end_dz = pos[2] - goal[2];
    g_status.dist_to_end = sqrtf(end_dx * end_dx + end_dz * end_dz);
    ds_eval_impact();
    if (g_status.completed) return;
    if (best >= g_lesson.sample_count - 2 && g_status.dist_to_end < 15.0f) {
        if (g_status.mode == DS_MODE_ATTEMPT) {
            int grade = ds_classify_attempt(g_status.elapsed, end_s->time, g_lesson.line_time_tol);
            int gold = (grade == 2);
            int pass = (grade >= 1);
            g_status.completed = 1;
            g_status.failed = !pass;
            g_status.gold = gold;
            if (gold) {
                snprintf(g_status.verdict, sizeof(g_status.verdict), "GOLD (%.2fs vs %.2fs)",
                         g_status.elapsed, end_s->time);
                ds_prog_record(g_lesson.title, 2, g_status.elapsed);
            } else if (pass) {
                snprintf(g_status.verdict, sizeof(g_status.verdict), "PASS (%.2fs vs %.2fs, tol %.2fs)",
                         g_status.elapsed, end_s->time, g_lesson.line_time_tol);
                ds_prog_record(g_lesson.title, 1, g_status.elapsed);
            } else {
                snprintf(g_status.verdict, sizeof(g_status.verdict), "FAIL (%.2fs vs %.2fs, tol %.2fs)",
                         g_status.elapsed, end_s->time, g_lesson.line_time_tol);
            }
            ds_log("ds: verdict %s '%s'", g_status.verdict, g_lesson.title);
        } else {
            g_status.completed = 1;
            snprintf(g_status.verdict, sizeof(g_status.verdict), "%s COMPLETE (%.2fs)",
                     g_status.mode == DS_MODE_OBSERVE ? "OBSERVE" : "TRAIN", g_status.elapsed);
            ds_log("ds: verdict %s '%s'", g_status.verdict, g_lesson.title);
        }
    } else if (g_status.elapsed >= g_next_log_t) {
        ds_log("ds: t=%.2fs idx=%d/%d ghost_t=%.2fs delta=%+.2fs lat=%.2fm to_end=%.1fm",
               g_status.elapsed, best, g_lesson.sample_count - 1, g_status.ghost_time,
               g_status.ghost_delta, g_status.lat_err, g_status.dist_to_end);
        g_next_log_t = g_status.elapsed + 2.0f;
    }
}

static void ds_observe_step(void) {
    int i, n = g_lesson.sample_count;
    float t = g_status.elapsed;
    if (n <= 0) return;
    for (i = 0; i < n - 1 && g_lesson.samples[i + 1].time <= t; i++) {}
    if (i >= n - 1) {
        const DsSample *last = &g_lesson.samples[n - 1];
        race_test_put(last->pos, last->ori[1]);
        phys_set_forward_speed(0.0f);
        g_status.nearest_idx = n - 1;
        g_status.completed = 1;
        snprintf(g_status.verdict, sizeof(g_status.verdict), "OBSERVE COMPLETE (%.2fs)", t);
        ds_log("ds: verdict %s '%s'", g_status.verdict, g_lesson.title);
        return;
    }
    {
        const DsSample *a = &g_lesson.samples[i];
        const DsSample *b = &g_lesson.samples[i + 1];
        float span = b->time - a->time;
        float u = span > 1e-4f ? (t - a->time) / span : 0.0f;
        float p[3], dy, spd;
        if (u < 0.0f) u = 0.0f;
        if (u > 1.0f) u = 1.0f;
        p[0] = a->pos[0] + (b->pos[0] - a->pos[0]) * u;
        p[1] = a->pos[1] + (b->pos[1] - a->pos[1]) * u;
        p[2] = a->pos[2] + (b->pos[2] - a->pos[2]) * u;
        dy = b->ori[1] - a->ori[1];
        while (dy > 3.14159265f) dy -= 6.2831853f;
        while (dy < -3.14159265f) dy += 6.2831853f;
        spd = a->speed + (b->speed - a->speed) * u;
        race_test_put(p, a->ori[1] + dy * u);
        phys_set_forward_speed(spd);
        g_status.nearest_idx = i;
        g_status.ghost_time = t;
        g_status.ghost_delta = 0.0f;
        g_status.lat_err = 0.0f;
        g_status.cue_gear = a->gear;
        g_status.cue_throttle = a->throttle;
        g_status.cue_brake = a->brake;
        g_status.cue_speed = spd;
    }
}

void ds_frame_tick(void) {
    float p[3], r[9], v[3], spd, dt;
    double now;
    if (!g_status.active || !race_active() || !race_driving()) return;
    now = race_clock();
    if (!g_pose_started && g_lesson.sample_count > 0) {
        const DsSample *first = &g_lesson.samples[0];
        race_test_put(first->pos, first->ori[1]);
        phys_set_forward_speed(first->speed > 0.0f ? first->speed : g_lesson.start_speed);
        if (g_lesson.tires_surface_temp > 0.0f) phys_set_tread_temp(g_lesson.tires_surface_temp);
        phys_clear_impact_max();
        g_pose_started = 1;
        g_last_clock = now;
        g_clock_set = 1;
        ds_log("ds: mode=%d start pose initialized at (%.2f %.2f %.2f), yaw=%.4f, speed=%.2f, tire=%.1fC",
               g_status.mode, first->pos[0], first->pos[1], first->pos[2], first->ori[1],
               first->speed > 0.0f ? first->speed : g_lesson.start_speed, g_lesson.tires_surface_temp);
        return;
    }
    dt = g_clock_set && now >= g_last_clock ? (float)(now - g_last_clock) : 0.0f;
    g_last_clock = now;
    g_clock_set = 1;
    if (g_status.mode == DS_MODE_OBSERVE && !g_status.completed) {
        if (dt > 0.0f && dt < 1.0f) g_status.elapsed += dt;
        ds_observe_step();
        return;
    }
    phys_body(p, r, v);
    spd = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    ds_eval_step(dt, p, spd);
}

/* Test-only bounded follower for B8: drive the recorded .ds path with a short lookahead.
   mode 1 follows recorded pedals/speed; mode 2 uses 55% target speed as a controlled late fail. */
void ds_test_follow_mode(int mode) {
    g_test_follow_mode = mode == 3 ? 3 : mode == 2 ? 2 : mode == 1 ? 1 : 0;
    if (g_test_follow_mode) ds_log("ds: autotest follower enabled mode=%d", g_test_follow_mode);
}

static float ds_signed_curvature(int index) {
    int b, c;
    float ax, az, bx, bz, cx, cz, h1, h2, dh, d1, d2, ds;
    if (index < 0 || index >= g_lesson.sample_count) return 0.0f;
    b = index + 3;
    c = index + 6;
    if (b >= g_lesson.sample_count || c >= g_lesson.sample_count) return 0.0f;
    ax = g_lesson.samples[index].pos[0]; az = g_lesson.samples[index].pos[2];
    bx = g_lesson.samples[b].pos[0]; bz = g_lesson.samples[b].pos[2];
    cx = g_lesson.samples[c].pos[0]; cz = g_lesson.samples[c].pos[2];
    h1 = atan2f(bx - ax, bz - az);
    h2 = atan2f(cx - bx, cz - bz);
    dh = h2 - h1;
    while (dh > 3.14159265f) dh -= 6.2831853f;
    while (dh < -3.14159265f) dh += 6.2831853f;
    d1 = sqrtf((bx - ax) * (bx - ax) + (bz - az) * (bz - az));
    d2 = sqrtf((cx - bx) * (cx - bx) + (cz - bz) * (cz - bz));
    ds = 0.5f * (d1 + d2);
    return ds < 0.1f ? 0.0f : dh / ds;
}

static float ds_local_curve_limit(int index) {
    float curvature = fabsf(ds_signed_curvature(index)), limit;
    if (curvature < 0.0001f) return 1000.0f;
    /* Autotest guidance only: symmetric-chord curvature with a 15.0 m/s^2 (~1.53 g) cap
       paired with curvature feedforward (cleanest warm-tyre Saleen point: 27.57 s, max lat 1.65 m). */
    limit = sqrtf(15.0f / curvature);
    return limit > 1000.0f ? 1000.0f : limit;
}

/* Anticipatory braking envelope for the test-only follower: walk ahead along the .ds path
   so straight-line throttle does not override braking needed for an upcoming turn. */
static float ds_path_speed_limit(int index) {
    float best = ds_local_curve_limit(index);
    float s = 0.0f;
    int k, hi;
    if (index < 0 || index >= g_lesson.sample_count) return best;
    hi = index + 45;
    if (hi >= g_lesson.sample_count) hi = g_lesson.sample_count - 1;
    for (k = index + 1; k <= hi; k++) {
        float dx = g_lesson.samples[k].pos[0] - g_lesson.samples[k - 1].pos[0];
        float dz = g_lesson.samples[k].pos[2] - g_lesson.samples[k - 1].pos[2];
        float vk, env;
        s += sqrtf(dx * dx + dz * dz);
        vk = ds_local_curve_limit(k);
        if (vk < 1000.0f) {
            env = sqrtf(vk * vk + 2.0f * 7.0f * s);
            if (env < best) best = env;
        }
    }
    return best;
}

typedef struct DsFollowLogArgs {
    int idx;
    int target_idx;
    float speed;
    float target_speed;
    float curve_limit;
    float lookahead;
    float lateral;
    float psi;
    float path_heading;
    float path_yaw_error;
    float target_bearing;
    float target_dist;
    float target_long;
    float target_lat;
    float target_time;
    float current_time;
    float target_lag;
    float wheelbase;
    float lock_rad;
    float previous_input;
    float steer_cmd;
    float front_l;
    float front_r;
    float measured_lock;
    float req_curv;
    float steer_angle;
    float throttle;
    float brake;
} DsFollowLogArgs;

static void ds_follow_log(const DsFollowLogArgs *a) {
    char line[768];
    float yaw_rate = 0.0f;
    const PhysSetting *psl = phys_player_setting_find("CONTROLS.SteerLock");
    float player_lock = psl ? phys_setting_value(psl) * 0.01745329252f : 0.261799388f;
    PhysProbe probe;
    if (player_lock < 0.05f || player_lock > 1.2f) player_lock = 0.261799388f;
    if (g_ds_have_prev && a->current_time > g_ds_prev_time) {
        float dpsi = a->psi - g_ds_prev_psi;
        while (dpsi > 3.14159265f) dpsi -= 6.2831853f;
        while (dpsi < -3.14159265f) dpsi += 6.2831853f;
        yaw_rate = dpsi / (a->current_time - g_ds_prev_time);
    }
    phys_probe(&probe);
    snprintf(line, sizeof(line),
             "dsfollow: mode=%d idx=%d target=%d speed=%.2f target_speed=%.2f curve_limit=%.2f lookahead=%.1f lat=%.2f psi=%.3f path=%.3f path_err=%.3f bearing=%.3f target_dist=%.2f target_long=%.2f target_lat=%.2f target_time=%.2f current_time=%.2f target_lag=%.2f wheelbase=%.2f lock=%.3f prev_cmd=%.3f cmd=%.3f front_l=%.3f front_r=%.3f lock_meas=%.3f yaw_rate=%.3f req_curv=%.3f gear=%d steer_angle=%.3f thr=%.2f brk=%.2f setup_lock=%.3f setup_setting=%d setup_base=%.3f setup_step=%.3f setup_count=%d hdv_range=%.2f,%.2f,%.2f steer_ratio_speed=%.2f speed_sens=%.3f player_lock=%.3f player_setting=%d player_base=%.3f player_step=%.3f player_count=%d rpm=%.0f rev_limit=%.0f engaged=%d ratio=%.3f shaft_rpm=%.0f torque=%.1f pit_limiter=%d pit_speed=%.2f",
             g_test_follow_mode, a->idx, a->target_idx, a->speed, a->target_speed, a->curve_limit,
             a->lookahead, a->lateral, a->psi, a->path_heading, a->path_yaw_error, a->target_bearing,
             a->target_dist, a->target_long, a->target_lat, a->target_time, a->current_time, a->target_lag,
             a->wheelbase, a->lock_rad, a->previous_input, a->steer_cmd, a->front_l, a->front_r,
             a->measured_lock, yaw_rate, a->req_curv, phys_gear(), a->steer_angle, a->throttle, a->brake,
             g_ds_setup_lock, g_ds_setup_setting, g_ds_setup_base, g_ds_setup_step, g_ds_setup_count,
             phys_hdv("CONTROLS", "SteerLockRange", 0, 0.0f),
             phys_hdv("CONTROLS", "SteerLockRange", 1, 0.0f),
             phys_hdv("CONTROLS", "SteerLockRange", 2, 0.0f),
             settings_value("Steer Ratio Speed", 20.0f),
             settings_value("Speed Sensitive Steering", 0.6f),
             player_lock, psl ? psl->setting : -1, psl ? psl->base : 0.0f, psl ? psl->step : 0.0f,
             psl ? psl->count : 0, probe.rpm, phys_rev_limit(), phys_gear_shown(),
             phys_gear_ratio(phys_gear()), probe.shaft_rpm, probe.shaft_torque,
             phys_limiter_on(), phys_pit_speed());
    ds_log("%s", line);
    ds_log("dstyre: idx=%d t=%.2f temp=%.1f,%.1f,%.1f,%.1f grip=%.3f,%.3f,%.3f,%.3f wlat=%.0f,%.0f,%.0f,%.0f press=%.1f,%.1f,%.1f,%.1f",
           a->idx, a->current_time,
           probe.tread_temp[0], probe.tread_temp[1], probe.tread_temp[2], probe.tread_temp[3],
           probe.wheel_grip[0], probe.wheel_grip[1], probe.wheel_grip[2], probe.wheel_grip[3],
           probe.wheel_lat[0], probe.wheel_lat[1], probe.wheel_lat[2], probe.wheel_lat[3],
           probe.pressure[0], probe.pressure[1], probe.pressure[2], probe.pressure[3]);
    g_ds_prev_psi = a->psi;
    g_ds_prev_time = a->current_time;
    g_ds_have_prev = 1;
    g_next_follow_log = g_status.elapsed + 2.0f;
}

void ds_test_follow_input(struct RaceInput *in) {
    const DsSample *cur, *target;
    float pos[3], rot[9], vel[3], speed, psi, throttle, brake, target_speed, curve_limit;
    float lookahead, lateral, longitudinal, distance2, wheelbase, lock_rad, steer_angle;
    float target_dist, target_long, target_lat, target_time, current_time, target_lag;
    float target_bearing, path_heading, path_yaw_error, previous_input, measured_lock;
    float wheel_steer[4], wheel_roll[4], wheel_offset[4][3];
    int i, k;
    if (!in || !g_test_follow_mode || !g_status.active ||
        (g_status.mode != DS_MODE_ATTEMPT && g_status.mode != DS_MODE_TRAIN) ||
        !g_pose_started || g_status.completed || g_status.failed || g_lesson.sample_count <= 0)
        return;
    phys_body(pos, rot, vel);
    speed = sqrtf(vel[0] * vel[0] + vel[1] * vel[1] + vel[2] * vel[2]);
    psi = atan2f(-rot[6], -rot[8]);
    i = g_status.nearest_idx;
    if (i < 0) i = 0;
    if (i >= g_lesson.sample_count) i = g_lesson.sample_count - 1;
    cur = &g_lesson.samples[i];
    target = cur;
    /* B8 controlled discriminator (2026-12-25): reduce only the radial lookahead cap from
       22.0 m to 14.0 m. Speed scaling, steering sign, gear policy, and fixed-step mode are
       unchanged; this tests whether shorter turn-entry target distance stabilizes the turn. */
    lookahead = 6.0f + speed * 0.30f;
    if (lookahead < 8.0f) lookahead = 8.0f;
    if (lookahead > 14.0f) lookahead = 14.0f;
    for (k = i + 1; k < g_lesson.sample_count; k++) {
        target = &g_lesson.samples[k];
        float dx = target->pos[0] - pos[0], dz = target->pos[2] - pos[2];
        if (dx * dx + dz * dz >= lookahead * lookahead) break;
    }
    /* Pure-pursuit curvature in the car's frame (blueprint B8): the nose is the body's -z axis,
       psi is the forward-velocity heading, and the wheelbase/SteerLock normalize curvature to input. */
    {
        float dx = target->pos[0] - pos[0], dz = target->pos[2] - pos[2];
        float sn = sinf(psi), cs = cosf(psi);
        lateral = dx * cs - dz * sn;
        longitudinal = dx * sn + dz * cs;
        distance2 = lateral * lateral + longitudinal * longitudinal;
    }
    phys_wheels(wheel_steer, wheel_roll, wheel_offset);
    wheelbase = fabsf(0.5f * (wheel_offset[0][2] + wheel_offset[1][2] -
                               wheel_offset[2][2] - wheel_offset[3][2]));
    if (wheelbase < 1.5f || wheelbase > 5.0f) wheelbase = 2.7f;
    {
        const PhysSetting *sl = phys_setting_find("CONTROLS.SteerLock");
        lock_rad = sl ? phys_setting_value(sl) * 0.01745329252f : 0.261799388f;
        if (lock_rad < 0.05f || lock_rad > 1.2f) lock_rad = 0.261799388f;
        g_ds_setup_lock = sl ? phys_setting_value(sl) : 15.0f;
        g_ds_setup_setting = sl ? sl->setting : -1;
        g_ds_setup_base = sl ? sl->base : 0.0f;
        g_ds_setup_step = sl ? sl->step : 0.0f;
        g_ds_setup_count = sl ? sl->count : 0;
    }
    target_bearing = atan2f(lateral, longitudinal);
    path_heading = psi;
    if (i + 1 < g_lesson.sample_count) {
        float path_dx = g_lesson.samples[i + 1].pos[0] - cur->pos[0];
        float path_dz = g_lesson.samples[i + 1].pos[2] - cur->pos[2];
        if (path_dx * path_dx + path_dz * path_dz > 0.01f)
            path_heading = atan2f(path_dx, path_dz);
    }
    path_yaw_error = path_heading - psi;
    while (path_yaw_error > 3.14159265f) path_yaw_error -= 6.2831853f;
    while (path_yaw_error < -3.14159265f) path_yaw_error += 6.2831853f;
    previous_input = stepin_steer();
    measured_lock = fabsf(previous_input) > 0.05f
                        ? 0.5f * (fabsf(wheel_steer[0]) + fabsf(wheel_steer[1])) / fabsf(previous_input)
                        : 0.0f;
    target_dist = sqrtf(distance2);
    target_long = longitudinal;
    target_lat = lateral;
    target_time = target->time;
    current_time = g_status.elapsed;
    target_lag = target->time - g_status.ghost_time;
    steer_angle = distance2 > 0.01f ? atanf(2.0f * wheelbase * lateral / distance2) : 0.0f;
    /* Curvature feedforward for the test-only follower (B8): turn in as the upcoming
       path bends instead of waiting for cross-track error to build up. */
    steer_angle += atanf(wheelbase * ds_signed_curvature(i));
    in->forced = 1;
    in->steer = steer_angle / lock_rad;
    if (in->steer > 1.0f) in->steer = 1.0f;
    if (in->steer < -1.0f) in->steer = -1.0f;
    throttle = target->throttle;
    brake = target->brake;
    curve_limit = ds_path_speed_limit(i);
    target_speed = target->speed;
    if (target_speed > curve_limit) target_speed = curve_limit;
    if (g_test_follow_mode == 2) target_speed *= 0.55f;
    if (g_test_follow_mode == 2) {
        throttle *= 0.55f;
    } else {
        float speed_err = target_speed - speed;
        if (speed_err > 1.5f) {
            float add = 0.45f + 0.08f * speed_err;
            if (add > 1.0f) add = 1.0f;
            if (throttle < add) throttle = add;
            brake = 0.0f;
        } else if (speed_err < -1.5f) {
            float add = 0.15f * -speed_err;
            if (add > 1.0f) add = 1.0f;
            if (brake < add) brake = add;
            throttle = 0.0f;
        }
        /* Test-only A1 follower probe: its recorded pedal can remain just below full throttle
           while it is materially behind the target speed. Keep this isolated to mode 3. */
        if (g_test_follow_mode == 3 && speed_err > 1.5f) throttle = 1.0f;
    }
    if (throttle < 0.0f) throttle = 0.0f;
    if (throttle > 1.0f) throttle = 1.0f;
    if (brake < 0.0f) brake = 0.0f;
    if (brake > 1.0f) brake = 1.0f;
    in->throttle = throttle;
    in->brake = brake;
    in->handbrake = 0.0f;
    /* Mode 3 isolates gear policy: select a gear from actual speed instead of the recorded gear.
       Thresholds follow the lesson's upshift speeds (about 40/50/60/70 m/s); this tests whether
       the recorded-gear schedule is too high for the follower's actual speed. */
    if (g_test_follow_mode == 3) {
        int g = phys_gear();
        float lim = phys_rev_limit();
        if (g < 1) in->select_gear = 1;
        else if (g < 6 && (g > 1 || speed >= 18.0f) && lim > 0.0f && phys_rpm() >= 0.93f * lim) in->select_gear = g + 1;
    } else if (cur->gear > 0 && phys_gear() != cur->gear) {
        in->select_gear = cur->gear;
    }
    if (g_status.elapsed >= g_next_follow_log) {
        DsFollowLogArgs a = {
            i, (int)(target - g_lesson.samples), speed, target_speed, curve_limit, lookahead,
            lateral, psi, path_heading, path_yaw_error, target_bearing, target_dist, target_long,
            target_lat, target_time, current_time, target_lag, wheelbase, lock_rad, previous_input,
            in->steer, wheel_steer[0], wheel_steer[1], measured_lock,
            distance2 > 0.01f ? (2.0f * lateral) / distance2 : 0.0f, steer_angle,
            in->throttle, in->brake
        };
        ds_follow_log(&a);
    }
}
