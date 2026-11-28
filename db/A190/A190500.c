/*
 * A190500  Positions of 3 in A190496.
 * https://oeis.org/A190500
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190496(k) = 3, where A190496(k) =
 *            floor((3k+2)*sqrt(2)) - 3*floor(k*sqrt(2)) - 2; found by a
 *            linear search
 * Range:     u8 n <= 1, u16 n <= 16, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* Floor square root by binary search */
static seq_t A190500_fsqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    /* invariant: lo*lo <= x < hi*hi (lo = hi/2 or 0) */
    if (hi > 1)
        lo = hi >> 1;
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

static seq_t A190500_A190496(seq_t k)
{
    seq_t m = (seq_t)3 * k + (seq_t)2;
    seq_t fk = A190500_fsqrt((seq_t)2 * k * k);
    seq_t fm = A190500_fsqrt((seq_t)2 * m * m);
    return fm - (seq_t)3 * fk - (seq_t)2;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 0;
    while (count < n)
    {
        k++;
        if (A190500_A190496(k) == (seq_t)3)
            count++;
    }
    return k;
}
