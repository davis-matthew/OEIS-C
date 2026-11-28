/*
 * A034270  f(n,n+3) where f is given in A034261.
 * https://oeis.org/A034270
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = f(n,n+3) = C(2*n+3, n+4)*(n^2+4*n+1)/(n+5), where f(a,b)
 *            = C(a+b,b+1)*(a*b+a+1)/(b+2) (A034261)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 14, u64 n <= 29, u128 n <= 61,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   binomial, gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/binomial.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t c = binomial(2 * n + 3, n + 4);
    seq_t d = (seq_t)n + 5;
    seq_t m = (seq_t)n * (seq_t)n + (seq_t)4 * (seq_t)n + 1;
    seq_t g = gcd(c, d);
    c = c / g;
    d = d / g;
    return c * (m / d);
}
