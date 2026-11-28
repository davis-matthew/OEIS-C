/*
 * A176468  A symmetrical triangle:q=3;c(n,q)=Product[1 - q^i, {i, 1,
 *          n}];t(n,m,q)=A060187(n,m)-c(n,q)/(c(m,q)*c(n-m,q))+1.
 * https://oeis.org/A176468
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, uned
 * Formula:   t(n,m) = A060187(n+1,m+1) - c(n)/(c(m)*c(n-m)) + 1,
 *            c(n)=Product_{i=1..n}(1-3^i); a(n) = n-th entry of triangle read
 *            by rows (row r has r+1 entries)
 * Range:     i8 n <= 15, i16 n <= 29, i32 n <= 39, i64 n <= 47, i128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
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
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t m = n - r * (r + 1) / 2;

    /* Eulerian numbers of type B: row N = r+1, column K = m+1 (1-indexed) */
    idx_t N = r + 1, K = m + 1;
    seq_t *prev = mem_new(seq_t, N + 2);
    seq_t *cur = mem_new(seq_t, N + 2);
    prev[1] = 1;
    for (idx_t i = 2; i <= N; ++i) {
        cur[1] = 1;
        cur[i] = 1;
        for (idx_t j = 2; j < i; ++j) {
            cur[j] = (seq_t)(2 * i - 2 * j + 1) * prev[j - 1]
                   + (seq_t)(2 * j - 1) * prev[j];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t E = prev[K];
    mem_free(prev);
    mem_free(cur);

    /* Gaussian binomial [r, m]_3 */
    seq_t *p3 = mem_new(seq_t, r + 2);
    p3[0] = 1;
    for (idx_t i = 1; i <= r; ++i) p3[i] = p3[i - 1] * 3;
    seq_t G = 1;
    for (idx_t j = 1; j <= m; ++j) {
        G = G * (p3[r - m + j] - 1) / (p3[j] - 1);
    }
    mem_free(p3);

    return E - G + 1;
}
