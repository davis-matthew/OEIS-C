/*
 * A254522  Numerators of (2^n - 1 + (-1)^n)/(2*n), n > 0.
 * https://oeis.org/A254522
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = numerator of (2^n - 1 + (-1)^n)/(2n) (exact)
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 33, u64 n <= 65, u128 n <= 129,
 *            big any n
 * Validated: full, pass, 3321 terms through n = 3321 (2026-11-25)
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
    bn x = {0}, d = {0}, g = {0}, q = {0};
    bn_pow_u64(&x, 2, N);
    if (N & 1) bn_sub_u64(&x, 2);             /* 2^n - 1 - 1 */
    if (bn_is_zero(&x)) { bn_free(&x); return 0; }
    bn_set_u64(&d, 2 * N);
    bn_gcd(&g, &x, &d);
    bn_divmod(&q, NULL, &x, &g);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&g); bn_free(&q);
    return v;
}
