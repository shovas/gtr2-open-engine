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
            if (strcasecmp(k, "Track") == 0) str_copy(out->track, sizeof(out->track), v);
            else if (strcasecmp(k, "Car") == 0) str_copy(out->car, sizeof(out->car), v);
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
