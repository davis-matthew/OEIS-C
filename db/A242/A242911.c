/*
 * A242911  Half the number of compositions of n into exactly two different
 *          parts with equal multiplicities.
 * https://oeis.org/A242911
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/2) Sum_{d|n} floor((d-1)/2) C(2n/d, n/d) (exact)
 * Range:     u8 n <= 17, u16 n <= 29, u32 n <= 53, u64 n <= 104,
 *            u128 n <= 200, big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-25)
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
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d) continue;
        binom(&t, 2 * N / d, N / d);
        bn_mul_u64(&t, (d - 1) / 2);
        bn_add(&s, &s, &t);
    }
    bn_shr(&s, 1);
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t);
    return v;
}
