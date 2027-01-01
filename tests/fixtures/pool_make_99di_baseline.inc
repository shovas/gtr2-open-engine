void pool_make(const char *classes, int champ) {
    char *filter, *cache;
    const char *input = classes ? classes : "";
    const char *expr = input[0] ? input : "*";
    size_t len = strlen(expr), input_len = strlen(input);
    int i;
    if (g_pool_valid && g_pool_gen == g_career_gen && g_pool_mode == champ && strcmp(g_pool_filter, input) == 0) return;
    if (!g_cat) return;
    if (len > (size_t)-1 - sizeof(" !NO_AI") || input_len == (size_t)-1) {
        g_pool_count = 0;
        g_pool_valid = 0;
        return;
    }
    filter = xmalloc(len + sizeof(" !NO_AI"));
    memcpy(filter, expr, len);
    memcpy(filter + len, " !NO_AI", sizeof(" !NO_AI"));
    cache = xmalloc(input_len + 1);
    memcpy(cache, input, input_len + 1);
    if (g_pool_cap < g_cat->vehicle_count + 1) {
        g_pool_cap = g_cat->vehicle_count + 1;
        g_pool = xrealloc(g_pool, (size_t)g_pool_cap * sizeof(int));
    }
    g_pool_count = 0;
    for (i = 0; i < g_cat->vehicle_count; i++) {
        if (car_in_pool(&g_cat->vehicles[i], filter)) g_pool[g_pool_count++] = i;
    }
    /* GTR2/bootstrap: no rFm filter context can leave pool empty; fall back to all accepted cars. */
    if (g_pool_count == 0 && !current_rfm()) {
        for (i = 0; i < g_cat->vehicle_count; i++) {
            if (content_vehicle_accepted(&g_cat->vehicles[i])) g_pool[g_pool_count++] = i;
        }
        if (g_pool_count == 0) {
            for (i = 0; i < g_cat->vehicle_count; i++) g_pool[g_pool_count++] = i;
        }
    }
    free(filter);
    free(g_pool_filter);
    g_pool_filter = cache;
    g_pool_valid = 1;
    g_pool_gen = g_career_gen;
    g_pool_mode = champ;
}
