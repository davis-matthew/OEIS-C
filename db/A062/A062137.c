/*
 * A062137  Coefficient triangle of generalized Laguerre polynomials
 *          n!*L(n,3,x) (rising powers of x).
 * https://oeis.org/A062137
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy, tabl
 * Formula:   T(n,k) = (-1)^k (n!/k!) C(n+3, n-k), rows n >= 0, k = 0..n (exact)
 * Range:     i8 n <= 9, i16 n <= 20, i32 n <= 55, i64 n <= 171, i128 n <= 496,
 *            big any n
 * Validated: full, pass, 8001 terms through n = 8000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void binom(bn *x, uint64_t m, uint64_t k)     /* C(m, k), exact */
{
    if (k > m) { bn_set_u64(x, 0); return; }
    if (k > m - k) k = m - k;
    bn_set_u64(x, 1);
    for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(x, m - k + i); bn_divmod_u32(x, (uint32_t)i); }
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t k = N - r * (r + 1) / 2;
    bn x = {0}, b = {0};
    binom(&b, r + 3, r - k);
    bn_copy(&x, &b);
    for (uint64_t t = k + 1; t <= r; t++) bn_mul_u64(&x, t);
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&b);
    return (k & 1) ? (seq_t)0 - v : v;
}
