/*
 * A190565  Positions of 3 in A190561.
 * https://oeis.org/A190565
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index m >= 1 with A190561(m) = 3, where A190561(m) =
 *            floor((4m+3)*sqrt(2)) - 4*floor(m*sqrt(2)) - 4; found by a
 *            linear search
 * Range:     u8 n <= 63, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190565_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 4294967296ULL; /* answer in [0, 2^32] */
    while (lo < hi)
    {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= 4294967295ULL && mid * mid <= x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

static int64_t A190565_val(uint64_t m)
{
    uint64_t t = 4 * m + 3;
    int64_t first = (int64_t)A190565_isqrt(2 * t * t);
    int64_t second = (int64_t)A190565_isqrt(2 * m * m);
    return first - 4 * second - 4;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n)
    {
        m++;
        if (A190565_val(m) == 3)
            count++;
    }
    return (seq_t)m;
}
