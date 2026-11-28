/*
 * A098497  Main diagonal of triangle A098495.
 * https://oeis.org/A098497
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = T(n,n) where T(r,0) = 1, T(r,1) = -r, T(r,c) =
 *            (1-r)*T(r,c-1) - T(r,c-2); i.e. a(n) = x_n with x_0 = 1, x_1 =
 *            -n, x_k = (1-n)*x_{k-1} - x_{k-2}
 * Range:     i8 n <= 4, i16 n <= 6, i32 n <= 9, i64 n <= 16, i128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t x0 = 1;
    if (n == 0) return x0;
    seq_t x1 = -(seq_t)n;
    seq_t coef = (seq_t)1 - (seq_t)n;
    for (idx_t i = 2; i <= n; i++) {
        seq_t x2 = coef * x1 - x0;
        x0 = x1;
        x1 = x2;
    }
    return x1;
}
