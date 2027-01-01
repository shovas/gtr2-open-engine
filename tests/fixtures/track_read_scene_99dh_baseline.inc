static int track_read_scene_text(const char *gdb_path, char *scn, size_t scn_cap, uint8_t **text,
                                 size_t *size, int *gtr2_trk_stub) {
    if (sibling(gdb_path, ".scn", scn, scn_cap) && read_file(scn, text, size)) return 1;
    /* GTR2 commonly ships .trk scenes (text CUBEASF/SCN-like). Prefer the real .trk scene;
       fall back to an empty stub only if .trk is missing or unreadable as a scene file. */
    {
        char trk[PATH_CAP];
        PlatStat st;
        *text = 0; *size = 0;
        if (sibling(gdb_path, ".trk", trk, sizeof(trk)) && read_file(trk, text, size) && *size > 0) {
            /* Text scene (CUBEASF/Instance/SearchPath) -> use directly. */
            size_t first = 0;
            unsigned char ch;
            /* The scene parser accepts horizontal indentation. Keep the original
               buffer and bound the sniff to the bytes the reader returned. */
            while (first < *size && ((*text)[first] == ' ' || (*text)[first] == '\t')) first++;
            ch = first < *size ? (*text)[first] : 0;
            int looks_text = (ch == 'C' || ch == 'S' || ch == 's' || ch == '/' || ch == '\r' || ch == '\n' || ch == 'M' || ch == 'I'
                              || ch == 'L' || ch == 'V');
            if (!looks_text) {
                /* Binary TRK not supported yet: keep empty stub bootstrap. */
                free(*text); *text = 0; *size = 0;
                glview_log("track: binary .trk scene detected (no .scn); loading minimal empty scene (TRK geometry not yet supported)");
                str_copy(scn, scn_cap, trk);
                {
                    const char *stub = "SearchPath=.\n";
                    *size = strlen(stub);
                    *text = (uint8_t *)malloc(*size + 1);
                    if (!*text) { mem_need(0); str_copy(g_status, sizeof(g_status), "not enough memory"); return 0; }
                    memcpy(*text, stub, *size + 1);
                }
                *gtr2_trk_stub = 1;
            } else {
                glview_log("track: using GTR2 .trk scene text");
                str_copy(scn, scn_cap, trk);
            }
        } else if (sibling(gdb_path, ".trk", trk, sizeof(trk)) && plat_stat(trk, &st) == 0) {
            glview_log("track: GTR2 .trk scene detected (no .scn); loading minimal empty scene (TRK geometry not yet supported)");
            str_copy(scn, scn_cap, trk);
            {
                const char *stub = "SearchPath=.\n";
                *size = strlen(stub);
                *text = (uint8_t *)malloc(*size + 1);
                if (!*text) { mem_need(0); str_copy(g_status, sizeof(g_status), "not enough memory"); return 0; }
                memcpy(*text, stub, *size + 1);
            }
            *gtr2_trk_stub = 1;
        } else {
            mem_need(0);
            snprintf(g_status, sizeof(g_status), "SCN not found for %s", gdb_path);
            return 0;
        }
    }
    return 1;
}
