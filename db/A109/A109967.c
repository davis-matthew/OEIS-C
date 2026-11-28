/*
 * A109967  First differences of A088670.
 * https://oeis.org/A109967
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = A088670(n+1) - A088670(n), where A088670(m) is the number
 *            of partitions of m into distinct decimal repdigits (subset-sum
 *            DP)
 * Range:     i8 n <= 102, i16 n <= 102, i32 n <= 102, i64 n <= 102,
 *            i128 n <= 102, big any n
 * Validated: partial, pass, 102 terms through n = 102 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n + 1;
    seq_t *dp = mem_new(seq_t, N + 1);
    if (!dp) return 0;
    dp[0] = 1;

    idx_t repunit = 1;
    while (repunit <= (idx_t)N) {
        for (int d = 1; d <= 9; ++d) {
            idx_t val = (idx_t)d * repunit;
            if (val > (idx_t)N) break;
            size_t w = (size_t)val;
            for (size_t s = N; s >= w; --s) {
                dp[s] += dp[s - w];
            }
        }
        repunit = repunit * 10 + 1;
    }

    seq_t result = dp[N] - dp[N - 1];
    mem_free(dp);
    return result;
}
