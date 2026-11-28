/*
 * A286156  A(n,k) = T(remainder(n,k), quotient(n,k)), where T(n,k) is
 *          sequence A001477 considered as a two-dimensional table, square
 *          array read by descending antidiagonals.
 * https://oeis.org/A286156
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r, q), r = remainder(i,j), q = quotient(i,j), T(x,y) =
 *            (x+y)(x+y+1)/2 + x; (i,j) = row, column of a(n) in the array
 *            read by descending antidiagonals
 * Range:     u8 n <= 275, u16 n <= 10585, u32 n <= 10585, u64 n <= 10585,
 *            u128 n <= 10585, big any n
 * Validated: full, pass, 10585 terms through n = 10585 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n) {
    /* find antidiagonal d with (d-1)d/2 < n <= d(d+1)/2 */
    idx_t d = (idx_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) / 2.0);
    if (d < 1) d = 1;
    while (d > 1 && (d - 1) * d / 2 >= n) d--;
    while (d * (d + 1) / 2 < n) d++;
    idx_t p = n - (d - 1) * d / 2;   /* 1..d */
    idx_t row = p;
    idx_t col = d + 1 - p;
    idx_t r = row % col;
    idx_t q = row / col;
    seq_t D = (seq_t)r + (seq_t)q;
    return D * (D + 1) / 2 + (seq_t)r;
}
