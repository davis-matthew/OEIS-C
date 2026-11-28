/*
 * A190708  Positions of 3 in A190704.
 * https://oeis.org/A190708
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 3 in A190704, where A190704(m) =
 *            floor((4m+2)*sqrt(3)) - 4*floor(m*sqrt(3)) - 3. Computed by
 *            scanning m = 1, 2, ... and counting the m with A190704(m) = 3
 * Range:     u8 n <= 1, u16 n <= 9, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190708_fsqrt(seq_t x)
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

static seq_t A190708_A190704(seq_t m)
{
    seq_t f1 = A190708_fsqrt((seq_t)3 * m * m);
    seq_t t = (seq_t)4 * m + (seq_t)2;
    seq_t f2 = A190708_fsqrt((seq_t)3 * t * t);
    return f2 - (seq_t)4 * f1 - (seq_t)3;
}

seq_t a(idx_t n)
{
    seq_t m = 0;
    idx_t count = 0;
    while (count < n)
    {
        m++;
        if (A190708_A190704(m) == (seq_t)3)
            count++;
    }
    return m;
}
