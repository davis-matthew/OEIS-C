/*
 * A249609  a(n) is the smallest m, 1<=m<=n, such that binomial(n,m) is evil
 *          (A001969); a(n)=0 if there is no such m.
 * https://oeis.org/A249609
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   least m in 1..n with C(n,m) evil (even binary weight), 0 if none (exact)
 * Range:     u8 n <= 1000, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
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
    bn c = {0};
    bn_set_u64(&c, 1);
    for (uint64_t m = 1; m <= N; m++) {
        bn_mul_u64(&c, N - m + 1); bn_divmod_u32(&c, (uint32_t)m);
        int w = 0;
        for (int i = 0; i < c.n; i++) w += __builtin_popcount(c.d[i]);
        if (!(w & 1)) { bn_free(&c); return (seq_t)m; }
    }
    bn_free(&c);
    return 0;
}
