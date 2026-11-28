/*
 * A288418  a(n) = Sum_{d|n} d^2*A000593(n/d).
 * https://oeis.org/A288418
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   multiplicative; a(2^e) = (4^(e+1) - 1)/3, a(p^e) = (p^(e+1) - 1)(p^(e+2) - 1)/((p-1)(p^2-1))
 *            for odd p (each factor exact multi-limb)
 * Range:     u8 n <= 11, u16 n <= 179, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t r = 1;
    bn x = {0}, y = {0}, d = {0}, q = {0};
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        if (p == 2) { bn_pow_u64(&x, 4, e + 1); bn_sub_u64(&x, 1); bn_divmod_u32(&x, 3); }
        else {
            bn_pow_u64(&x, p, e + 1); bn_sub_u64(&x, 1);
            bn_pow_u64(&y, p, e + 2); bn_sub_u64(&y, 1);
            bn_mul(&x, &x, &y);
            bn_set_u64(&d, p - 1); bn_mul_u64(&d, p * p - 1);
            bn_divmod(&q, NULL, &x, &d); bn_copy(&x, &q);
        }
        r *= bn_to_seq(&x);
    }
    bn_free(&x); bn_free(&y); bn_free(&d); bn_free(&q);
    return r;
}
