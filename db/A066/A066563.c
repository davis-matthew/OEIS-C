/*
 * A066563  Smallest Catalan number (A000108) divisible by n.
 * https://oeis.org/A066563
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least Catalan number divisible by n (exact Catalan numbers)
 * Range:     u8 n <= 7, u16 n <= 7, u32 n <= 15, u64 n <= 26, u128 n <= 63,
 *            big any n
 * Validated: full, pass, 400 terms through n = 400 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn c = {0}, d = {0}, q = {0};
    bn_set_u64(&c, 1);                         /* C_0 = 1 */
    for (uint64_t m = 0; bn_mod_u32(&c, (uint32_t)N) != 0; m++) {
        bn_mul_u64(&c, 2 * (2 * m + 1));        /* C_{m+1} = C_m (4m+2)/(m+2) */
        bn_set_u64(&d, m + 2);
        bn_divmod(&q, NULL, &c, &d);
        bn_copy(&c, &q);
    }
    seq_t v = bn_to_seq(&c);
    bn_free(&c); bn_free(&d); bn_free(&q);
    return v;
}
