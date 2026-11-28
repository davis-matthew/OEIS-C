/*
 * A190553  Positions of 3 in A190549.
 * https://oeis.org/A190553
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190549(m) = 3, where A190549(m) =
 *            floor((4m+1)*sqrt(2)) - 4*floor(m*sqrt(2)) - 1 =
 *            floor(sqrt(2*(4m+1)^2)) - 4*floor(sqrt(2*m^2)) - 1. Computed by
 *            a linear scan over m
 * Range:     u8 n <= 1, u16 n <= 11, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190553_fsqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    /* invariant: lo*lo <= x < hi*hi once lo is valid; find the largest r with r*r <= x */
    while (hi - lo > 1)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid * mid <= x)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

static seq_t A190553_val(seq_t m)
{
    seq_t t = (seq_t)4 * m + 1;
    seq_t p1 = A190553_fsqrt((seq_t)2 * t * t);
    seq_t p2 = A190553_fsqrt((seq_t)2 * m * m);
    return p1 - (seq_t)4 * p2 - 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    while (count < n)
    {
        m++;
        if (A190553_val(m) == 3)
            count++;
    }
    return m;
}
