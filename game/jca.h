/* SPDX-License-Identifier: MPL-2.0 */
/* Copyright (c) 2026 retromodding90 and the Open-rFactor contributors */
/* JCA (SimBin/Race07/GTR Evo) container detection and decryption (jca.c): is this file encrypted,
 * and how to read it. The format is documented publicly (magic 0xFFFFB10F, version, data_size, zlen,
 * Blowfish-encrypted payload, XOR 0xEB, optional zlib). This implementation is written for Open-GTR2;
 * the key/S-box table data is in game/jca_tables_gpl2.c (GPLv2, from wtcced by Luigi Auriemma) and
 * is kept as-is. */
#ifndef ORF_JCA_H
#define ORF_JCA_H
#include <stddef.h>
int jca_is_encrypted(const unsigned char *data, size_t size);
int jca_decrypt(const unsigned char *in, size_t in_size, unsigned char **out, size_t *out_size);
void jca_free(unsigned char *p);
#endif
