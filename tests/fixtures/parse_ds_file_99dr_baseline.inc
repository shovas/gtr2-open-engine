static int parse_ds_file(const char *path, const DsEntry *e, DsLesson *l) {
    uint8_t *buf = 0;
    size_t sz = 0;
    char *p;
    DsSample *cur = 0;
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
                parse_ds_meta(l, k, v);
            }
        }
        if (!nl) break;
        p = nl;
    }
    free(buf);
    /* A clipped category default must not select an unrelated track or car. */
    if ((!l->track_name[0] && e->track_overflow) || (!l->car_file[0] && e->car_overflow)) return 0;
    if (!l->track_name[0]) str_copy(l->track_name, sizeof(l->track_name), e->track);
    if (!l->car_file[0]) str_copy(l->car_file, sizeof(l->car_file), e->car);
    return l->sample_count > 0;
}
