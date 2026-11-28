/*
 * A188293  Positions of 1 in A188291; complement of A188292.
 * https://oeis.org/A188293
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188291(m) = 1, where A188291(m) =
 *            floor((m+5)*sqrt(5)) - floor(m*sqrt(5)) - 11; found by a linear
 *            scan
 * Range:     u8 none, u16 n <= 19, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline seq_t A188293_floor_sqrt(seq_t x)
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

static inline int A188293_ind(seq_t m)
{
    seq_t m5 = m + (seq_t)5;
    seq_t a1 = A188293_floor_sqrt((seq_t)5 * m * m);
    seq_t a2 = A188293_floor_sqrt((seq_t)5 * m5 * m5);
    return (a2 - a1 - (seq_t)11) == (seq_t)1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    while (count < n)
    {
        m++;
        if (A188293_ind(m))
            count++;
    }
    return m;
}
