/*
 * A190485  Positions of 1 in A190483.
 * https://oeis.org/A190485
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190483(m) = 1, where A190483(m) =
 *            floor((2m+1)*sqrt(2)) - 2*floor(m*sqrt(2)) - 1; found by a
 *            linear scan
 * Range:     u8 n <= 2, u16 n <= 44, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190485_fsqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t A190485_A190483(seq_t m)
{
    seq_t f = A190485_fsqrt(m * m * 2);
    seq_t k = m * 2 + 1;
    seq_t g = A190485_fsqrt(k * k * 2);
    return g - f * 2 - 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    while (count < n)
    {
        m++;
        if (A190485_A190483(m) == 1)
            count++;
    }
    return m;
}
