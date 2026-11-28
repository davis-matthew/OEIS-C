/*
 * A103167  a(n) = 2^n mod reverse(2^n).
 * https://oeis.org/A103167
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = 2^n mod R(2^n), R = decimal reversal (exact)
 * Range:     u8 n <= 7, u16 n <= 16, u32 n <= 31, u64 n <= 63, u128 n <= 127,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    bn v = {0}, r = {0}, m = {0};
    bn_pow_u64(&v, 2, (uint64_t)n);
    unsigned char *d;
    int k = bn_decimal(&v, &d);
    bn_set_u64(&r, 0);
    for (int i = 0; i < k; i++) { bn_mul_u32(&r, 10); bn_add_u64(&r, d[i]); }
    free(d);
    bn_divmod(NULL, &m, &v, &r);
    seq_t x = bn_to_seq(&m);
    bn_free(&v); bn_free(&r); bn_free(&m);
    return x;
}
