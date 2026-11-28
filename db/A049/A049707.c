/*
 * A049707  a(n) = T(n,n+3), array T as in A049704.
 * https://oeis.org/A049707
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+3) with T(i,j) = 1 + Sum_{q=1..i}
 *            #{1<=p<=floor(j*(i-q)/i) : gcd(p,q)=1} for i>0; T(0,j)=1 (j>0);
 *            a(0)=1
 * Range:     u8 n <= 27, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A049707_gcd(idx_t x, idx_t y)
{
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t i = n, j = n + 3;
    if (i == 0) return (seq_t)1;
    seq_t count = 1; /* horizontal slope */
    for (idx_t q = 1; q <= i; ++q) {
        idx_t maxP = (j * (i - q)) / i;
        for (idx_t p = 1; p <= maxP; ++p) {
            if (A049707_gcd(p, q) == 1) ++count;
        }
    }
    return count;
}
