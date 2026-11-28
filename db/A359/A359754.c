/*
 * A359754  Positions of first appearances in the sequence of weighted sums of
 *          reversed prime indices (A318283).
 * https://oeis.org/A359754
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th first appearance of a value in
 *            A318283 (weighted sum of reversed prime indices); computed by
 *            scanning m = 1,2,... with a seen-value bitmap
 * Range:     u8 n <= 55, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint32_t *A359754_spf = NULL;
static uint32_t *A359754_pidx = NULL;
static uint64_t A359754_limit = 0;
static uint64_t A359754_m = 0;
static uint64_t *A359754_pos = NULL;
static size_t A359754_cnt = 0, A359754_cap = 0;
static unsigned char *A359754_seen = NULL;
static uint64_t A359754_seen_sz = 0;

static void A359754_rebuild(uint64_t lim)
{
    free(A359754_spf);
    free(A359754_pidx);
    A359754_spf = (uint32_t *)calloc((size_t)(lim + 1), sizeof(uint32_t));
    A359754_pidx = (uint32_t *)calloc((size_t)(lim + 1), sizeof(uint32_t));
    uint32_t c = 0;
    for (uint64_t i = 2; i <= lim; ++i) {
        if (A359754_spf[i] == 0) {
            A359754_spf[i] = (uint32_t)i;
            A359754_pidx[i] = ++c;
            if (i <= lim / i)
                for (uint64_t j = i * i; j <= lim; j += i)
                    if (A359754_spf[j] == 0) A359754_spf[j] = (uint32_t)i;
        }
    }
    A359754_limit = lim;
}

static void A359754_mark(uint64_t v, uint64_t m)
{
    if (v >= A359754_seen_sz) {
        uint64_t ns = A359754_seen_sz ? A359754_seen_sz : 1024;
        while (ns <= v) ns *= 2;
        A359754_seen = (unsigned char *)realloc(A359754_seen, (size_t)ns);
        memset(A359754_seen + A359754_seen_sz, 0, (size_t)(ns - A359754_seen_sz));
        A359754_seen_sz = ns;
    }
    if (!A359754_seen[v]) {
        A359754_seen[v] = 1;
        if (A359754_cnt == A359754_cap) {
            A359754_cap = A359754_cap ? A359754_cap * 2 : 256;
            A359754_pos = (uint64_t *)realloc(A359754_pos, A359754_cap * sizeof(uint64_t));
        }
        A359754_pos[A359754_cnt++] = m;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while ((uint64_t)A359754_cnt < (uint64_t)n) {
        uint64_t m = ++A359754_m;
        if (m > A359754_limit)
            A359754_rebuild(A359754_limit ? A359754_limit * 2 : 4096);
        uint32_t idx[64];
        size_t k = 0;
        uint64_t x = m;
        while (x > 1) {
            uint32_t p = A359754_spf[x];
            x /= p;
            if (k < 64) idx[k++] = A359754_pidx[p];
        }
        /* ascending order: position j (1-based) has weight k-j+1 */
        uint64_t v = 0;
        for (size_t j = 0; j < k; ++j)
            v += (uint64_t)(k - j) * idx[j];
        A359754_mark(v, m);
    }
    return (seq_t)A359754_pos[n - 1];
}
