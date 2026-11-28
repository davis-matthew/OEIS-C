/*
 * A190679  Positions of 2 in A190676.
 * https://oeis.org/A190679
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor(3*k*sqrt(3)) - 3*floor(k*sqrt(3))
 *            = 2 (A190676(k) = 2); computed by a linear scan using exact
 *            integer square roots
 * Range:     u8 n <= 1, u16 n <= 17, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(sqrt(m*k^2)) by binary search, hi = 6k+1 > sqrt(27)*k */
static seq_t A190679_fsqrt(seq_t k, unsigned m)
{
    seq_t x = (seq_t)m * k * k;
    seq_t lo = 0, hi = 6 * k + 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi + 1) / 2;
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
    seq_t k = 0;
    for (;;)
    {
        k++;
        seq_t t1 = A190679_fsqrt(k, 27);
        seq_t t2 = A190679_fsqrt(k, 3);
        if (t1 - (seq_t)3 * t2 == 2)
        {
            count++;
            if (count == n)
                return k;
        }
    }
}
