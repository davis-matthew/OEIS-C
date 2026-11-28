/*
 * A122164  a(0) = 0, a(1) = 1, s = 0; for n >= 2, if a(n-1) is even and s = 0
 *          then set a(n) = a(n-1)/2 and s = 1; otherwise set a(n) = a(n-1) +
 *          a(n-2) and s = 0.
 * https://oeis.org/A122164
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0, a(1) = 1; if a(n-1) is even and s = 0: a(n) = a(n-1)/2, s = 1;
 *            otherwise a(n) = a(n-1) + a(n-2), s = 0 (exact)
 * Range:     u8 n <= 25, u16 n <= 50, u32 n <= 100, u64 n <= 202,
 *            u128 n <= 404, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static bn x = {0}, y = {0};                /* a(at-1), a(at) */
    static uint64_t at = 0;
    static int s = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 0); bn_set_u64(&y, 1); at = 1; s = 0; }
    if (n == 0) return 0;
    while (at < (uint64_t)n) {
        bn z = {0};
        if (!bn_is_odd(&y) && !s) { bn_copy(&z, &y); bn_shr(&z, 1); s = 1; }
        else { bn_add(&z, &x, &y); s = 0; }
        bn_copy(&x, &y); bn_copy(&y, &z);
        bn_free(&z);
        at++;
    }
    return bn_to_seq(&y);
}
