/*
 * A055870  Signed Fibonomial triangle.
 * https://oeis.org/A055870
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign, tabl
 * Formula:   T(n,m) = s(m) Prod_{j=1..m} F(n-j+1)/F(j), s(m) = 1, -1, -1, 1 for m == 0..3 (mod 4)
 * Range:     i8 n <= 30, i16 n <= 58, i32 n <= 110, i64 n <= 217,
 *            i128 n <= 416, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void fib(bn *x, uint64_t m)
{
    bn a0 = {0}, a1 = {0};
    bn_set_u64(&a0, 0); bn_set_u64(&a1, 1);
    for (uint64_t i = 0; i < m; i++) { bn_add(&a0, &a0, &a1); bn t = a0; a0 = a1; a1 = t; }
    bn_copy(x, &a0);
    bn_free(&a0); bn_free(&a1);
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t m = N - r * (r + 1) / 2;
    bn num = {0}, den = {0}, f = {0}, q = {0};
    bn_set_u64(&num, 1); bn_set_u64(&den, 1);
    for (uint64_t j = 1; j <= m; j++) {
        fib(&f, r - j + 1); bn_mul(&num, &num, &f);
        fib(&f, j);         bn_mul(&den, &den, &f);
    }
    bn_divmod(&q, NULL, &num, &den);
    seq_t v = bn_to_seq(&q);
    bn_free(&num); bn_free(&den); bn_free(&f); bn_free(&q);
    return (m % 4 == 1 || m % 4 == 2) ? (seq_t)0 - v : v;
}
