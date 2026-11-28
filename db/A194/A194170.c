/*
 * A194170  Partial sums of A194169.
 * https://oeis.org/A194170
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A194169(k), where A194169(k) =
 *            floor(sqrt(5)*k(k+1)/2) - Sum_{j=1..k} floor(sqrt(5)*j)
 * Range:     u8 n <= 3, u16 n <= 14, u32 n <= 241, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A194170_isqrt(seq_t x)
{
    seq_t res = 0;
    seq_t bit = 1;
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
        {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    seq_t sumFloor = 0;
    for (idx_t k = 1; k <= n; ++k)
    {
        seq_t kk = (seq_t)k;
        sumFloor += A194170_isqrt((seq_t)5 * kk * kk);
        seq_t N = kk * (kk + 1) / 2;
        seq_t T = A194170_isqrt((seq_t)5 * N * N);
        total += T - sumFloor;
    }
    return total;
}
