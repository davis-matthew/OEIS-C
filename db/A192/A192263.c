/*
 * A192263  a(n) = abs(a(n-1) - 3*a(n-2)) with a(1)=a(2)=1.
 * https://oeis.org/A192263
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(1) = a(2) = 1, a(n) = |a(n-1) - 3 a(n-2)| (exact)
 * Range:     u8 n <= 14, u16 n <= 26, u32 n <= 50, u64 n <= 98, u128 n <= 196,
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
    static bn x = {0}, y = {0};               /* a(at), a(at+1) */
    static uint64_t at = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); bn_set_u64(&y, 1); at = 1; }
    while (at < (uint64_t)n) {
        bn t = {0}, z = {0};
        bn_copy(&t, &x); bn_mul_u32(&t, 3);
        if (bn_cmp(&y, &t) >= 0) bn_sub(&z, &y, &t); else bn_sub(&z, &t, &y);
        bn_copy(&x, &y); bn_copy(&y, &z);
        bn_free(&t); bn_free(&z);
        at++;
    }
    return bn_to_seq(&x);
}
