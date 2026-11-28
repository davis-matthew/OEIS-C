/*
 * A033279  Number of diagonal dissections of an n-gon into 7 regions.
 * https://oeis.org/A033279
 *
 * Offset:    8    (a(8) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = C(n+5,6) * C(n-3,6) / 7 (exact multi-limb arithmetic)
 * Range:     u8 n <= 8, u16 n <= 11, u32 n <= 24, u64 n <= 143,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 993 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void binom6(bn *x, uint64_t m)          /* C(m, 6) */
{
    bn_set_u64(x, 1);
    if (m < 6) { bn_set_u64(x, 0); return; }
    for (uint64_t i = 0; i < 6; i++) bn_mul_u64(x, m - i);
    bn_divmod_u32(x, 720);
}

seq_t a(idx_t n)
{
    if (n < 8) return 0;
    bn b1 = {0}, b2 = {0};
    binom6(&b1, (uint64_t)n + 5);
    binom6(&b2, (uint64_t)n - 3);
    bn_mul(&b1, &b1, &b2);
    bn_divmod_u32(&b1, 7);
    seq_t v = bn_to_seq(&b1);
    bn_free(&b1); bn_free(&b2);
    return v;
}
