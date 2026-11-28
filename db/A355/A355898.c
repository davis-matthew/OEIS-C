/*
 * A355898  a(1) = a(2) = 1; a(n) = gcd(a(n-1), a(n-2)) + (a(n-1) +
 *          a(n-2))/gcd(a(n-1), a(n-2)).
 * https://oeis.org/A355898
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = a(2) = 1; a(n) = g + (a(n-1) + a(n-2))/g, g = gcd(a(n-1), a(n-2)) (exact)
 * Range:     u8 n <= 15, u16 n <= 30, u32 n <= 121, u64 n <= 237,
 *            u128 n <= 443, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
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
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); bn_set_u64(&y, 1); at = 1; }
    while (at < (uint64_t)n) {
        bn g = {0}, s = {0}, q = {0};
        bn_gcd(&g, &x, &y);
        bn_add(&s, &x, &y);
        bn_divmod(&q, NULL, &s, &g);
        bn_add(&q, &q, &g);
        bn_copy(&x, &y); bn_copy(&y, &q);
        bn_free(&g); bn_free(&s); bn_free(&q);
        at++;
    }
    return bn_to_seq(&x);
}
