/*
 * A357492  Inverse permutation to A357491.
 * https://oeis.org/A357492
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A357491(k) = n, i.e. the inverse permutation
 *            of A357491; computed by building the inventory table rows
 *            (doubling length) and locating n among the distinct values in
 *            order of first appearance
 * Range:     u8 n <= 255, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static size_t *A357492_dist = NULL;
static size_t A357492_cnt = 0;
static size_t A357492_L = 0;

static void A357492_build(size_t L)
{
    size_t *flat = (size_t *)calloc(L, sizeof(size_t));
    size_t len = 1;
    if (!flat) abort();
    flat[0] = 0;
    while (len < L) {
        size_t *cnt = (size_t *)calloc(len, sizeof(size_t));
        size_t *off = (size_t *)calloc(len, sizeof(size_t));
        size_t i, v;
        if (!cnt || !off) abort();
        for (i = 0; i < len; ++i) cnt[flat[i]]++;
        for (v = 1; v < len; ++v) off[v] = off[v - 1] + cnt[v - 1];
        for (i = 0; i < len; ++i) {
            size_t val = flat[i];
            flat[len + off[val]] = i;
            off[val]++;
        }
        len *= 2;
        free(cnt);
        free(off);
    }
    {
        unsigned char *seen = (unsigned char *)calloc(L, 1);
        size_t *d = (size_t *)malloc(L * sizeof(size_t));
        size_t c = 0, i;
        if (!seen || !d) abort();
        for (i = 0; i < L; ++i) {
            size_t val = flat[i];
            if (!seen[val]) {
                seen[val] = 1;
                d[c++] = val;
            }
        }
        free(seen);
        free(A357492_dist);
        A357492_dist = d;
        A357492_cnt = c;
        A357492_L = L;
    }
    free(flat);
}

static int A357492_find(size_t v, size_t *pos)
{
    size_t i;
    for (i = 0; i < A357492_cnt; ++i) {
        if (A357492_dist[i] == v) {
            *pos = i;
            return 1;
        }
    }
    return 0;
}

seq_t a(idx_t n)
{
    size_t pos = 0;
    size_t L = A357492_L ? A357492_L : 2;
    if (A357492_cnt && A357492_find((size_t)n, &pos)) return (seq_t)pos;
    for (;;) {
        L *= 2;
        if (L > ((size_t)1 << 28)) abort();
        A357492_build(L);
        if (A357492_find((size_t)n, &pos)) return (seq_t)pos;
    }
}
