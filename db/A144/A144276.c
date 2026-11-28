/*
 * A144276  Row sums of triangle A144275 (called S2hat(-2)).
 * https://oeis.org/A144276
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{partitions of n} Product_{parts k} f(k), where f(1)
 *            = 1, f(k) = (3k-4)*f(k-1) for k >= 2 (f(k) = Product_{t=2..k}
 *            (3t-4)); computed by an unbounded-knapsack DP over part sizes
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t *p = mem_new(seq_t, (size_t)n + 1);
    if (!p) exit(1);
    p[0] = (seq_t)1;
    seq_t f = (seq_t)1;
    for (idx_t k = 1; k <= n; ++k)
    {
        if (k >= 2) f = f * ((seq_t)3 * (seq_t)k - (seq_t)4);
        for (idx_t m = k; m <= n; ++m)
            p[m] += f * p[m - k];
    }
    seq_t r = p[n];
    mem_free(p);
    return r;
}
