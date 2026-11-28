/*
 * A193606  Augmentation of the triangle A193605. See Comments.
 * https://oeis.org/A193606
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = Q(r,c) with r = floor((sqrt(8n+1)-1)/2), c = n -
 *            r(r+1)/2, where Q(0,0) = 1 and Q(m,k) = Sum_{j=0..min(k,m-1)}
 *            Q(m-1,j) * P(m-j,k-j) for m >= 1. P(m,c) = Sum_{i=0..c}
 *            (c-i+1)*binomial(m,i) is the triangle A193605. This is the
 *            augmentation of A193605 (row polynomial q_m = Sum_j Q(m-1,j)
 *            x^j...
 * Range:     u8 n <= 12, u16 n <= 26, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= (size_t)n) r++;
    size_t k = (size_t)n - r * (r + 1) / 2;
    size_t W = r + 1;

    seq_t *B = mem_new(seq_t, W * W);
    seq_t *P = mem_new(seq_t, W * W);
    for (size_t m = 0; m <= r; ++m) {
        B[m * W] = 1;
        for (size_t c = 1; c <= m; ++c) {
            seq_t v = B[(m - 1) * W + c - 1];
            if (c <= m - 1) v += B[(m - 1) * W + c];
            B[m * W + c] = v;
        }
        seq_t s1 = 0, s2 = 0;
        for (size_t c = 0; c <= m; ++c) {
            s1 += B[m * W + c];
            s2 += s1;
            P[m * W + c] = s2;
        }
    }

    seq_t *prev = mem_new(seq_t, W);
    seq_t *cur = mem_new(seq_t, W);
    prev[0] = 1;
    for (size_t row = 1; row <= r; ++row) {
        for (size_t kk = 0; kk <= row; ++kk) {
            seq_t sum = 0;
            size_t jm = (kk < row - 1) ? kk : (row - 1);
            for (size_t j = 0; j <= jm; ++j)
                sum += prev[j] * P[(row - j) * W + (kk - j)];
            cur[kk] = sum;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[k];
    mem_free(B);
    mem_free(P);
    mem_free(prev);
    mem_free(cur);
    return res;
}
