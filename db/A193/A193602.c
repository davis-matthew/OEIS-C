/*
 * A193602  Augmentation of the triangle A122366. See Comments.
 * https://oeis.org/A193602
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   q(0,x)=1; q(n,x) = Sum_{j=0..n-1} [x^j]q(n-1,x) * x^j *
 *            p(n-j,x), where p(m,x) = Sum_{k=0..m} binomial(2m+1,k) x^k
 *            (A122366 rows); a(n) is the flattened triangle of coefficients
 *            of q(r,x)
 * Range:     u8 n <= 12, u16 n <= 25, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 43 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t kk = n - r * (r + 1) / 2;

    size_t R = (size_t)r;
    size_t tot = (R + 1) * (R + 2) / 2;
    seq_t *P = mem_new(seq_t, tot);
    seq_t *cur = mem_new(seq_t, R + 2);
    seq_t *nxt = mem_new(seq_t, R + 2);

    /* rows of A122366: P[m*(m+1)/2 + k] = binomial(2m+1, k) */
    for (size_t m = 0; m <= R; ++m) {
        seq_t *row = P + m * (m + 1) / 2;
        row[0] = 1;
        for (size_t k = 0; k < m; ++k)
            row[k + 1] = row[k] * (seq_t)(2 * m + 1 - k) / (seq_t)(k + 1);
    }

    cur[0] = 1;
    for (size_t m = 1; m <= R; ++m) {
        for (size_t t = 0; t <= m; ++t)
            nxt[t] = 0;
        for (size_t j = 0; j < m; ++j) {
            seq_t *row = P + (m - j) * (m - j + 1) / 2;
            for (size_t t = 0; t <= m - j; ++t)
                nxt[j + t] += cur[j] * row[t];
        }
        for (size_t t = 0; t <= m; ++t)
            cur[t] = nxt[t];
    }

    seq_t res = cur[(size_t)kk];
    mem_free(P);
    mem_free(cur);
    mem_free(nxt);
    return res;
}
