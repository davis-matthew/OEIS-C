/*
 * A144281  Row sums of triangle A144280 (called S2hat(-3)).
 * https://oeis.org/A144281
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{m=1..n} A144280(n,m) = sum over partitions of n of
 *            the product of w(part), where w(s) = Product_{k=1..s-1} (4k-1);
 *            computed by a coin-change DP, f(0)=1
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 15, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *f = mem_new(seq_t, N + 1);
    seq_t *w = mem_new(seq_t, N + 1);
    if (!f || !w) {
        if (f) mem_free(f);
        if (w) mem_free(w);
        return (seq_t)0;
    }
    w[1] = (seq_t)1;
    for (size_t s = 2; s <= N; ++s)
        w[s] = w[s - 1] * ((seq_t)4 * (seq_t)(s - 1) - (seq_t)1);
    f[0] = (seq_t)1;
    for (size_t s = 1; s <= N; ++s) {
        seq_t ws = w[s];
        for (size_t i = s; i <= N; ++i)
            f[i] += f[i - s] * ws;
    }
    seq_t r = f[N];
    mem_free(f);
    mem_free(w);
    return r;
}
