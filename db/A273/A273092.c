/*
 * A273092  a(n) = 2^n - 1 written backwards.
 * https://oeis.org/A273092
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = decimal reversal of 2^n - 1 (exact)
 * Range:     u8 n <= 6, u16 n <= 14, u32 n <= 30, u64 n <= 63, u128 n <= 126,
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
    bn x = {0}, r = {0};
    bn_pow_u64(&x, 2, (uint64_t)n); bn_sub_u64(&x, 1);
    unsigned char *d;
    int k = bn_decimal(&x, &d);
    bn_set_u64(&r, 0);
    for (int i = 0; i < k; i++) { bn_mul_u32(&r, 10); bn_add_u64(&r, d[i]); }
    free(d);
    seq_t v = bn_to_seq(&r);
    bn_free(&x); bn_free(&r);
    return v;
}
