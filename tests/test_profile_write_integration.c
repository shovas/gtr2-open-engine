/* SPDX-License-Identifier: MPL-2.0 */
/* Production profile.c + fsutil.c write_file, disposable POSIX test root.
 * The read/lookup seam is intentionally simple; PC replacement is not tested. */
#define _POSIX_C_SOURCE 200809L
#include "profile.h"
#include "plat.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

static int fail_rename;
const char *plat_own_root(const char *root) { return root; }
int __wrap_find_ci(const char *dir, const char *name, char *out, size_t cap) {
    int n = snprintf(out, cap, "%s/%s", dir, name);
    return n >= 0 && (size_t)n < cap && access(out, F_OK) == 0;
}
int __wrap_read_file(const char *path, uint8_t **out, size_t *size) {
    FILE *f = fopen(path, "rb"); long n;
    if (!f) return 0;
    if (fseek(f, 0, SEEK_END) || (n = ftell(f)) < 0 || fseek(f, 0, SEEK_SET)) { fclose(f); return 0; }
    *out = malloc((size_t)n + 1);
    if (!*out) { fclose(f); return 0; }
    if (fread(*out, 1, (size_t)n, f) != (size_t)n) { free(*out); fclose(f); return 0; }
    (*out)[n] = 0; *size = (size_t)n;
    return fclose(f) == 0;
}
int plat_open(const char *path, int flags) {
    int f = (flags & PLAT_O_WRITE) ? O_WRONLY : O_RDONLY;
    if (flags & PLAT_O_CREATE) f |= O_CREAT;
    if (flags & PLAT_O_TRUNC) f |= O_TRUNC;
    if (flags & PLAT_O_EXCL) f |= O_EXCL;
    { int fd = open(path, f, 0600); return fd < 0 && errno == EEXIST ? PLAT_OPEN_EXISTS : fd; }
}
int plat_random(void *out, size_t n) { static unsigned char nonce; memset(out, nonce++, n); return 1; }
int plat_write(int fd, const void *buf, size_t size) { return (int)write(fd, buf, size); }
int plat_close(int fd) { return close(fd); }
int plat_remove(const char *path) { return unlink(path); }
int plat_rename(const char *from, const char *to) {
    if (fail_rename) { errno = EACCES; return -1; }
    return rename(from, to);
}
static int equal_file(const char *path, const char *expected) {
    char b[256]; FILE *f = fopen(path, "rb"); size_t n;
    if (!f) return 0;
    n = fread(b, 1, sizeof(b), f);
    if (ferror(f) || fclose(f)) return 0;
    return n == strlen(expected) && !memcmp(b, expected, n);
}
int main(int argc, char **argv) {
    const char *initial = "[ TEST ]\nValue=\"old\"\n";
    const char *updated = "[ TEST ]\nValue=\"new\"\n";
    char path[1024]; FILE *f;
    if (argc != 2 || snprintf(path, sizeof(path), "%s/UserData/test/test.plr", argv[1]) >= (int)sizeof(path)) return 2;
    f = fopen(path, "wb");
    if (!f || fwrite(initial, 1, strlen(initial), f) != strlen(initial) || fclose(f)) return 2;
    if (!profile_open(argv[1], "test")) return 2;
    profile_set_text("TEST", "Value", "new");
    fail_rename = 1;
    if (profile_save() || !equal_file(path, initial)) { fputs("FAIL: failed rename did not preserve profile\n", stderr); return 1; }
    fail_rename = 0;
    if (!profile_save() || !equal_file(path, updated)) { fputs("FAIL: retry did not save profile\n", stderr); return 1; }
    puts("PASS: failed replacement preserved profile; retry saved updated bytes");
    return 0;
}
