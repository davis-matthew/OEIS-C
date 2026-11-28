/*
 * A238170  Integer part of square root of A001017: a(n) = floor(n^(9/2)).
 * https://oeis.org/A238170
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = floor(n^(9/2)) = isqrt(n^9) (exact)
 * Range:     u8 n <= 3, u16 n <= 11, u32 n <= 138, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* isqrt of a multi-limb value by Newton's method */
seq_t a(idx_t n)
{
    bn v = {0}, x = {0}, y = {0}, q = {0};
    bn_pow_u64(&v, (uint64_t)n, 9);
    if (bn_is_zero(&v)) return 0;
    bn_set_u64(&x, 1); bn_shl(&x, (bn_bits(&v) + 1) / 2 + 1);   /* x >= sqrt(v) */
    for (;;) {
        bn_divmod(&q, NULL, &v, &x); bn_add(&y, &x, &q); bn_shr(&y, 1);
        if (bn_cmp(&y, &x) >= 0) break;
        bn_copy(&x, &y);
    }
    seq_t r = bn_to_seq(&x);
    bn_free(&v); bn_free(&x); bn_free(&y); bn_free(&q);
    return r;
}
