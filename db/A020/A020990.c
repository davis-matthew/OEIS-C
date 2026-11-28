/*
 * A020990  a(n) = Sum_{k=0..n} (-1)^k*A020985(k).
 * https://oeis.org/A020990
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (-1)^k*A020985(k), where
 *            A020985(0)=A020985(1)=1, A020985(2n)=A020985(n),
 *            A020985(2n+1)=A020985(n)*(-1)^n
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A020985_a(idx_t n)
{
    int sign = 1;
    while (n > 1)
    {
        if ((n & 1) && ((n >> 1) & 1))
            sign = -sign;
        n >>= 1;
    }
    return sign;
}

seq_t a(idx_t n)
{
    idx_t pos = 0, neg = 0;
    for (idx_t k = 0; k <= n; k++)
    {
        int s = A020985_a(k);
        if (k & 1)
            s = -s;
        if (s > 0)
            pos++;
        else
            neg++;
    }
    return (seq_t)pos - (seq_t)neg;
}
