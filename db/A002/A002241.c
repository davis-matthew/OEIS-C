/*
 * A002241  10th powers written backwards.
 * https://oeis.org/A002241
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = reversal of the decimal digits of n^10 (computed exactly)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 10, u64 n <= 81, u128 n <= 6311,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* the decimal digits of x reversed, as an exact value folded into seq_t */
static seq_t reversed(const bn *x)
{
    unsigned char *d;
    int k = bn_decimal(x, &d);
    bn r = {0};
    bn_set_u64(&r, 0);
    for (int i = 0; i < k; i++) { bn_mul_u32(&r, 10); bn_add_u64(&r, d[i]); }
    seq_t v = bn_to_seq(&r);
    free(d); bn_free(&r);
    return v;
}

seq_t a(idx_t n)
{
    bn x = {0};
    bn_pow_u64(&x, (uint64_t)n, 10);
    seq_t v = reversed(&x);
    bn_free(&x);
    return v;
}
