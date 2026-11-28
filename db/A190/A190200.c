/*
 * A190200  Positions of 1 in A190198; complement of A190199.
 * https://oeis.org/A190200
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A190198, where A190198(m) =
 *            floor(m*u+m*v)-floor(m*u)-floor(m*v), u=sqrt(3), v=1/u. Found by
 *            a linear scan
 * Range:     u8 n <= 1, u16 n <= 18, u32 n <= 2365, u64 n <= 5550,
 *            u128 n <= 5550, big any n
 * Validated: full, pass, 5550 terms through n = 5550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline seq_t A190198_floor_sqrt(seq_t x)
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

static inline seq_t A190198_a(idx_t n)
{
    seq_t nn = (seq_t)n;
    seq_t s = A190198_floor_sqrt((seq_t)3 * nn * nn);
    seq_t r = s / 3;
    seq_t t = A190198_floor_sqrt((seq_t)48 * nn * nn) / 3;
    return t - s - r;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        if (A190198_a(m) == (seq_t)1)
            count++;
    }
    return (seq_t)m;
}
