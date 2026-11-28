/*
 * A190546  Positions of 1 in A190544.
 * https://oeis.org/A190546
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(4*m*sqrt(2)) - 4*floor(m*sqrt(2))
 *            = 1 (A190544(m)=1); found by scanning m upward
 * Range:     u8 n <= 1, u16 n <= 12, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190546_isqrt(seq_t x)
{
    seq_t res = 0, bit = 1;
    if (x == 0) return 0;
    while (bit <= (x >> 2))
        bit <<= 2;
    while (bit != 0)
    {
        if (x >= res + bit)
        {
            x -= res + bit;
            res = (res >> 1) + bit;
        }
        else
            res >>= 1;
        bit >>= 2;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t count = 0;
    seq_t m = 0;
    seq_t target = (seq_t)n;
    while (count < target)
    {
        m++;
        seq_t f1 = A190546_isqrt((seq_t)2 * m * m);
        seq_t f4 = A190546_isqrt((seq_t)32 * m * m);
        if (f4 - (seq_t)4 * f1 == 1)
            count++;
    }
    return m;
}
