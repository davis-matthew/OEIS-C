/*
 * A028285  Elements to right of central elements in 4-Pascal triangle A028275
 *          that are not 1.
 * https://oeis.org/A028285
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   for row r>=3 (rows hold m=floor((r-1)/2) terms each), the terms
 *            are T(r,j) = C(r,j) + 2*C(r-2,j-1) for j = m down to 1, rows r =
 *            3,4,5,... in order
 * Range:     u8 n <= 15, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    /* Group m contains rows 2m+1 and 2m+2, each with m terms; m(m-1) terms precede it. */
    idx_t m = 1;
    while ((m + 1) * m <= n) m++;
    idx_t np = n - m * (m - 1);
    idx_t r = 2 * m + 1;
    if (np >= m) {
        np -= m;
        r = 2 * m + 2;
    }
    idx_t j = m - np;
    seq_t res = binomial(r, j);
    res += (seq_t)2 * binomial(r - 2, j - 1);
    return res;
}
