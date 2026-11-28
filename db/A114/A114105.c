/*
 * A114105  The sum of the next n terms of A114103.
 * https://oeis.org/A114105
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} lcm(n, n*(n-1)/2 + k) (the n-th group of n
 *            terms of A114103)
 * Range:     u8 n <= 4, u16 n <= 20, u32 n <= 36, u64 n <= 36, u128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A114105_gcd(seq_t x, seq_t y)
{
    while (y != (seq_t)0)
    {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;

    seq_t g = (seq_t)n;
    seq_t base = (g - 1) * g / 2;
    seq_t sum = 0;
    for (idx_t k = 1; k <= n; k++)
    {
        seq_t val = base + (seq_t)k;
        seq_t d = A114105_gcd(g, val);
        sum += (g / d) * val;
    }
    return sum;
}
