/*
 * A194172  Partial sums of A194171.
 * https://oeis.org/A194172
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A194171(k), where A194171(k) =
 *            floor(Sum_{j=1..k} frac(j*(1/2+sqrt(5)))) = floor(T/2 + T*sqrt5)
 *            - Sum_{j=1..k} floor(j*(1/2+sqrt5)), T = k(k+1)/2; computed in
 *            exact integer arithmetic
 * Range:     u8 n <= 3, u16 n <= 12, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A194172_isqrt(seq_t x)
{
    if (x == 0) return 0;
    unsigned bits = 0;
    seq_t t = x;
    while (t > 0) { t >>= 1; bits++; }
    seq_t r = (seq_t)1 << ((bits + 1) / 2);
    for (;;) {
        seq_t y = (r + x / r) / 2;
        if (y >= r) break;
        r = y;
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    seq_t F = 0; /* sum of floor(j*r) for j<=k */
    for (idx_t k = 1; k <= n; ++k) {
        seq_t kk = (seq_t)k;
        seq_t s = A194172_isqrt(20 * kk * kk);
        F += (kk + s) / 2;
        seq_t T = kk * (kk + 1) / 2;
        seq_t A = A194172_isqrt(5 * T * T);
        seq_t C = A194172_isqrt(20 * T * T);
        seq_t half = C - 2 * A; /* 1 if frac(T*sqrt5) >= 1/2 */
        seq_t term = A + T / 2 - F;
        if ((T & 1) != 0 && half != 0) term += 1;
        total += term;
    }
    return total;
}
