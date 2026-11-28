/*
 * A152230  Triangle read by rows, binomial transform of A122196.
 * https://oeis.org/A152230
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{r=2k..n} C(n,r)*(r+1-2k), the binomial transform
 *            A007318 * A122196 (A122196 as the triangle with rows r+1, r-1,
 *            ...); row n has floor(n/2)+1 terms
 * Range:     u8 n <= 11, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t row = 0;
    idx_t start = 0;
    for (;;) {
        idx_t len = row / 2 + 1;
        if (n < start + len) break;
        start += len;
        row++;
    }
    idx_t k = n - start;

    seq_t c = 1;                       /* C(row, 0) */
    seq_t total = 0;
    for (idx_t r = 0; r <= row; r++) {
        if (r >= 2 * k) {
            total += c * (seq_t)(r + 1 - 2 * k);
        }
        if (r < row) {
            c = c * (seq_t)(row - r) / (seq_t)(r + 1);
        }
    }
    return total;
}
