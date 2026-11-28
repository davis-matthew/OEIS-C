/*
 * A350129  a(0) = 0; thereafter a(n) = a(n-1)/2 + n if a(n-1) is even,
 *          otherwise a(n) = a(n-1) + a(n-2).
 * https://oeis.org/A350129
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = 0; a(n) = a(n-1)/2 + n if a(n-1) is even, else a(n-1) + a(n-2) (exact)
 * Range:     u8 n <= 16, u16 n <= 40, u32 n <= 88, u64 n <= 184,
 *            u128 n <= 376, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static bn x = {0}, y = {0};             /* a(at-1), a(at) */
    static uint64_t at = 0;
    static int started = 0;
    if (!started || (uint64_t)n < at) { bn_set_u64(&x, 0); bn_set_u64(&y, 0); at = 0; started = 1; }
    while (at < (uint64_t)n) {
        at++;
        bn z = {0};
        if (!bn_is_odd(&y)) { bn_copy(&z, &y); bn_shr(&z, 1); bn_add_u64(&z, at); }
        else bn_add(&z, &y, &x);
        bn_copy(&x, &y); bn_copy(&y, &z);
        bn_free(&z);
    }
    return bn_to_seq(&y);
}
