/*
 * A278493  Transpose of square array A278492.
 * https://oeis.org/A278493
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A278492 transposed: with n at antidiagonal d, position k,
 *            row r=d-k and column c=k, set idx=c, then for s=r down to 1 do
 *            idx += idx/s, and a(n) = idx+1 (Flavius sieve survivors)
 * Range:     u8 n <= 647, u16 n <= 7259, u32 n <= 7259, u64 n <= 7259,
 *            u128 n <= 7259, big any n
 * Validated: full, pass, 7260 terms through n = 7259 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t d = 0;
    while (((d + 1) * (d + 2)) / 2 <= n)
        ++d;

    idx_t prev = (d * (d + 1)) / 2;
    idx_t k = n - prev;

    /* transpose: swap row and column relative to A278492 */
    idx_t row = d - k;
    idx_t col = k;

    idx_t idx = col;
    for (idx_t step = row; step > 0; --step)
        idx += idx / step;

    return (seq_t)(idx + 1);
}
