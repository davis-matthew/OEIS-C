/*
 * A190558  Positions of 2 in A190555.
 * https://oeis.org/A190558
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190555(k) = 2, where A190555(k) =
 *            floor((4k+2)*sqrt(2)) - 4*floor(k*sqrt(2)) - 2; found by a
 *            linear scan over k
 * Range:     u8 n <= 1, u16 n <= 11, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190558_fsqrt(seq_t x)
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

static seq_t A190558_A190555(seq_t k)
{
    seq_t nb = A190558_fsqrt((seq_t)2 * k * k);
    seq_t t = (seq_t)4 * k + (seq_t)2;
    seq_t nt = A190558_fsqrt((seq_t)2 * t * t);
    return nt - (seq_t)4 * nb - (seq_t)2;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 0;
    while (count < n)
    {
        k++;
        if (A190558_A190555(k) == (seq_t)2)
            count++;
    }
    return k;
}
