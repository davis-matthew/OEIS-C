/*
 * A156079  a(n) = #{1 <= k <= ceiling(n/2) : A000002(2k) = 2}.
 * https://oeis.org/A156079
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{1 <= k <= ceiling(n/2) : A000002(2k) = 2}; computed by
 *            generating the Kolakoski sequence and keeping prefix counts
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *k156079_buf = NULL;
static uint64_t *k156079_cnt = NULL;
static uint64_t k156079_cap = 0;
static uint64_t k156079_len = 0;
static uint64_t k156079_run = 0;
static uint64_t k156079_clen = 0;

static int k156079_ensure(uint64_t need)
{
    if (need + 4 > k156079_cap) {
        uint64_t nc = k156079_cap ? k156079_cap : 64;
        unsigned char *nb;
        uint64_t *ncnt;
        while (nc < need + 4) nc *= 2;
        nb = (unsigned char *)realloc(k156079_buf, (size_t)nc);
        if (!nb) return 0;
        k156079_buf = nb;
        ncnt = (uint64_t *)realloc(k156079_cnt, (size_t)(nc / 2 + 2) * sizeof(uint64_t));
        if (!ncnt) return 0;
        k156079_cnt = ncnt;
        k156079_cap = nc;
    }
    return 1;
}

seq_t a(idx_t n)
{
    uint64_t m, need;
    if (n < 1) return (seq_t)0;
    m = ((uint64_t)n + 1) / 2;
    need = 2 * m;
    if (!k156079_ensure(need + 2)) return (seq_t)0;
    if (k156079_len == 0) {
        k156079_buf[1] = 1;
        k156079_buf[2] = 2;
        k156079_buf[3] = 2;
        k156079_len = 3;
        k156079_run = 3;
        k156079_cnt[0] = 0;
        k156079_clen = 0;
    }
    while (k156079_len < need) {
        unsigned char v = (unsigned char)((k156079_run & 1) ? 1 : 2);
        unsigned char L = k156079_buf[k156079_run];
        unsigned char j;
        if (!k156079_ensure(k156079_len + 2)) return (seq_t)0;
        for (j = 0; j < L; j++)
            k156079_buf[++k156079_len] = v;
        k156079_run++;
    }
    while (k156079_clen < m) {
        uint64_t k = k156079_clen + 1;
        k156079_cnt[k] = k156079_cnt[k - 1] + (k156079_buf[2 * k] == 2 ? 1 : 0);
        k156079_clen = k;
    }
    return (seq_t)k156079_cnt[m];
}
