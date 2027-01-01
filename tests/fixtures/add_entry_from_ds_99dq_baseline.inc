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
    g_entries[g_entry_count++] = entry;
}
