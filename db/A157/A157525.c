/*
 * A157525  Triangle T(n, k) = n! * (Harmonic number(n-k) - Harmonic
 *          number(k)), read by rows.
 * https://oeis.org/A157525
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = n! (H(n-k) - H(k)) = Sum_{i<=n-k} n!/i - Sum_{i<=k} n!/i
 * Range:     i8 n <= 14, i16 n <= 35, i32 n <= 90, i64 n <= 230,
 *            i128 n <= 594, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* n!/i is the product of 1..n without i: products and sums only */
static seq_t fdiv(uint64_t n, uint64_t i)
{
    seq_t v = 1;
    for (uint64_t t = 2; t <= n; t++) if (t != i) v *= (seq_t)t;
    return v;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    seq_t s = 0;
    for (uint64_t i = 1; i <= n - k; i++) s += fdiv(n, i);
    for (uint64_t i = 1; i <= k; i++) s -= fdiv(n, i);
    return s;
}
