/*
 * A191339  Positions of 2 in A191336.
 * https://oeis.org/A191339
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m of the n-th term equal to 2 in A191336, where
 *            A191336(m) = (floor(m*sqrt(3)) mod 2) + (floor(m*(3+sqrt(3))/2)
 *            mod 2); found by a linear search
 * Range:     u8 n <= 2, u16 n <= 38, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A191339_isqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    /* invariant: lo*lo <= x < hi*hi */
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

seq_t a(idx_t n)
{
    seq_t m = 0;
    idx_t count = 0;
    while (count < n)
    {
        m++;
        seq_t an = A191339_isqrt(m * m * (seq_t)3);
        seq_t bn = ((seq_t)3 * m + an) / (seq_t)2;
        if ((an & (seq_t)1) == (seq_t)1 && (bn & (seq_t)1) == (seq_t)1)
            count++;
    }
    return m;
}
