/*
 * A190702  Positions of 3 in A190698.
 * https://oeis.org/A190702
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the n-th k >= 1 with A190698(k) = 3, where A190698(k) =
 *            floor((4k+1)*sqrt(3)) - 4*floor(k*sqrt(3)) - 1; computed by a
 *            linear scan
 * Range:     u8 n <= 1, u16 n <= 10, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190702_isqrt(seq_t x)
{
    seq_t res = 0, bit = 1;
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

static seq_t A190702_f(seq_t k)
{
    /* floor(k*sqrt(3)) */
    return A190702_isqrt(3 * k * k);
}

static seq_t A190698_a(seq_t k)
{
    seq_t s1 = A190702_f(4 * k + 1);
    seq_t s2 = A190702_f(k);
    return s1 - 4 * s2 - 1;
}

seq_t a(idx_t n)
{
    seq_t count = 0;
    seq_t k = 0;
    seq_t target = (seq_t)n;
    while (count < target)
    {
        k++;
        if (A190698_a(k) == 3)
            count++;
    }
    return k;
}
