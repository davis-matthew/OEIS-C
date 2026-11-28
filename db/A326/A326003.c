/*
 * A326003  G.f.: Sum_{n>=0} (n+1)*(n+2)/2 * x^n * (1 + x^n)^n.
 * https://oeis.org/A326003
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{d|n, n/d - 1 <= d} C(d, n/d - 1) (d+1)(d+2)/2 (exact)
 * Range:     u8 n <= 11, u16 n <= 59, u32 n <= 263, u64 n <= 1223,
 *            u128 n <= 2050, big any n
 * Validated: full, pass, 2051 terms through n = 2050 (2026-11-25)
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
    if (N == 0) return 1;
    bn s = {0}, t = {0};
    bn_set_u64(&s, 0);
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d) continue;
        uint64_t k = N / d - 1;
        if (k > d) continue;
        binom(&t, d, k);
        bn_mul_u64(&t, (d + 1) * (d + 2) / 2);
        bn_add(&s, &s, &t);
    }
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t);
    return v;
}
