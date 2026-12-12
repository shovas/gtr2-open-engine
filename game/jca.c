/* SPDX-License-Identifier: MPL-2.0 */
/* Copyright (c) 2026 retromodding90 and the Open-rFactor contributors */
/* The JCA (SimBin / Race 07 / GTR Evolution) container's reader (jca.h): whether a file is encrypted
   and how to read it. The Blowfish tables and the version keys it uses are in jca_tables_gpl2.c,
   which keeps wtcced's GPL-2.0-or-later (THIRD_PARTY_NOTICES.md). */

#include "jca.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

/* Tables/keys are kept as-is from wtcced (GPLv2) in jca_tables_gpl2.c. */
typedef struct { const unsigned char *key; size_t key_len; int keytable; int compressed; } JcaVersion;
extern const uint32_t jca_p_init[18];
extern const uint32_t jca_s_tables[3][1024];
extern const JcaVersion jca_versions[8];

#define JCA_MAGIC 0xFFFFB10Fu
#define JCA_XOR 0xEBu

typedef struct { uint32_t p[18]; uint32_t s[4][256]; } JcaBF;

static uint32_t bf_f(JcaBF *bf, uint32_t x)
{
    uint32_t a = (x >> 24) & 0xffu;
    uint32_t b = (x >> 16) & 0xffu;
    uint32_t c = (x >> 8) & 0xffu;
    uint32_t d = x & 0xffu;
    return ((bf->s[0][a] + bf->s[1][b]) ^ bf->s[2][c]) + bf->s[3][d];
}

static void bf_encipher(JcaBF *bf, uint32_t *l, uint32_t *r)
{
    uint32_t L = *l, R = *r;
    int i;
    for (i = 0; i < 16; i++) {
        L ^= bf->p[i];
        R ^= bf_f(bf, L);
        { uint32_t t = L; L = R; R = t; }
    }
    { uint32_t t = L; L = R; R = t; }
    R ^= bf->p[16];
    L ^= bf->p[17];
    *l = L; *r = R;
}

static void bf_decipher(JcaBF *bf, uint32_t *l, uint32_t *r)
{
    uint32_t L = *l, R = *r;
    int i;
    for (i = 17; i > 1; i--) {
        L ^= bf->p[i];
        R ^= bf_f(bf, L);
        { uint32_t t = L; L = R; R = t; }
    }
    { uint32_t t = L; L = R; R = t; }
    R ^= bf->p[1];
    L ^= bf->p[0];
    *l = L; *r = R;
}

static void bf_init(JcaBF *bf, const unsigned char *key, size_t key_len, int keytable)
{
    size_t i, j, k;
    uint32_t l = 0, r = 0;
    if (keytable < 0 || keytable > 2) keytable = 0;
    memcpy(bf->p, jca_p_init, sizeof(bf->p));
    for (i = 0; i < 4; i++) memcpy(bf->s[i], jca_s_tables[keytable] + i * 256, 256 * sizeof(uint32_t));
    j = 0;
    for (i = 0; i < 18; i++) {
        uint32_t data = 0;
        for (k = 0; k < 4; k++) { data = (data << 8) | key[j]; j = (j + 1) % key_len; }
        bf->p[i] ^= data;
    }
    for (i = 0; i < 18; i += 2) { bf_encipher(bf, &l, &r); bf->p[i] = l; bf->p[i+1] = r; }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 256; j += 2) { bf_encipher(bf, &l, &r); bf->s[i][j] = l; bf->s[i][j+1] = r; }
    }
}

static uint32_t rd32le(const unsigned char *p) { return (uint32_t)p[0] | ((uint32_t)p[1]<<8) | ((uint32_t)p[2]<<16) | ((uint32_t)p[3]<<24); }
static void wr32le(unsigned char *p, uint32_t v) { p[0]=(unsigned char)v; p[1]=(unsigned char)(v>>8); p[2]=(unsigned char)(v>>16); p[3]=(unsigned char)(v>>24); }

int jca_is_encrypted(const unsigned char *data, size_t size)
{
    return data && size >= 16 && rd32le(data) == JCA_MAGIC;
}

int jca_decrypt(const unsigned char *in, size_t in_size, unsigned char **out, size_t *out_size)
{
    uint32_t ver, data_size, zlen;
    const JcaVersion *v;
    size_t payload, padded;
    unsigned char *buf;
    JcaBF bf;
    size_t i;

    if (out) *out = NULL;
    if (out_size) *out_size = 0;
    if (!jca_is_encrypted(in, in_size)) return -1;
    ver = rd32le(in + 4);
    data_size = rd32le(in + 8);
    zlen = rd32le(in + 12);
    if (ver > 7) return -2;
    v = &jca_versions[ver];
    payload = in_size - 16;
    padded = (payload + 7u) & ~(size_t)7u;
    buf = (unsigned char *)malloc(padded ? padded : 8);
    if (!buf) return -3;
    memset(buf, 0, padded);
    memcpy(buf, in + 16, payload);

    bf_init(&bf, v->key, v->key_len, v->keytable);
    for (i = 0; i + 8 <= padded; i += 8) {
        uint32_t l = rd32le(buf + i);
        uint32_t r = rd32le(buf + i + 4);
        bf_decipher(&bf, &l, &r);
        wr32le(buf + i, l);
        wr32le(buf + i + 4, r);
    }

    if (v->compressed) {
        unsigned char *plain;
        uLongf dstlen;
        int zr;
        if (zlen == 0 || zlen > padded) { free(buf); return -4; }
        plain = (unsigned char *)malloc(data_size ? data_size : 1);
        if (!plain) { free(buf); return -3; }
        dstlen = (uLongf)data_size;
        zr = uncompress(plain, &dstlen, buf, (uLong)zlen);
        free(buf);
        if (zr != Z_OK) { free(plain); return -5; }
        for (i = 0; i < (size_t)dstlen; i++) plain[i] ^= (unsigned char)JCA_XOR;
        if (out) *out = plain; else free(plain);
        if (out_size) *out_size = (size_t)dstlen;
        return 0;
    } else {
        size_t n = data_size;
        if (n > padded) n = padded;
        for (i = 0; i < n; i++) buf[i] ^= (unsigned char)JCA_XOR;
        if (out) *out = buf;
        else free(buf);
        if (out_size) *out_size = n;
        if (!out) return 0;
        return 0;
    }
}

void jca_free(unsigned char *p) { free(p); }
