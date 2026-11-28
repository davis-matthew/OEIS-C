/*
 * A373039  a(n) = (A372966(n) - 1)/240.
 * https://oeis.org/A373039
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A372966(n) - 1)/240, A372966(n) = Prod_{p^e||n} (p^(8e+4)+1)/(p^4+1);
 *            formed exactly in a bignum before the division by 240
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 31, u64 n <= 508,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    bn X = {0}, t = {0}, d = {0}, q = {0}, r = {0}, s = {0};
    bn_set_u64(&X, 1);
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        bn_pow_u64(&t, p, 8 * (uint64_t)e + 4); bn_add_u64(&t, 1);
        bn_pow_u64(&d, p, 4); bn_add_u64(&d, 1);
        bn_divmod(&q, &r, &t, &d);
        bn_mul(&s, &X, &q); bn_copy(&X, &s);
    }
    bn_sub_u64(&X, 1);
    bn_divmod_u32(&X, 240);
    seq_t res = bn_to_seq(&X);
    bn_free(&X); bn_free(&t); bn_free(&d); bn_free(&q); bn_free(&r); bn_free(&s);
    return res;
}
