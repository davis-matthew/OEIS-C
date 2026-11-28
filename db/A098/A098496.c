/*
 * A098496  Antidiagonal sums of triangle A098495.
 * https://oeis.org/A098496
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} T(n-k,k), where T(r,c) = (1-r)*T(r,c-1) -
 *            T(r,c-2), T(r,0)=1, T(r,1)=-r (array of A098495)
 * Range:     i8 n <= 10, i16 n <= 14, i32 n <= 22, i64 n <= 29, i128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A098496_T(idx_t r, idx_t c)
{
    seq_t x0 = 1;
    if (c == 0) return x0;
    seq_t x1 = -(seq_t)r;
    seq_t coef = (seq_t)1 - (seq_t)r;
    for (idx_t i = 2; i <= c; i++) {
        seq_t x2 = coef * x1 - x0;
        x0 = x1;
        x1 = x2;
    }
    return x1;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t k = 0; k <= n; k++) {
        s += A098496_T(n - k, k);
    }
    return s;
}
