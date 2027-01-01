static int parse_dst(const char *path, DsCategory *out) {
    uint8_t *buf = 0;
    size_t sz = 0;
    char *p;
    memset(out, 0, sizeof(*out));
    path_stem(path, out->name, sizeof(out->name));
    if (!read_file(path, &buf, &sz) || !buf) return 0;
    p = (char *)buf;
    while (*p) {
        char *nl = strpbrk(p, "\r\n");
        char *k, *v, *line;
        if (nl) *nl++ = 0;
        line = trim_line(p);
        if (split_kv(line, &k, &v)) {
            if (strcasecmp(k, "Track") == 0) str_copy(out->track, sizeof(out->track), v);
            else if (strcasecmp(k, "Car") == 0) str_copy(out->car, sizeof(out->car), v);
            else if (strcasecmp(k, "Filter") == 0) str_copy(out->filter, sizeof(out->filter), v);
        }
        if (!nl) break;
        p = nl;
    }
    free(buf);
    return out->filter[0] != 0;
}

static void add_entry_from_ds(const DsCategory *cat, const char *subdir, const char *fname) {
    DsEntry *e;
    char stem[96], txt_cand[256];
    PlatStat st;
    if (g_entry_count >= DS_MAX_ENTRIES) return;
    e = &g_entries[g_entry_count++];
    memset(e, 0, sizeof(*e));
    path_stem(fname, stem, sizeof(stem));
    snprintf(e->title, sizeof(e->title), "%s - %s", cat->name, stem);
    str_copy(e->category, sizeof(e->category), cat->name);
    snprintf(e->ds_path, sizeof(e->ds_path), "%s/%s", subdir, fname);
    snprintf(txt_cand, sizeof(txt_cand), "%s/%s.txt", subdir, stem);
    if (plat_stat(txt_cand, &st) == 0 && !st.is_dir)
        str_copy(e->txt_path, sizeof(e->txt_path), txt_cand);
    else
        str_copy(e->txt_path, sizeof(e->txt_path), cat->txt_path);
    str_copy(e->track, sizeof(e->track), cat->track);
    str_copy(e->car, sizeof(e->car), cat->car);
    str_copy(e->filter, sizeof(e->filter), cat->filter);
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
            snprintf(p, sizeof(p), "%s/%s", ds_root, de.name);
            if (parse_dst(p, &cats[ncats])) {
                path_stem(de.name, stem, sizeof(stem));
                snprintf(cats[ncats].txt_path, sizeof(cats[ncats].txt_path), "%s/%s.txt", ds_root, stem);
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
                snprintf(sub, sizeof(sub), "%s/%s", ds_root, de.name);
                scan_subdir_for_cats(sub, cats, ncats);
            }
        }
        plat_dir_close(d);
    }
    if (g_entry_count > 1) qsort(g_entries, (size_t)g_entry_count, sizeof(g_entries[0]), cmp_entry);
    ds_log("ds: scanned %d categories, %d lessons under %s", g_cat_count, g_entry_count, ds_root);
    return g_entry_count;
}

