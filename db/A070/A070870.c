/*
 * A070870  a(1) = 6; a(n+1) = (a(n)+1)/2 if a(n) odd, or 5*a(n)/2 if a(n)
 *          even.
 * https://oeis.org/A070870
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, nice, changed
 * Formula:   a(1) = 6; a(n+1) = (a(n)+1)/2 if a(n) odd, 5 a(n)/2 if even (exact)
 * Range:     u8 n <= 10, u16 n <= 33, u32 n <= 61, u64 n <= 170,
 *            u128 n <= 447, big any n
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
    static bn x = {0};
    static uint64_t at = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x, 6); at = 1; }
    while (at < (uint64_t)n) {
        if (bn_is_odd(&x)) { bn_add_u64(&x, 1); bn_shr(&x, 1); }
        else { bn_shr(&x, 1); bn_mul_u32(&x, 5); }
        at++;
    }
    return bn_to_seq(&x);
}
