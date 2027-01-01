int ds_scan(const char *game_root) {
    char ds_root[256];
    DsCategory cats[64];
    int d, ncats = 0;
    PlatDirEntry de;
    if (!game_root || !game_root[0]) return 0;
    if (g_scanned) return g_entry_count;
    g_scanned = 1;
    g_entry_count = 0;
    g_cat_count = 0;
    g_pick = 0;
    if (!resolve_from(game_root, "GameData/DrivingSchool", ds_root, sizeof(ds_root))) return 0;
    d = plat_dir_open(ds_root);
    if (d < 0) return 0;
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
