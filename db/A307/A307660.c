/*
 * A307660  E.g.f. A(x) satisfies: A(x) = exp(-x) * A(x^2)*A(x^3)*A(x^4)* ...
 *          *A(x^k)* ...
 * https://oeis.org/A307660
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(0) = 1; a(n) = -Sum_{k=1..n}
 *            A074206(k)*k!*binomial(n-1,k-1)*a(n-k), where A074206 counts
 *            ordered factorizations
 * Range:     i8 n <= 4, i16 n <= 7, i32 n <= 12, i64 n <= 19, i128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *av = NULL;
    static idx_t len = 0;
    static idx_t cap = 0;

    if (n < len)
        return av[n];

    if (cap < n + 1) {
        idx_t nc = cap ? cap : 16;
        while (nc < n + 1) nc *= 2;
        av = mem_resize(seq_t, av, nc);
        cap = nc;
    }

    /* A074206 values b[0..n]: b[1]=1, b[m] = sum_{d|m, d<m} b[d] */
    seq_t *b = mem_new(seq_t, n + 2);
    b[1] = 1;
    for (idx_t d = 1; d <= n; ++d) {
        for (idx_t m = 2 * d; m <= n; m += d)
            b[m] += b[d];
    }

    if (len == 0) {
        av[0] = 1;
        len = 1;
    }

    for (idx_t m = len; m <= n; ++m) {
        seq_t sum = 0;
        seq_t fact = 1;   /* k! */
        seq_t binom = 1;  /* C(m-1, k-1) */
        for (idx_t k = 1; k <= m; ++k) {
            if (k > 1) {
                binom = binom * ((seq_t)(m - 1) - (seq_t)(k - 2)) / (seq_t)(k - 1);
            }
            fact *= (seq_t)k;
            sum += b[k] * fact * binom * av[m - k];
        }
        av[m] = -sum;
    }
    len = n + 1;

    mem_free(b);
    return av[n];
}
