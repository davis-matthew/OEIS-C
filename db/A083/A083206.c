/*
 * A083206  a(n) is the number of ways of partitioning the divisors of n into
 *          two disjoint sets with equal sum.
 * https://oeis.org/A083206
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of subsets of the divisors of n that contain n and sum to
 *            sigma(n)/2 (each partition counted once, via the part holding n)
 * Range:     u8 n <= 179, u16 n <= 719, u32 n <= 2519, u64 n <= 15119,
 *            u128 n <= 101632, big any n
 * Validated: full, pass, 101632 terms through n = 101632 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* additions only: exact mod 2^w in fixed widths (no halving of a count) */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, divs[4096], c = 0, sigma = 0;
    for (uint64_t i = 1; i * i <= N; i++)
        if (N % i == 0) { divs[c++] = i; if (i != N / i) divs[c++] = N / i; }
    for (uint64_t i = 0; i < c; i++) sigma += divs[i];
    if (sigma & 1) return 0;
    uint64_t target = sigma / 2;
    if (target < N) return 0;
    target -= N;                               /* the part holding n */
    seq_t *dp = mem_new(seq_t, target + 1);
    dp[0] = 1;
    for (uint64_t k = 0; k < c; k++) {
        uint64_t d = divs[k];
        if (d == N) continue;
        for (uint64_t s = target; s >= d && s >= 1; s--) dp[s] += dp[s - d];
    }
    seq_t r = dp[target];
    mem_free(dp);
    return r;
}
