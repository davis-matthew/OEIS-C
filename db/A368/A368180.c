/*
 * A368180  Main diagonal of A368179: the n-th term in the trajectory of n
 *          under the A006368 map.
 * https://oeis.org/A368180
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   n-th iterate from n of x -> floor((3x+2)/4) (x odd), 3x/2 (x even) (exact)
 * Range:     u8 n <= 26, u16 n <= 66, u32 n <= 177, u64 n <= 381,
 *            u128 n <= 981, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    bn x = {0};
    bn_set_u64(&x, (uint64_t)n);
    for (uint64_t i = 0; i < (uint64_t)n; i++) {
        if (bn_is_odd(&x)) { bn_mul_u32(&x, 3); bn_add_u64(&x, 2); bn_shr(&x, 2); }
        else { bn_shr(&x, 1); bn_mul_u32(&x, 3); }
    }
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
