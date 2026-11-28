/*
 * A097331  Expansion of 1 + 2x/(1 + sqrt(1 - 4x^2)).
 * https://oeis.org/A097331
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(0) = 1, a(2k) = 0 (k > 0), a(2k+1) = Catalan(k) (exact)
 * Range:     u8 n <= 14, u16 n <= 24, u32 n <= 40, u64 n <= 74, u128 n <= 140,
 *            big any n
 * Validated: full, pass, 3341 terms through n = 3340 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    if ((n & 1) == 0) return 0;
    uint64_t k = ((uint64_t)n - 1) / 2;
    bn c = {0};
    bn_set_u64(&c, 1);
    for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(&c, k + i); bn_divmod_u32(&c, (uint32_t)i); }
    bn_divmod_u32(&c, (uint32_t)(k + 1));
    seq_t v = bn_to_seq(&c);
    bn_free(&c);
    return v;
}
