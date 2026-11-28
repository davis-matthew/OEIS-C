/*
 * A004096  Catalan numbers written backwards.
 * https://oeis.org/A004096
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = reversal of the decimal digits of C(2n,n)/(n+1) (computed exactly)
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 21, u64 n <= 35, u128 n <= 70,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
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
    /* Catalan(n) = Prod_{k=1..n} (4k-2)/(k+1); each partial product is the
       integer Catalan(k), so the exact division never leaves a remainder */
    bn c = {0};
    bn_set_u64(&c, 1);
    for (uint64_t k = 1; k <= (uint64_t)n; k++) {
        bn_mul_u64(&c, 4 * k - 2);
        bn t = {0}, d = {0};
        bn_set_u64(&d, k + 1);
        bn_divmod(&t, NULL, &c, &d);
        bn_copy(&c, &t);
        bn_free(&t); bn_free(&d);
    }
    seq_t v = reversed(&c);
    bn_free(&c);
    return v;
}
