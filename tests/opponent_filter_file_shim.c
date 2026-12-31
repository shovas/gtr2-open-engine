/* SPDX-License-Identifier: MPL-2.0
 * POSIX file seam for the focused real profile parser/writer integration test.
 * The profile layer itself remains the production implementation.
 */
#include "fsutil.h"
#include "plat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *plat_own_root(const char *root) { return root; }
int find_ci(const char *dir, const char *name, char *out, size_t cap) {
    FILE *f;
    if (snprintf(out, cap, "%s/%s", dir, name) >= (int)cap) return 0;
    f = fopen(out, "rb");
    if (!f) return 0;
    fclose(f);
    return 1;
}
int read_file(const char *path, uint8_t **out, size_t *out_size) {
    FILE *f = fopen(path, "rb");
    long size;
    if (!f) return 0;
    if (fseek(f, 0, SEEK_END) || (size = ftell(f)) < 0 || fseek(f, 0, SEEK_SET)) { fclose(f); return 0; }
    *out = malloc((size_t)size + 1);
    if (!*out) { fclose(f); return 0; }
    if (fread(*out, 1, (size_t)size, f) != (size_t)size) { free(*out); fclose(f); return 0; }
    fclose(f);
    (*out)[size] = 0;
    *out_size = (size_t)size;
    return 1;
}
int write_file(const char *path, const void *data, size_t size) {
    FILE *f = fopen(path, "wb");
    int ok;
    if (!f) return 0;
    ok = fwrite(data, 1, size, f) == size;
    if (fclose(f)) ok = 0;
    return ok;
}
