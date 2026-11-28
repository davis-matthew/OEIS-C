/*
 * A135871  Triangle by columns: A013610 signed and interleaved with zeros.
 * https://oeis.org/A135871
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   a(n) = (-1)^i * 3^c * binomial(c+i, c), where n is in row r
 *            (r(r-1)/2 < n <= r(r+1)/2), k = n - r(r-1)/2, r-k = 2i even, c =
 *            k-1; a(n) = 0 if r-k is odd
 * Range:     i8 n <= 20, i16 n <= 36, i32 n <= 36, i64 n <= 36, i128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - r * (r - 1) / 2;
    if ((r - k) & 1) return 0;
    idx_t i = (r - k) / 2;
    idx_t c = k - 1;

    idx_t m = (c < i) ? c : i;
    idx_t tot = c + i;
    seq_t bin = 1;
    for (idx_t j = 1; j <= m; ++j)
        bin = bin * (seq_t)(tot - m + j) / (seq_t)j;

    seq_t p3 = 1;
    for (idx_t j = 0; j < c; ++j) p3 *= 3;

    seq_t v = bin * p3;
    return (i & 1) ? -v : v;
}
