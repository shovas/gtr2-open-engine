static int write_ctrl_file(const char *path, int crlf_new, int with_keys, int fresh) {
    uint8_t *text = 0;
    size_t size = 0, cap, n = 0, total;
    char *out, *full, dir[PATH_CAP];
    const char *p, *end, *eol;
    unsigned char seen[CTL_COUNT];
    struct { const char *key; float value; int found; } keys[256];
    AddLine add[CTL_COUNT + 256];
    int c, ok, nkeys = 0, nadd = 0, it = 0, k;
    const char *kk;
    float kv;
    if (fresh || !read_file(path, &text, &size)) size = 0;
    p = text ? (const char *)text : "";
    end = p + size;
    eol = (size ? memchr(p, '\r', size) != 0 : crlf_new) ? "\r\n" : "\n";
    while (with_keys && nkeys < 256 && settings_controller_next(&it, &kk, &kv)) {
        keys[nkeys].key = kk;
        keys[nkeys].value = kv;
        keys[nkeys].found = 0;
        nkeys++;
    }
    cap = size + 256;
    out = xmalloc(cap);
    memset(seen, 0, sizeof(seen));
    while (p < end) {
        const char *nl = memchr(p, '\n', (size_t)(end - p)), *next = nl ? nl + 1 : end, *ve = nl ? nl : end;
        char key[96], value[48];
        int done = 0;
        if (ve > p && ve[-1] == '\r') ve--;
        if (controls_line_key(p, ve, key, sizeof(key))) {
            if (strncmp(key, "Control - ", 10) == 0) {
                for (c = 0; c < CTL_COUNT && strcmp(key + 10, k_cmds[c].key) != 0; c++) {
                }
                if (c < CTL_COUNT) {
                    snprintf(value, sizeof(value), "(%d, %d)", g_bind[c].device, g_bind[c].code);
                    line_with_value(&out, &n, &cap, p, next, ve, value, "");
                    seen[c] = 1;
                    done = 1;
                }
            } else {
                for (k = 0; k < nkeys && strcasecmp(keys[k].key, key) != 0; k++) {
                }
                if (k < nkeys) {
                    const char *eq = memchr(p, '=', (size_t)(ve - p));
                    const char *dot = eq ? memchr(eq, '.', (size_t)(ve - eq)) : 0, *q2 = 0;
                    if (eq) {
                        const char *q = memchr(eq, '"', (size_t)(ve - eq));
                        q2 = q ? memchr(q + 1, '"', (size_t)(ve - q - 1)) : 0;
                    }
                    char comment[300];
                    /* The line's own style: a whole number without a decimal point stays one. */
                    format_value(value, sizeof(value), keys[k].value, !(dot && (!q2 || dot < q2)));
                    game_comment(text, size, key, comment, sizeof(comment));
                    line_with_value(&out, &n, &cap, p, next, ve, value, comment);
                    keys[k].found = 1;
                    done = 1;
                }
            }
        }
        if (!done) out_put(&out, &n, &cap, p, (size_t)(next - p));
        p = next;
    }
    for (c = 0; c < CTL_COUNT; c++) {
        char line[160];
        if (seen[c]) continue;
        snprintf(line, sizeof(line), "Control - %s=\"(%d, %d)\"", k_cmds[c].key, g_bind[c].device, g_bind[c].code);
        add[nadd].section = "Input";
        add[nadd++].text = xstrdup(line);
    }
    for (k = 0; k < nkeys; k++) {
        char line[460], value[48], comment[300];
        if (keys[k].found) continue;
        format_value(value, sizeof(value), keys[k].value, key_is_int(keys[k].key));
        game_comment(text, size, keys[k].key, comment, sizeof(comment));
        snprintf(line, sizeof(line), "%s=\"%s\"%s", keys[k].key, value, comment);
        add[nadd].section = key_section(keys[k].key);
        add[nadd++].text = xstrdup(line);
    }
    full = with_additions(out, n, add, nadd, eol, &total);
    for (k = 0; k < nadd; k++) free(add[k].text);
    free(out);
    parent_of(path, dir, sizeof(dir));
    make_dirs(dir);
    ok = total > 0 && size == total && memcmp(text, full, total) == 0 ? 1 : write_file(path, full, total);
    free(text);
    free(full);
    return ok;
}
