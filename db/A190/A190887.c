/*
 * A190887  Positions of 0 in A190886.
 * https://oeis.org/A190887
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th zero of A190886, where A190886(m) =
 *            floor(5*m*sqrt(5)) - 5*floor(m*sqrt(5)); found by linear search
 *            over m
 * Range:     u8 none, u16 n <= 5, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190887_isqrt(seq_t x)
{
    if (x < 2)
        return x;
    seq_t lo = 1, hi = x / 2 + 1;
    while (lo < hi)
    {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= x / mid)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t count = 0;
    seq_t target = (seq_t)n;
    seq_t m = 0;
    while (count < target)
    {
        m++;
        seq_t sq = m * m;
        seq_t f5 = A190887_isqrt((seq_t)5 * sq);
        seq_t f125 = A190887_isqrt((seq_t)125 * sq);
        if (f125 == (seq_t)5 * f5)
            count++;
    }
    return m;
}
