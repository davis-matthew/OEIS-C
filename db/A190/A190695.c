/*
 * A190695  Positions of 1's in A190693.
 * https://oeis.org/A190695
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with floor(4*k*sqrt(3)) - 4*floor(k*sqrt(3))
 *            = 1 (search by exact integer square roots)
 * Range:     u8 n <= 1, u16 n <= 9, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190695_isqrt(seq_t x)
{
    seq_t res = 0, bit = 1;
    if (x == 0) return 0;
    while (bit <= x / 4)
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
    idx_t count = 0;
    seq_t k = 0;
    while (count < n)
    {
        k++;
        seq_t u1 = A190695_isqrt(k * k * (seq_t)3);
        seq_t u2 = A190695_isqrt(k * k * (seq_t)48);
        if (u2 - u1 * (seq_t)4 == 1)
            count++;
    }
    return k;
}
