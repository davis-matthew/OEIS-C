/*
 * A046223  First denominator and then numerator of central elements of
 *          1/2-Pascal triangle.
 * https://oeis.org/A046223
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1..5) = 1, 1, 2, 1, 1; odd n: 1; even n = 2m+4: Catalan(m)*(5m+1)/2 (exact)
 * Range:     u8 n <= 13, u16 n <= 21, u32 n <= 37, u64 n <= 71, u128 n <= 135,
 *            big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static const int small[6] = {0, 1, 1, 2, 1, 1};
    if (n <= 5) return (seq_t)small[n];
    if (n & 1) return 1;
    uint64_t m = ((uint64_t)n - 4) / 2;
    bn c = {0}, d = {0}, q = {0};
    bn_set_u64(&c, 1);
    for (uint64_t k = 1; k <= m; k++) {         /* Catalan(k) = Catalan(k-1)*(4k-2)/(k+1) */
        bn_mul_u64(&c, 4 * k - 2);
        bn_set_u64(&d, k + 1);
        bn_divmod(&q, NULL, &c, &d);
        bn_copy(&c, &q);
    }
    bn_mul_u64(&c, 5 * m + 1);
    bn_divmod_u32(&c, 2);
    seq_t v = bn_to_seq(&c);
    bn_free(&c); bn_free(&d); bn_free(&q);
    return v;
}
