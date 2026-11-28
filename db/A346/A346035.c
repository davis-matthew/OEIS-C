/*
 * A346035  a(1) = 1; if a(n) is not divisible by 3, a(n+1) = 4*a(n) + 1,
 *          otherwise a(n+1) = a(n)/3.
 * https://oeis.org/A346035
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(1) = 1; a(n+1) = 4a(n) + 1 if 3 does not divide a(n), else a(n)/3 (exact)
 * Range:     u8 n <= 11, u16 n <= 24, u32 n <= 74, u64 n <= 186,
 *            u128 n <= 365, big any n
 * Validated: full, pass, 15000 terms through n = 15000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static bn x = {0};
    static uint64_t at = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 1); at = 1; }
    while (at < (uint64_t)n) {
        if (bn_mod_u32(&x, 3)) { bn_mul_u32(&x, 4); bn_add_u64(&x, 1); } else bn_divmod_u32(&x, 3);
        at++;
    }
    return bn_to_seq(&x);
}
