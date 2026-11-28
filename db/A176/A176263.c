/*
 * A176263  Triangle T(n,k) = A015440(k) - A015440(n) + A015440(n-k), read by
 *          rows.
 * https://oeis.org/A176263
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, easy
 * Formula:   T(n,k) = f(k+1) + f(n-k+1) - f(n+1), f(0) = 0, f(1) = 1, f(m) = f(m-1) + 5 f(m-2)
 * Range:     i8 n <= 21, i16 n <= 67, i32 n <= 253, i64 n <= 990,
 *            i128 n <= 3828, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t f(uint64_t m)
{
    seq_t a0 = 0, a1 = 1;
    for (uint64_t i = 0; i < m; i++) { seq_t t = a1 + (seq_t)5 * a0; a0 = a1; a1 = t; }
    return a0;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    return f(k + 1) + f(n - k + 1) - f(n + 1);
}
