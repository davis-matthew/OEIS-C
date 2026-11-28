/*
 * A190703  Positions of 4 in A190698.
 * https://oeis.org/A190703
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th index m >= 1 with A190698(m) = 4, where A190698(m) =
 *            floor((4m+1)*sqrt(3)) - 4*floor(m*sqrt(3)) - 1; found by linear
 *            scan using exact integer square roots
 * Range:     u8 none, u16 n <= 7, u32 n <= 867, u64 n <= 1000, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190703_isqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    /* invariant: lo*lo <= x < hi*hi */
    while (hi - lo > 1)
    {
        seq_t mid = lo + ((hi - lo) >> 1);
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

static seq_t A190703_A190698(seq_t m)
{
    seq_t t = m * 4 + 1;
    seq_t s1 = A190703_isqrt(3 * t * t);
    seq_t s2 = A190703_isqrt(3 * m * m);
    return s1 - 4 * s2 - 1;
}

seq_t a(idx_t n)
{
    seq_t count = 0;
    seq_t m = 0;
    seq_t target = (seq_t)n;
    while (count < target)
    {
        m++;
        if (A190703_A190698(m) == 4)
            count++;
    }
    return m;
}
