/*
 * A303700  Triangle read by rows in which row n gives coefficients of
 *          polynomial f_n(x)/(n+1) of degree less than n that satisfies
 *          Integral_{x=0..1} g(t - x) * f_n(x) dx = g(t) for any polynomial
 *          g(x) of degree less than n.
 * https://oeis.org/A303700
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = (-1)^k (n+k+1)! (k+1)/((k+1)!^2 (n-k)!), rows n >= 0, k = 0..n (exact)
 * Range:     i8 n <= 11, i16 n <= 32, i32 n <= 112, i64 n <= 394,
 *            i128 n <= 1462, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;
    bn x = {0}, d = {0}, q = {0};
    bn_set_u64(&x, k + 1); bn_set_u64(&d, 1);
    for (uint64_t i = n - k + 1; i <= n + k + 1; i++) bn_mul_u64(&x, i);   /* (n+k+1)!/(n-k)! */
    for (uint64_t i = 2; i <= k + 1; i++) { bn_mul_u64(&d, i); bn_mul_u64(&d, i); }
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&q);
    return (k & 1) ? (seq_t)0 - v : v;
}
