/* SPDX-License-Identifier: MPL-2.0 */
/* Structural probe for decoded GTR2 1.05 selector-0 .Vcr bytes. */
#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct Gtr2ReplayShape {
    size_t first_name_offset, first_name_length;
    size_t second_name_offset, second_name_length;
    size_t fields_offset, entries_offset, entries_end, records_offset, decoded_end;
    uint32_t entries, records, elements;
    uint32_t post_entry_word; /* E+9..E+12; meaning not established */
} Gtr2ReplayShape;

/* Returns 1 only if the observed zero-optional-item subset consumes decoded
   bytes exactly. Assigns no gameplay meaning. out changes only on success. */
int replay_gtr2_probe(const uint8_t *decoded, size_t decoded_len, Gtr2ReplayShape *out);
