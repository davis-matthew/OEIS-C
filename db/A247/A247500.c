/*
 * A247500  Triangle read by rows: T(n, k) = n!*binomial(n + 1, k)/(k + 1)!, 0
 *          <= k <= n.
 * https://oeis.org/A247500
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (n!/k!) C(n+2,k+1)/(n+2) (exact)
 * Range:     u8 n <= 15, u16 n <= 36, u32 n <= 79, u64 n <= 210,
 *            u128 n <= 562, big any n
 * Validated: full, pass, 8001 terms through n = 8000 (2026-11-25)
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

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    bn x = {0};
    binom(&x, n + 2, k + 1);
    for (uint64_t i = k + 1; i <= n; i++) bn_mul_u64(&x, i);
    bn_divmod_u32(&x, (uint32_t)(n + 2));
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
