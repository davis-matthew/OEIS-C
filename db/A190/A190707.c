/*
 * A190707  Positions of 2 in A190704.
 * https://oeis.org/A190707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that A190704(k) = 2, where A190704(k) =
 *            floor((4k+2)*sqrt(3)) - 4*floor(k*sqrt(3)) - 3 (found by search)
 * Range:     u8 none, u16 n <= 9, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190707_floor_sqrt(seq_t x)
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

static seq_t A190707_A190704_a(idx_t k)
{
    seq_t ks = (seq_t)k;
    seq_t fn = A190707_floor_sqrt((seq_t)3 * ks * ks);
    seq_t t = (seq_t)4 * ks + (seq_t)2;
    seq_t ft = A190707_floor_sqrt((seq_t)3 * t * t);
    return ft - (seq_t)4 * fn - (seq_t)3;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n)
    {
        k++;
        if (A190707_A190704_a(k) == (seq_t)2)
            count++;
    }
    return (seq_t)k;
}
