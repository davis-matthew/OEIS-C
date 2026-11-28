/*
 * A140950  a(n) = A140944(n+1) - 3*A140944(n).
 * https://oeis.org/A140950
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = A140944(n+1) - 3*A140944(n), where A140944(m) = T(r,k) =
 *            (2^k - 2^r*(-1)^(r+k))/3, with m = r(r+1)/2 + k and 0 <= k <= r
 * Range:     i8 n <= 26, i16 n <= 49, i32 n <= 49, i64 n <= 49, i128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/pow2.h"

static seq_t A140944_a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t k = n - r * (r + 1) / 2;
    seq_t numer = pow2(k);
    if (((r + k) & 1) == 0)
        numer -= pow2(r);
    else
        numer += pow2(r);
    return numer / 3;
}

seq_t a(idx_t n)
{
    return A140944_a(n + 1) - (seq_t)3 * A140944_a(n);
}
