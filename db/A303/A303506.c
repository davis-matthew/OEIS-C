/*
 * A303506  G.f.: Sum_{n>=1} (-1)^(n-1) * x^(n^2)/(1 - x^n)^n.
 * https://oeis.org/A303506
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} (-1)^(d-1) C(n/d - 1, d - 1) (exact binomials)
 * Range:     i8 n <= 43, i16 n <= 139, i32 n <= 479, i64 n <= 1747,
 *            i128 n <= 6687, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-25)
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
    bn pos = {0}, neg = {0}, c = {0};
    bn_set_u64(&pos, 0); bn_set_u64(&neg, 0);
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d) continue;
        uint64_t top = N / d - 1, k = d - 1;
        if (k > top) continue;
        bn_set_u64(&c, 1);
        uint64_t kk = k > top - k ? top - k : k;
        for (uint64_t i = 1; i <= kk; i++) { bn_mul_u64(&c, top - kk + i); bn_divmod_u32(&c, (uint32_t)i); }
        if ((d - 1) & 1) bn_add(&neg, &neg, &c); else bn_add(&pos, &pos, &c);
    }
    int sg = bn_cmp(&pos, &neg) < 0;
    if (sg) bn_sub(&c, &neg, &pos); else bn_sub(&c, &pos, &neg);
    seq_t v = bn_to_seq(&c);
    bn_free(&pos); bn_free(&neg); bn_free(&c);
    return sg ? (seq_t)0 - v : v;
}
