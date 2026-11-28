/*
 * A323774  Number of multiset partitions, whose parts are constant and all
 *          have the same sum, of integer partitions of n.
 * https://oeis.org/A323774
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{d|n} C(tau(d) + n/d - 1, n/d) (exact)
 * Range:     u8 n <= 35, u16 n <= 215, u32 n <= 1679, u64 n <= 13679,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20001 terms through n = 20000 (2026-11-25)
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

static uint64_t tau(uint64_t m) { uint64_t c = 0; for (uint64_t d = 1; d * d <= m; d++) if (m % d == 0) c += (d * d == m) ? 1 : 2; return c; }

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 0) return 1;
    bn s = {0}, t = {0};
    bn_set_u64(&s, 0);
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d) continue;
        binom(&t, tau(d) + N / d - 1, N / d);
        bn_add(&s, &s, &t);
    }
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t);
    return v;
}
