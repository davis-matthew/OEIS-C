/*
 * A355405  Inverse permutation to A269838.
 * https://oeis.org/A355405
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index at which n appears in A269838 (a(1)=1; at block k,
 *            each earlier term in index order gets a child, the smallest
 *            unused multiple, at index parent + 2^k). Computed by simulating
 *            A269838 restricted to values <= M and rebuilding each index from
 *            its path of block numbers
 * Range:     u8 n <= 22, u16 n <= 58, u32 n <= 136, u64 n <= 312,
 *            u128 n <= 726, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t A355405_M = 0;
static uint32_t *A355405_node_of = 0;
static uint32_t *A355405_par = 0;
static uint32_t *A355405_blk = 0;

static void A355405_simulate(idx_t M)
{
    free(A355405_node_of);
    free(A355405_par);
    free(A355405_blk);
    size_t sz = (size_t)M + 2;
    A355405_node_of = (uint32_t *)calloc(sz, sizeof(uint32_t));
    A355405_par = (uint32_t *)calloc(sz, sizeof(uint32_t));
    A355405_blk = (uint32_t *)calloc(sz, sizeof(uint32_t));
    uint64_t *val = (uint64_t *)calloc(sz, sizeof(uint64_t));
    uint64_t *mult = (uint64_t *)calloc(sz, sizeof(uint64_t));
    unsigned char *used = (unsigned char *)calloc(sz, 1);
    uint32_t *L = (uint32_t *)calloc(sz, sizeof(uint32_t));
    uint32_t *L2 = (uint32_t *)calloc(sz, sizeof(uint32_t));
    uint32_t *ch = (uint32_t *)calloc(sz, sizeof(uint32_t));

    uint32_t cnt = 1;
    val[0] = 1;
    mult[0] = 1;
    used[1] = 1;
    A355405_node_of[1] = 0;
    A355405_par[0] = 0;
    A355405_blk[0] = 0;
    size_t Lsize = 1;
    L[0] = 0;

    for (uint32_t k = 0; Lsize > 0; k++) {
        size_t alive = 0, nch = 0;
        for (size_t t = 0; t < Lsize; t++) {
            uint32_t u = L[t];
            uint64_t v = val[u];
            uint64_t m = mult[u];
            while (v * m <= (uint64_t)M && used[v * m]) m++;
            mult[u] = m;
            if (v * m > (uint64_t)M) continue; /* no unused multiple <= M left */
            uint64_t w = v * m;
            used[w] = 1;
            uint32_t c = cnt++;
            val[c] = w;
            mult[c] = 1;
            A355405_par[c] = u;
            A355405_blk[c] = k;
            A355405_node_of[w] = c;
            L2[alive++] = u;
            ch[nch++] = c;
        }
        for (size_t t = 0; t < nch; t++) L2[alive + t] = ch[t];
        Lsize = alive + nch;
        uint32_t *tmp = L;
        L = L2;
        L2 = tmp;
    }

    free(val);
    free(mult);
    free(used);
    free(L);
    free(L2);
    free(ch);
    A355405_M = M;
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    if (n > A355405_M) {
        idx_t M = A355405_M * 2;
        if (M < n) M = n;
        if (M < 1024) M = 1024;
        A355405_simulate(M);
    }
    uint32_t node = A355405_node_of[n];
    /* collect block numbers along path to root (strictly decreasing) */
    size_t len = 0, cap = 64;
    uint32_t *bl = (uint32_t *)malloc(cap * sizeof(uint32_t));
    while (node != 0) {
        if (len == cap) {
            cap *= 2;
            bl = (uint32_t *)realloc(bl, cap * sizeof(uint32_t));
        }
        bl[len++] = A355405_blk[node];
        node = A355405_par[node];
    }
    seq_t r = (seq_t)0;
    if (len > 0) {
        r = (seq_t)1;
        uint32_t prev = bl[0];
        for (size_t t = 1; t < len; t++) {
            uint32_t b = bl[t];
            for (uint32_t s = 0; s < prev - b; s++) r *= 2;
            r += 1;
            prev = b;
        }
        for (uint32_t s = 0; s < prev; s++) r *= 2;
    }
    free(bl);
    return r + 1;
}
