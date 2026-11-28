/*
 * A300759  Multiply a(n) by the first digit of a(n+1) to get a(n+2). The
 *          sequence starts with a(1) = 1 and a(2) = 2.
 * https://oeis.org/A300759
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 1, a(2) = 2, a(n+2) = a(n) * (first digit of a(n+1)) (exact)
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 35, u64 n <= 73, u128 n <= 159,
 *            big any n
 * Validated: full, pass, 202 terms through n = 202 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static bn x = {0}, y = {0};              /* a(at), a(at+1) */
    static uint64_t at = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); bn_set_u64(&y, 2); at = 1; }
    while (at < (uint64_t)n) {
        unsigned char *d;
        int k = bn_decimal(&y, &d);
        uint32_t f = d[k - 1];
        free(d);
        bn z = {0};
        bn_copy(&z, &x); bn_mul_u32(&z, f);
        bn_copy(&x, &y); bn_copy(&y, &z);
        bn_free(&z);
        at++;
    }
    return bn_to_seq(&x);
}
