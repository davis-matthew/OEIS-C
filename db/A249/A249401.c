/*
 * A249401  a(n) = OP(sum{i=0,...,n} OP(binomial(n,i))), where OP(n) is the
 *          odd part of n (A000265).
 * https://oeis.org/A249401
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = odd part of Sum_{i=0..n} odd part of C(n,i) (exact)
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 35, u64 n <= 67, u128 n <= 131,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn c = {0}, s = {0}, t = {0};
    bn_set_u64(&c, 1); bn_set_u64(&s, 0);
    for (uint64_t i = 0; i <= N; i++) {
        bn_copy(&t, &c); bn_shr(&t, bn_ctz(&t)); bn_add(&s, &s, &t);
        bn_mul_u64(&c, N - i); bn_divmod_u32(&c, (uint32_t)(i + 1));
    }
    bn_shr(&s, bn_ctz(&s));
    seq_t v = bn_to_seq(&s);
    bn_free(&c); bn_free(&s); bn_free(&t);
    return v;
}
