/*
 * A069228  a(1)=1, a(2)=4, a(n+2)=(a(n+1)+a(n))/b(n), where
 *          b(n)=gcd(a(n+1)+a(n),4).
 * https://oeis.org/A069228
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(2) = 4, a(n+2) = s/gcd(s,4), s = a(n+1) + a(n) (exact)
 * Range:     u8 n <= 98, u16 n <= 196, u32 n <= 588, u64 n <= 1222,
 *            u128 n <= 2297, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static bn x = {0}, y = {0};                 /* x = a(at), y = a(at+1) */
    static uint64_t at = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); bn_set_u64(&y, 4); at = 1; }
    while (at < (uint64_t)n) {
        bn s = {0};
        bn_add(&s, &x, &y);
        uint32_t r = bn_mod_u32(&s, 4);
        if (r == 0) bn_shr(&s, 2); else if (r == 2) bn_shr(&s, 1);
        bn_copy(&x, &y); bn_copy(&y, &s);
        bn_free(&s);
        at++;
    }
    return bn_to_seq(&x);
}
