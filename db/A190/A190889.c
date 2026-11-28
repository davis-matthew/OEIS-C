/*
 * A190889  Positions of 2 in A190886.
 * https://oeis.org/A190889
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 such that A190886(m) = 2, where A190886(m) =
 *            floor(sqrt(125*m^2)) - 5*floor(sqrt(5*m^2)); found by linear
 *            search
 * Range:     u8 none, u16 n <= 5, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190889_isqrt(seq_t x)
{
    if (x == 0)
        return 0;
    seq_t t = x;
    seq_t z = 1;
    while (t > 0)
    {
        t >>= 2;
        z <<= 1;
    }
    for (;;)
    {
        seq_t y = (z + x / z) >> 1;
        if (y >= z)
            return z;
        z = y;
    }
}

seq_t a(idx_t n)
{
    idx_t m = 0;
    idx_t count = 0;
    while (count < n)
    {
        m++;
        seq_t sq = (seq_t)m * (seq_t)m;
        seq_t f5 = A190889_isqrt((seq_t)5 * sq);
        seq_t f125 = A190889_isqrt((seq_t)125 * sq);
        seq_t d = f125 - 5 * f5;
        if (d == 2)
            count++;
    }
    return (seq_t)m;
}
