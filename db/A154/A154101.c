/*
 * A154101  Numbers n with property that A077116(n) is nonzero square.
 * https://oeis.org/A154101
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that k^3 - floor(sqrt(k^3))^2 is a
 *            nonzero perfect square (search)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 15, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A154101_isqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    /* answer in [hi/2, hi) */
    lo = hi >> 1;
    while (lo + 1 < hi)
    {
        seq_t mid = lo + ((hi - lo) >> 1);
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    for (;;)
    {
        m++;
        seq_t sm = (seq_t)m;
        seq_t cube = sm * sm * sm;
        seq_t s = A154101_isqrt(cube);
        seq_t r = cube - s * s;
        if (r == 0)
            continue;
        seq_t q = A154101_isqrt(r);
        if (q * q == r)
        {
            count++;
            if (count == n)
                return (seq_t)m;
        }
    }
}
