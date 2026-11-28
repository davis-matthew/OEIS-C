/*
 * A399117  Expansion of e.g.f. 1/(cosh(x) - x*cosh(x)^4).
 * https://oeis.org/A399117
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=0..n-1} binomial(n,k)*a(k)*b(n-k), b(n)
 *            = n*A092812((n-1)/2) for odd n, b(n) = -1 for even n
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 17, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A092812_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)4;
    if (n == 2) return (seq_t)40;
    seq_t prev2 = (seq_t)4;
    seq_t prev1 = (seq_t)40;
    seq_t cur;
    for (idx_t i = 3; i <= n; ++i) {
        cur = prev1 * (seq_t)20 - prev2 * (seq_t)64;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    long long N = (long long)n;
    seq_t *av = mem_new(seq_t, N + 1);
    seq_t *row = mem_new(seq_t, N + 1);
    seq_t *bo = mem_new(seq_t, N + 1);
    for (long long j = 1; j <= N; j += 2) {
        bo[j] = (seq_t)j * A092812_a((idx_t)((j - 1) / 2));
    }
    av[0] = (seq_t)1;
    row[0] = (seq_t)1;
    for (long long m = 1; m <= N; ++m) {
        for (long long j = m; j >= 1; --j) {
            row[j] = row[j] + row[j - 1];
        }
        seq_t pos = (seq_t)0, neg = (seq_t)0;
        for (long long k = 0; k < m; ++k) {
            long long d = m - k;
            seq_t t = row[k] * av[k];
            if (d & 1) pos += t * bo[d];
            else neg += t;
        }
        av[m] = pos - neg;
    }
    seq_t res = av[N];
    mem_free(av);
    mem_free(row);
    mem_free(bo);
    return res;
}
