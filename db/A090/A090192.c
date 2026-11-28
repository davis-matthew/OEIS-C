/*
 * A090192  Carlitz-Riordan q-Catalan numbers (recurrence version) for q = -1.
 * https://oeis.org/A090192
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(0) = 1, a(2k) = 0 (k > 0), a(2k+1) = (-1)^k Catalan(k) (exact)
 * Range:     i8 n <= 12, i16 n <= 22, i32 n <= 40, i64 n <= 72, i128 n <= 138,
 *            big any n
 * Validated: full, pass, 3339 terms through n = 3338 (2026-11-25)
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
    for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(&c, k + i); bn_divmod_u32(&c, (uint32_t)i); }   /* C(2k,k) */
    bn_divmod_u32(&c, (uint32_t)(k + 1));
    seq_t v = bn_to_seq(&c);
    bn_free(&c);
    return (k & 1) ? (seq_t)0 - v : v;
}
