/*
 * A344777  a(n) = Sum_{d|n} (-1)^(n/d-1) * binomial(d+n/d-1, d).
 * https://oeis.org/A344777
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} (-1)^(n/d-1) C(d + n/d - 1, d) (exact)
 * Range:     i8 n <= 20, i16 n <= 79, i32 n <= 287, i64 n <= 1119,
 *            i128 n <= 4306, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void binom(bn *x, uint64_t m, uint64_t k)
{
    if (k > m) { bn_set_u64(x, 0); return; }
    if (k > m - k) k = m - k;
    bn_set_u64(x, 1);
    for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(x, m - k + i); bn_divmod_u32(x, (uint32_t)i); }
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn pos = {0}, neg = {0}, t = {0};
    bn_set_u64(&pos, 0); bn_set_u64(&neg, 0);
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d) continue;
        binom(&t, d + N / d - 1, d);
        if ((N / d - 1) & 1) bn_add(&neg, &neg, &t); else bn_add(&pos, &pos, &t);
    }
    int sg = bn_cmp(&pos, &neg) < 0;
    if (sg) bn_sub(&t, &neg, &pos); else bn_sub(&t, &pos, &neg);
    seq_t v = bn_to_seq(&t);
    bn_free(&pos); bn_free(&neg); bn_free(&t);
    return sg ? (seq_t)0 - v : v;
}
