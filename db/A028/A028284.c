/*
 * A028284  Elements to right of central elements in 4-Pascal triangle
 *          A028275.
 * https://oeis.org/A028284
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = T(r,k), T(r,k) = C(r,k) + 2*C(r-2,k-1) (A028275), read
 *            along rows r>=1 over k = floor(r/2)+1..r
 * Range:     u8 n <= 24, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 61 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    idx_t m = n;
    while (m >= (r + 1) / 2) {
        m -= (r + 1) / 2;
        r++;
    }
    idx_t k = r / 2 + 1 + m;
    seq_t res = binomial(r, k);
    if (r >= 2 && k >= 1 && k - 1 <= r - 2) {
        res += (seq_t)2 * binomial(r - 2, k - 1);
    }
    return res;
}
