/*
 * A177352  The triangle t(n,k) of the binomial sum as in A177351 in the
 *          column index range -floor(n/2)-1 <=k <= floor(n/2)-1.
 * https://oeis.org/A177352
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = t(r,k) = Sum_{j=max(0,k+1)..floor(r/2)} binomial(r-j,j),
 *            where n is the position in the triangle read by rows and
 *            -floor(r/2)-1 <= k <= floor(r/2)-1
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    /* locate row r: row r has 2*floor(r/2)+1 entries */
    idx_t r = 0;
    idx_t start = 0;
    while (1) {
        idx_t len = 2 * (r >> 1) + 1;
        if (n < start + len) break;
        start += len;
        r++;
    }
    idx_t h = r >> 1;
    idx_t p = n - start;              /* position in row, k = -h-1+p */
    /* lower bound for j: max(0, k+1) = max(0, p-h) */
    idx_t jlo = (p > h) ? (p - h) : 0;

    seq_t val = 0;
    for (idx_t j = jlo; j <= h; ++j) {
        val += binomial(r - j, j);
    }
    return val;
}
