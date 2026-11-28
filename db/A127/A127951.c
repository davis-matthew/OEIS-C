/*
 * A127951  Triangle, binomial transform of A126615.
 * https://oeis.org/A127951
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = k*C(n-1,k-1) - (k+1)*C(n-1,k), 1<=k<=n, read by rows
 *            (Pascal matrix times A126615's signed form: diagonal n,
 *            subdiagonal -n); a(n) = T(r,k) with r the row of n
 * Range:     i8 n <= 38, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while ((n - 1) >= r) {   /* n-1 = index from 0; skip row r of r entries */
        n -= r;
        r++;
    }
    idx_t k = n;             /* 1-based column */
    seq_t v = (seq_t)k * binomial(r - 1, k - 1);
    if (k < r) {
        v -= ((seq_t)k + 1) * binomial(r - 1, k);
    }
    return v;
}
