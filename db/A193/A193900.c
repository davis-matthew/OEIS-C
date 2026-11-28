/*
 * A193900  Mirror of the triangle A193899.
 * https://oeis.org/A193900
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = w(r, r-k) where n = r*(r+1)/2 + k, 0<=k<=r, and w(r,j) is
 *            A193899: w(0,0)=1; for r>0: w(r,j) = 2^(r-1-j)*(4^(j+1)-1)/3 if
 *            j<r, w(r,r) = 2*(4^r-1)/3
 * Range:     u8 n <= 14, u16 n <= 44, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/pow2.h"

static seq_t A193900_w(idx_t r, idx_t j)
{
    if (r == 0)
        return (seq_t)1;
    if (j == r) {
        seq_t t = pow2(2 * r) - 1;
        t /= 3;
        return t * 2;
    } else {
        seq_t p = pow2(r - 1 - j);
        seq_t t = pow2(2 * (j + 1)) - 1;
        t /= 3;
        return p * t;
    }
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n) ++r;
    idx_t k = n - (r * (r + 1)) / 2;
    return A193900_w(r, r - k);
}
