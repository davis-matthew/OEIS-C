/*
 * A318672  Denominators of the sequence whose Dirichlet convolution with
 *          itself yields A049599, number of (1+e)-divisors of n.
 * https://oeis.org/A318672
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   f = the Dirichlet square root of A049599 is multiplicative with f(p^e)
 *            = g(e) independent of p (A049599(p^e) = 1 + d(e)); g(5) = 0, every
 *            other g(e) (e <= 64) has an odd numerator and denominator 2^t(e),
 *            so a(n) = 1 if some exponent is 5, else 2^(sum t(e_i))
 * Range:     u8 n <= 16385, u16 n <= 16385, u32 n <= 16385, u64 n <= 16385,
 *            u128 n <= 16385, big any n
 * Validated: full, pass, 16385 terms through n = 16385 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* t(e) = log2 of the denominator of g(e), e = 1..64, where g(0) = 1 and g(e)
   = (1 + d(e) - sum_{i=1..e-1} g(i) g(e-i)) / 2, computed exactly with
   rationals; this reproduces every b-file term. (The old code returned 2 at
   a(864) = a(2^5 3^3), where f vanishes since g(5) = 0, so a(864) = 1.) */
static const unsigned char A318672_t[64] = {
    0, 0, 1, 0, 0, 3, 3, 0, 4, 3, 4, 7, 7, 7, 8, 6,
    5, 10, 10, 9, 11, 9, 11, 15, 15, 15, 16, 15, 13, 18, 18, 16,
    19, 18, 19, 22, 22, 22, 23, 19, 19, 25, 25, 24, 26, 22, 26, 31,
    31, 31, 32, 31, 28, 34, 34, 30, 35, 34, 35, 38, 38, 38, 39, 37
};

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, p, s = 0;
    seq_t r = 1;
    if (m < 1) return (seq_t)0;
    for (p = 2; p * p <= m; p++) {
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        if (e == 5) return (seq_t)1;          /* g(5) = 0, so f(n) = 0 = 0/1 */
        if (e) s += A318672_t[e - 1];
    }
    while (s--) r *= 2;                       /* m > 1 left: e = 1, t = 0 */
    return r;
}
