/*
 * A226182  a(n) is the smallest integer k >= 2 such that the number of
 *          divisors d>1 of n + k with k|n + d equals A225867(n).
 * https://oeis.org/A226182
 *
 * Offset:    6    (a(6) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>=2 with #{d>1: d|n+k, k|n+d} = A225867(n) = max
 *            over 2<=k<=(n-2)/2; computed by direct search
 * Range:     u8 n <= 3005, u16 n <= 3005, u32 n <= 3005, u64 n <= 3005,
 *            u128 n <= 3005, big any n
 * Validated: full, pass, 3000 terms through n = 3005 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A226182_count(idx_t n, idx_t k)
{
    idx_t m = n + k;
    idx_t count = 0;
    for (idx_t d = 1; d * d <= m; ++d)
    {
        if (m % d == 0)
        {
            idx_t d2 = m / d;
            if (d > 1 && (n + d) % k == 0) ++count;
            if (d2 != d && d2 > 1 && (n + d2) % k == 0) ++count;
        }
    }
    return count;
}

seq_t a(idx_t n)
{
    if (n < 6) return 0;
    idx_t max_k = (n - 2) / 2;
    idx_t best = 0;
    idx_t best_k = 2;
    for (idx_t k = 2; k <= max_k; ++k)
    {
        idx_t c = A226182_count(n, k);
        if (c > best)
        {
            best = c;
            best_k = k;
        }
    }
    return (seq_t)best_k;
}
