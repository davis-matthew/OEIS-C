/*
 * A190554  Positions of 4 in A190549.
 * https://oeis.org/A190554
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190549(k) = 4, where A190549(k) =
 *            floor((4k+1)*sqrt(2)) - 4*floor(k*sqrt(2)) - 1, computed by a
 *            linear search using exact integer square roots
 * Range:     u8 n <= 27, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190554_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 0xFFFFFFFFULL;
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
        uint64_t t = 4 * k + 1;
        uint64_t p1 = A190554_isqrt(2 * t * t);
        uint64_t p2 = A190554_isqrt(2 * k * k);
        if (p1 - 4 * p2 - 1 == 4)
            count++;
    }
    return (seq_t)k;
}
