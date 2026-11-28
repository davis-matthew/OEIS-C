/*
 * A049725  a(n) = Sum_{i=0..2n} (-1)^i * T(i,2n-i), array T as in A049723.
 * https://oeis.org/A049725
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..2n} (-1)^i * T(i,2n-i), where T(i,j) =
 *            Sum_{y=0..floor(sqrt(i^2+j^2))} (2*floor(sqrt(i^2+j^2-y^2))+1)
 *            (A049723)
 * Range:     u8 n <= 6, u16 n <= 39, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 39 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A049725_T(seq_t i, seq_t j)
{
    seq_t r2 = i * i + j * j;
    seq_t x = 0;
    while ((x + 1) * (x + 1) <= r2)
        x++;
    seq_t r = x;
    seq_t sum = 0;
    for (seq_t y = 0; y <= r; ++y)
    {
        seq_t rem = r2 - y * y;
        while (x * x > rem)
            x--;
        sum += (seq_t)2 * x + 1;
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    idx_t m = (idx_t)2 * n;
    for (idx_t i = 0; i <= m; ++i)
    {
        seq_t t = A049725_T((seq_t)i, (seq_t)(m - i));
        if (i & 1)
            neg += t;
        else
            pos += t;
    }
    return pos - neg;
}
