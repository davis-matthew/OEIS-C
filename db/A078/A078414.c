/*
 * A078414  a(n) = (a(n-1)+a(n-2))/7^k, where 7^k is the highest power of 7
 *          dividing a(n-1)+a(n-2).
 * https://oeis.org/A078414
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(1) = a(2) = 1, a(n) = s / 7^v7(s) with s = a(n-1) + a(n-2) (exact)
 * Range:     u8 n <= 19, u16 n <= 90, u32 n <= 133, u64 n <= 255,
 *            u128 n <= 513, big any n
 * Validated: full, pass, 4000 terms through n = 4000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static bn x = {0}, y = {0};             /* a(at), a(at+1) */
    static uint64_t at = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); bn_set_u64(&y, 1); at = 1; }
    while (at < (uint64_t)n) {
        bn s = {0};
        bn_add(&s, &x, &y);
        while (bn_mod_u32(&s, 7) == 0) bn_divmod_u32(&s, 7);
        bn_copy(&x, &y); bn_copy(&y, &s);
        bn_free(&s);
        at++;
    }
    return bn_to_seq(&x);
}
