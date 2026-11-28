/*
 * A194560  G.f.: Sum_{n>=1} G_n(x)^n where G_n(x) = x + x*G_n(x)^n.
 * https://oeis.org/A194560
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} C(n,d)/(n-d+1) = (1/(n+1)) Sum_{d|n} C(n+1,d) (exact)
 * Range:     u8 n <= 13, u16 n <= 23, u32 n <= 39, u64 n <= 73, u128 n <= 139,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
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
    bn s = {0}, t = {0};
    bn_set_u64(&s, 0);
    for (uint64_t d = 1; d <= N; d++) if (N % d == 0) { binom(&t, N + 1, d); bn_add(&s, &s, &t); }
    bn_divmod_u32(&s, (uint32_t)(N + 1));
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t);
    return v;
}
