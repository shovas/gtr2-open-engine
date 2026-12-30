/* SPDX-License-Identifier: MPL-2.0 */
/* Read-only structural envelope for decoded GTR2 1.05 selector-0 replays. */
#include "replay_gtr2_probe.h"

#include <math.h>
#include <string.h>

enum {
    DECODED_CAP = 64 * 1024 * 1024,
    NAME_CAP = 4096,
    ENTRY_CAP = 4096,
    RECORD_CAP = 10000,
    ELEMENT_CAP = 200000,
    RECORD_ELEMENT_CAP = 256
};

typedef struct Cursor {
    const uint8_t *data;
    size_t len, at;
} Cursor;

static int take(Cursor *c, size_t n, size_t *at) {
    if (c->at > c->len || n > c->len - c->at) return 0;
    if (at) *at = c->at;
    c->at += n;
    return 1;
}

static uint32_t le32(const uint8_t *p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static int read_u32(Cursor *c, uint32_t *value) {
    size_t at;
    if (!take(c, 4, &at)) return 0;
    *value = le32(c->data + at);
    return 1;
}

static int read_name(Cursor *c, size_t *at, size_t *length) {
    uint32_t n;
    if (!read_u32(c, &n) || n > NAME_CAP) return 0;
    *length = n;
    return take(c, n, at);
}

int replay_gtr2_probe(const uint8_t *decoded, size_t decoded_len, Gtr2ReplayShape *out) {
    Cursor c;
    Gtr2ReplayShape shape = {0};
    uint32_t count, declared_elements, seen_elements = 0, word;
    size_t at;
    uint32_t i;

    if (!decoded || !out || decoded_len > DECODED_CAP) return 0;
    c.data = decoded;
    c.len = decoded_len;
    c.at = 0;

    if (!take(&c, 45, &at) || memcmp(decoded, "//[[gM", 6) != 0) return 0;
    if (!take(&c, 4, &at) || memcmp(decoded + at, "IRSR", 4) != 0) return 0;
    /* This probe covers only the selected original reader's 1.05 shape. */
    if (!read_u32(&c, &word) || word != 0x3f866666u) return 0;
    if (!read_name(&c, &shape.first_name_offset, &shape.first_name_length) ||
        !read_name(&c, &shape.second_name_offset, &shape.second_name_length)) return 0;

    shape.fields_offset = c.at;
    if (!take(&c, 11, 0) || !read_u32(&c, &count) || count == 0 || count > ENTRY_CAP) return 0;
    shape.entries = count;
    shape.entries_offset = c.at;
    for (i = 0; i < count; i++) {
        uint8_t first_len, second_len;
        if (!take(&c, 2, &at)) return 0;
        first_len = c.data[at + 1];
        if (!take(&c, first_len, 0) || !take(&c, 1, &at)) return 0;
        second_len = c.data[at];
        /* 64 + 64 + 4 + 4 fixed bytes follow the variable names. */
        if (!take(&c, second_len, 0) || !take(&c, 136, 0)) return 0;
    }
    shape.entries_end = c.at;

    /* The original has an optional-item arm; its nonzero form is not mapped. */
    if (!take(&c, 1, &at) || c.data[at] != 0) return 0;
    if (!read_u32(&c, &count) || count == 0 || count > RECORD_CAP ||
        !read_u32(&c, &declared_elements) || declared_elements > ELEMENT_CAP ||
        !read_u32(&c, &shape.post_entry_word)) return 0;
    shape.records = count;
    shape.elements = declared_elements;
    shape.records_offset = c.at;

    for (i = 0; i < count; i++) {
        uint32_t j, frame_word;
        uint16_t n;
        float frame_time;
        if (!read_u32(&c, &frame_word) || !take(&c, 2, &at)) return 0;
        memcpy(&frame_time, &frame_word, sizeof(frame_time));
        n = (uint16_t)c.data[at] | (uint16_t)((uint16_t)c.data[at + 1] << 8);
        if (!isfinite(frame_time) || n > RECORD_ELEMENT_CAP || n > declared_elements - seen_elements) return 0;
        seen_elements += n;
        for (j = 0; j < n; j++) {
            size_t skip;
            if (!read_u32(&c, &word)) return 0;
            skip = (word >> 8) & 0x3ffu;
            if ((word & 0xe0000000u) == 0x20000000u && (word & 0x00fc0000u) == 0) skip++;
            if (!take(&c, skip, 0)) return 0;
        }
    }

    if (seen_elements != declared_elements || c.at != c.len) return 0;
    shape.decoded_end = c.at;
    *out = shape;
    return 1;
}
