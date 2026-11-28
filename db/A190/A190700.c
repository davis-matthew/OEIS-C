/*
 * A190700  Positions of 1 in A190698.
 * https://oeis.org/A190700
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th index m with A190698(m) = 1, where A190698(m) =
 *            floor((4m+1)*sqrt(3)) - 4*floor(m*sqrt(3)) - 1; found by linear
 *            search
 * Range:     u8 n <= 63, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190700_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 0xFFFFFFFFULL; /* floor sqrt <= hi */
    while (lo < hi) {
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
    idx_t count = 0;
    uint64_t k = 0;
    while (count < n) {
        k++;
        uint64_t t = 4 * k + 1;
        uint64_t s1 = A190700_isqrt(3 * t * t);
        uint64_t s2 = A190700_isqrt(3 * k * k);
        if (s1 - 4 * s2 - 1 == 1)
            count++;
    }
    return (seq_t)k;
}
