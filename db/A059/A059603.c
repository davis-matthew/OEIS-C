/*
 * A059603  Expansion of (1+15*x+15*x^2+x^3)/(1-x)^12.
 * https://oeis.org/A059603
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = (n+1)(n+2)...(n+8) (2n+9) (8n^2+72n+55) / 19958400 (exact)
 * Range:     u8 n <= 1, u16 n <= 5, u32 n <= 22, u64 n <= 197, u128 n <= 1000,
 *            big any n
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
    uint64_t N = (uint64_t)n;
    bn x = {0}, d = {0}, q = {0};
    bn_set_u64(&x, 1);
    for (uint64_t k = 1; k <= 8; k++) bn_mul_u64(&x, N + k);
    bn_mul_u64(&x, 2 * N + 9);
    bn_mul_u64(&x, 8 * N * N + 72 * N + 55);
    bn_set_u64(&d, 19958400);
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&q);
    return v;
}
