/*
 * A327597  a(n) = numerator((a(n-1) + a(n-2) + 1)/a(n-1)), with a(1)=1,
 *          a(2)=2.
 * https://oeis.org/A327597
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(2) = 2, a(n) = numerator((a(n-1) + a(n-2) + 1)/a(n-1)) (exact)
 * Range:     u8 n <= 49, u16 n <= 108, u32 n <= 189, u64 n <= 852,
 *            u128 n <= 1532, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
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
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); bn_set_u64(&y, 2); at = 1; }
    while (at < (uint64_t)n) {
        bn s = {0}, g = {0}, q = {0};
        bn_add(&s, &x, &y); bn_add_u64(&s, 1);
        bn_gcd(&g, &s, &y);
        bn_divmod(&q, NULL, &s, &g);
        bn_copy(&x, &y); bn_copy(&y, &q);
        bn_free(&s); bn_free(&g); bn_free(&q);
        at++;
    }
    return bn_to_seq(&x);
}
