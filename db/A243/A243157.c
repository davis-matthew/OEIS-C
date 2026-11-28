/*
 * A243157  Series reversion of x*(1 - x)/(1 - x - x^3).
 * https://oeis.org/A243157
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (1/n) Sum_{k=0..floor((n-1)/3)} (-1)^k C(n,k) C(n-2k-2, n-1-3k) (exact)
 * Range:     i8 n <= 14, i16 n <= 22, i32 n <= 38, i64 n <= 66, i128 n <= 125,
 *            big any n
 * Validated: full, pass, 300 terms through n = 300 (2026-11-25)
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

/* C(m, j) for any integer m (negative m occurs for small n), via
   C(-a, j) = (-1)^j C(a+j-1, j); returns the sign bit */
static int sbinom(bn *x, int64_t m, int64_t j)
{
    if (j < 0) { bn_set_u64(x, 0); return 0; }
    if (m >= 0) { binom(x, (uint64_t)m, (uint64_t)j); return 0; }
    binom(x, (uint64_t)(-m + j - 1), (uint64_t)j);
    return (int)(j & 1);
}

seq_t a(idx_t n)
{
    int64_t N = (int64_t)n;
    bn pos = {0}, neg = {0}, t = {0}, u = {0};
    bn_set_u64(&pos, 0); bn_set_u64(&neg, 0);
    for (int64_t k = 0; 3 * k <= N - 1; k++) {
        binom(&t, (uint64_t)N, (uint64_t)k);
        int s = sbinom(&u, N - 2 * k - 2, N - 1 - 3 * k);
        bn_mul(&t, &t, &u);
        if ((k & 1) ^ s) bn_add(&neg, &neg, &t); else bn_add(&pos, &pos, &t);
    }
    int sg = bn_cmp(&pos, &neg) < 0;
    if (sg) bn_sub(&t, &neg, &pos); else bn_sub(&t, &pos, &neg);
    bn_divmod_u32(&t, (uint32_t)N);
    seq_t v = bn_to_seq(&t);
    bn_free(&pos); bn_free(&neg); bn_free(&t); bn_free(&u);
    return sg ? (seq_t)0 - v : v;
}
