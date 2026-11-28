/*
 * A194046  Natural interspersion of A052905, a rectangular array, by
 *          antidiagonals.
 * https://oeis.org/A194046
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = A052905(max(0,r-4)+c-1) + r-1, where A052905(j) =
 *            (j^2+7*j+2)/2; a(n) lists T by antidiagonals, T(i,k+1-i) for
 *            i=1..k
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A052905_a(idx_t n) {
    seq_t nn = (seq_t)n;
    seq_t prod = nn * (nn + 7);
    return (prod + 2) / 2;
}

seq_t a(idx_t n) {
    idx_t k = 1;
    while (k * (k + 1) / 2 < n) k++;
    idx_t i = n - k * (k - 1) / 2;   /* 1..k : row */
    idx_t r = i;
    idx_t c = k + 1 - i;             /* column */
    idx_t j0 = (r > 4) ? r - 4 : 0;
    return A052905_a(j0 + c - 1) + (seq_t)(r - 1);
}
