/*
 * A190697  Positions of 3 in A190693.
 * https://oeis.org/A190697
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 3 in A190693, where A190693(k) =
 *            floor(4*k*sqrt(3)) - 4*floor(k*sqrt(3)); found by a linear scan
 *            over k
 * Range:     u8 n <= 63, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190697_isqrt(uint64_t x, uint64_t hi_bound)
{
    uint64_t lo = 0, hi = hi_bound; /* answer in [lo, hi] */
    while (lo < hi)
    {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    while (count < (uint64_t)n)
    {
        k++;
        uint64_t u1 = A190697_isqrt(3ULL * k * k, 2 * k + 1);
        uint64_t u2 = A190697_isqrt(48ULL * k * k, 7 * k + 1);
        if (u2 - 4 * u1 == 3)
            count++;
    }
    return (seq_t)k;
}
