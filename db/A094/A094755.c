/*
 * A094755  Least integer value of (1 + 2^n + 3^n + ... + k^n)/(1 + 2 + 3 +
 *          ... + k), k > 1.
 * https://oeis.org/A094755
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   odd n > 1: (2^n + 1)/3; even n: least integer (1^n + ... + k^n)/(k(k+1)/2), k > 1;
 *            a(1) = 1 (exact)
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 23, u128 n <= 35,
 *            big any n
 * Validated: full, pass, 719 terms through n = 719 (2026-11-25)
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
    if (N == 1) return 1;
    bn s = {0}, t = {0}, q = {0}, d = {0};
    if (N & 1) {
        bn_pow_u64(&s, 2, N); bn_add_u64(&s, 1); bn_divmod_u32(&s, 3);
        seq_t v = bn_to_seq(&s);
        bn_free(&s);
        return v;
    }
    bn_set_u64(&s, 1);
    for (uint64_t k = 2;; k++) {
        bn_pow_u64(&t, k, N);
        bn_add(&s, &s, &t);
        uint64_t T = k * (k + 1) / 2;
        bn_set_u64(&d, T);
        bn r = {0};
        bn_divmod(&q, &r, &s, &d);
        int ok = bn_is_zero(&r);
        bn_free(&r);
        if (ok) break;
    }
    seq_t v = bn_to_seq(&q);
    bn_free(&s); bn_free(&t); bn_free(&q); bn_free(&d);
    return v;
}
