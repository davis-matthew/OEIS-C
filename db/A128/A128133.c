/*
 * A128133  Binomial transform of A128132.
 * https://oeis.org/A128133
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = (k+1)*C(n,k) - C(n,k+1), 0<=k<=n (A007318 * A128132);
 *            a(m+1) = T(r,k) with m = r*(r+1)/2 + k
 * Range:     i8 n <= 32, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   binomial, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"
#include "../utils/binomial.h"

seq_t a(idx_t n) {
    idx_t m = n - 1;
    idx_t r = (isqrt_u64(1 + 8 * m) - 1) / 2;
    while ((r + 1) * (r + 2) / 2 <= m)
        r++;
    while (r > 0 && r * (r + 1) / 2 > m)
        r--;
    idx_t k = m - r * (r + 1) / 2;

    seq_t res = (seq_t)(k + 1) * binomial(r, k);
    if (k + 1 <= r)
        res -= binomial(r, k + 1);
    return res;
}
