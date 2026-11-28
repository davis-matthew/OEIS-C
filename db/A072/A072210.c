/*
 * A072210  a(1)=a(2)=1; a(n)=reverse(reverse(a(n-1))+reverse(a(n-2))) for n >
 *          2.
 * https://oeis.org/A072210
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(1) = a(2) = 1, a(n) = R(R(a(n-1)) + R(a(n-2))), R = decimal reversal (exact)
 * Range:     u8 n <= 11, u16 n <= 25, u32 n <= 48, u64 n <= 95, u128 n <= 185,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void rev(bn *y, const bn *x)
{
    unsigned char *d;
    int k = bn_decimal(x, &d);
    bn_set_u64(y, 0);
    for (int i = 0; i < k; i++) { bn_mul_u32(y, 10); bn_add_u64(y, d[i]); }
    free(d);
}

seq_t a(idx_t n)
{
    static bn x = {0}, y = {0};             /* a(at), a(at+1) */
    static uint64_t at = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); bn_set_u64(&y, 1); at = 1; }
    while (at < (uint64_t)n) {
        bn r1 = {0}, r2 = {0}, s = {0};
        rev(&r1, &y); rev(&r2, &x);
        bn_add(&s, &r1, &r2);
        bn_copy(&x, &y);
        rev(&y, &s);
        bn_free(&r1); bn_free(&r2); bn_free(&s);
        at++;
    }
    return bn_to_seq(&x);
}
