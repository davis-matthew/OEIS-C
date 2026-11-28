/*
 * A190771  Positions of 0 in A190770.
 * https://oeis.org/A190771
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the n-th k >= 1 with A190770(k) = 0, where A190770(k) =
 *            floor((3k+1)/sqrt(2)) - 3*floor(k/sqrt(2)); found by a linear
 *            scan
 * Range:     u8 none, u16 n <= 6, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* floor(sqrt(x)) by binary search, overflow-safe */
static seq_t A190771_fsqrt(seq_t x)
{
    if (x == 0) return 0;
    seq_t lo = 1, hi = 1;
    while (hi <= x / hi)
        hi <<= 1;
    /* invariant: lo*lo <= x < hi*hi */
    while (hi - lo > 1)
    {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid <= x / mid)
            lo = mid;
        else
            hi = mid;
    }
    return lo;
}

/* floor(x / sqrt(2)) = floor(floor(sqrt(2 x^2)) / 2) */
static seq_t A190771_fdiv(seq_t x)
{
    return A190771_fsqrt((seq_t)2 * x * x) / 2;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    while (count < n)
    {
        m++;
        seq_t hi = A190771_fdiv((seq_t)3 * m + 1);
        seq_t lo = (seq_t)3 * A190771_fdiv(m);
        if (hi == lo)
            count++;
    }
    return m;
}
