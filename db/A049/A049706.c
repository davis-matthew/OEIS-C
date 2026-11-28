/*
 * A049706  a(n) = T(n,n+2), array T as in A049704.
 * https://oeis.org/A049706
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+2), T as in A049704: a(n) = 1 + Sum_{q=1..n}
 *            #{1<=p<=floor((n+2)(n-q)/n) : gcd(p,q)=1} for n>=1; a(0) = 1
 * Range:     u8 n <= 27, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A049706_gcd(idx_t x, idx_t y)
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
    if (n == 0) return (seq_t)1;
    seq_t count = 1; /* slope 0 */
    for (idx_t q = 1; q <= n; ++q) {
        idx_t maxP = ((n + 2) * (n - q)) / n;
        for (idx_t p = 1; p <= maxP; ++p) {
            if (A049706_gcd(p, q) == 1) ++count;
        }
    }
    return count;
}
