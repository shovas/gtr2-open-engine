/* SPDX-License-Identifier: MPL-2.0 */
#include "career.h"
#include "upfile.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Model the production read_file outcome, including rejection of zero bytes. */
static const char *input;
static int reads;
int read_file(const char *path, uint8_t **out, size_t *size) {
    size_t n;
    (void)path;
    reads++;
    if (!input || !(n = strlen(input))) return 0;
    *out = malloc(n + 1);
    assert(*out);
    memcpy(*out, input, n + 1);
    *size = n;
    return 1;
}
static const char *valid = "UpgradeClass=\"GT\"\n{\nMaxScoreForClass=42\n}\n";
int main(void) {
    static UpFile file;
    static UpgradeSet set, legacy;
    UpFileReadStatus status;
    char longline[2000];
    input = valid;
    assert(upfile_load_observed(&file, "valid") == UPFILE_READ);
    assert(file.classes == 1 && !strcmp(file.cls[0], "GT"));
    assert(upfile_load_observed(&file, NULL) == UPFILE_NO_PATH && file.classes == 0);
    assert(upfile_load_observed(&file, "") == UPFILE_NO_PATH && file.classes == 0);
    input = NULL;
    assert(upfile_load_observed(&file, "unreadable") == UPFILE_READ_FAILED && file.classes == 0);
    input = "";
    assert(upfile_load_observed(&file, "empty") == UPFILE_READ_FAILED && file.classes == 0);
    input = valid;
    assert(upfile_load_observed(&file, "valid") == UPFILE_READ && file.classes == 1);
    input = NULL;
    upfile_load(&file, "unreadable");
    assert(file.classes == 0);
    input = valid;
    upfile_load(&file, "valid");
    assert(file.classes == 1 && !strcmp(file.cls[0], "GT"));
    memset(longline, 'X', sizeof(longline));
    longline[sizeof(longline)-2] = '\n'; longline[sizeof(longline)-1] = 0;
    input = longline;
    assert(upfile_load_observed(&file, "long") == UPFILE_READ);
    assert(file.classes == 0); /* read success says nothing about complete parsing */
    upfile_free(&file);

    input = valid;
    assert(upgrades_load_observed("valid", &set, &status) == 1 && status == UPFILE_READ);
    assert(set.class_count == 1 && !strcmp(set.classes[0].name, "GT"));
    assert(!strcmp(upgrades_score_class(&set, NULL), "GT"));
    assert(upgrades_load("valid", &legacy) == 1);
    assert(legacy.class_count == set.class_count && !strcmp(legacy.classes[0].name, set.classes[0].name));
    assert(upgrades_load_observed(NULL, &set, &status) == 1 && status == UPFILE_NO_PATH && !set.class_count);
    assert(!strcmp(upgrades_score_class(&set, NULL), ""));
    input = NULL;
    assert(upgrades_load_observed("bad", &set, &status) == 1 && status == UPFILE_READ_FAILED && !set.class_count);
    assert(upgrades_load("bad", &legacy) == 1 && !legacy.class_count);
    input = "";
    assert(upgrades_load_observed("empty", &set, &status) == 1 && status == UPFILE_READ_FAILED);
    input = valid;
    assert(upgrades_load_observed("valid", &set, &status) == 1 && status == UPFILE_READ && set.class_count == 1);
    assert(upgrades_load_observed("valid", &set, NULL) == 1 && set.class_count == 1);
    free(set.pool); free(legacy.pool);
    assert(reads > 0);
    puts("upgrade load observation: ok");
    return 0;
}
