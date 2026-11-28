/*
 * A144887  Row sums of triangle A144886 (S1hat(4)).
 * https://oeis.org/A144887
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{partitions of n} Product_{parts k} (k+2)!/6;
 *            computed by DP, a(0)=1
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 11, u64 n <= 19, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *dp = mem_new(seq_t, N + 1);
    dp[0] = (seq_t)1;
    seq_t w = (seq_t)1;
    for (size_t k = 1; k <= N; k++) {
        if (k > 1) w = w * ((seq_t)k + (seq_t)2);
        for (size_t s = k; s <= N; s++)
            dp[s] += dp[s - k] * w;
    }
    seq_t r = dp[N];
    mem_free(dp);
    return r;
}
