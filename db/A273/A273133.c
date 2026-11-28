/*
 * A273133  a(n) = n minus the bottom entry of the difference table of the
 *          divisors of n.
 * https://oeis.org/A273133
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = n - (bottom of the difference table of the divisors d_0 < ... < d_m of n)
 *            = n - Sum_i (-1)^(m-i) C(m,i) d_i (exact, signed)
 * Range:     i8 n <= 47, i16 n <= 179, i32 n <= 1259, i64 n <= 7559,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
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
    uint64_t N = (uint64_t)n, dv[4096], c = 0;
    for (uint64_t d = 1; d <= N; d++) if (N % d == 0) dv[c++] = d;
    uint64_t m = c - 1;
    bn pos = {0}, neg = {0}, t = {0};
    bn_set_u64(&pos, N); bn_set_u64(&neg, 0);           /* n - bottom */
    for (uint64_t i = 0; i <= m; i++) {
        binom(&t, m, i); bn_mul_u64(&t, dv[i]);
        if ((m - i) & 1) bn_add(&pos, &pos, &t); else bn_add(&neg, &neg, &t);
    }
    int sg = bn_cmp(&pos, &neg) < 0;
    if (sg) bn_sub(&t, &neg, &pos); else bn_sub(&t, &pos, &neg);
    seq_t v = bn_to_seq(&t);
    bn_free(&pos); bn_free(&neg); bn_free(&t);
    return sg ? (seq_t)0 - v : v;
}
