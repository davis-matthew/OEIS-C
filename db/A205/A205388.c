/*
 * A205388  Least s(k) such that n divides s(k)-s(j) for some j<k, where
 *          s(j)=(1/2)C(2j,j).
 * https://oeis.org/A205388
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s(k) for the least k >= 1 such that s(k) == s(j) (mod n) for some j < k,
 *            s(j) = C(2j,j)/2 (exact)
 * Range:     u8 n <= 5, u16 n <= 22, u32 n <= 58, u64 n <= 276, u128 n <= 630,
 *            big any n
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
    uint64_t N = (uint64_t)n;
    unsigned char *seen = (unsigned char *)calloc(N, 1);
    bn c = {0}, s = {0};
    bn_set_u64(&c, 1);                         /* C(0,0) */
    for (uint64_t k = 1;; k++) {
        bn_mul_u64(&c, 2 * (2 * k - 1)); bn_divmod_u32(&c, (uint32_t)k);   /* C(2k,k) */
        bn_copy(&s, &c); bn_shr(&s, 1);
        uint32_t r = bn_mod_u32(&s, (uint32_t)N);
        if (seen[r]) break;
        seen[r] = 1;
    }
    seq_t v = bn_to_seq(&s);
    free(seen); bn_free(&c); bn_free(&s);
    return v;
}
