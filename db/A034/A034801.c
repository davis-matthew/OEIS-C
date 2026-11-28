/*
 * A034801  Triangle of Fibonomial coefficients (k=2).
 * https://oeis.org/A034801
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Prod_{j=1..k} F(2(n-j+1)) / Prod_{j=1..k} F(2j) (exact)
 * Range:     u8 n <= 16, u16 n <= 30, u32 n <= 58, u64 n <= 110,
 *            u128 n <= 217, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void fib(bn *x, uint64_t m)            /* F(m) by additions */
{
    bn a0 = {0}, a1 = {0};
    bn_set_u64(&a0, 0); bn_set_u64(&a1, 1);
    for (uint64_t i = 0; i < m; i++) { bn_add(&a0, &a0, &a1); bn t = a0; a0 = a1; a1 = t; }
    bn_copy(x, &a0);
    bn_free(&a0); bn_free(&a1);
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t k = N - r * (r + 1) / 2;
    bn num = {0}, den = {0}, f = {0}, q = {0};
    bn_set_u64(&num, 1); bn_set_u64(&den, 1);
    for (uint64_t j = 1; j <= k; j++) {
        fib(&f, 2 * (r - j + 1)); bn_mul(&num, &num, &f);
        fib(&f, 2 * j);           bn_mul(&den, &den, &f);
    }
    bn_divmod(&q, NULL, &num, &den);
    seq_t v = bn_to_seq(&q);
    bn_free(&num); bn_free(&den); bn_free(&f); bn_free(&q);
    return v;
}
