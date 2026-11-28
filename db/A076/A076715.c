/*
 * A076715  Duplicate of A029549.
 * https://oeis.org/A076715
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A029549(n-1), where A029549(m) = 35*A029549(m-1) -
 *            35*A029549(m-2) + A029549(m-3), A029549(0) = 0, A029549(1) = 6,
 *            A029549(2) = 210. This equals Binomial(A046090(n), 2)
 * Range:     i8 n <= 2, i16 n <= 4, i32 n <= 7, i64 n <= 9, i128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    seq_t x0 = (seq_t)0, x1 = (seq_t)6, x2 = (seq_t)210;
    if (m == 0) return x0;
    if (m == 1) return x1;
    for (idx_t i = 3; i <= m; ++i) {
        seq_t v = (seq_t)35 * (x2 - x1) + x0;
        x0 = x1;
        x1 = x2;
        x2 = v;
    }
    return x2;
}
