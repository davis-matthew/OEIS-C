/*
 * A123225  Triangle read by rows: T(n,d) =
 *          (n!/d!)*(n+1)*binomial(2n-d+1,n+1)/(n-d+1) (0 <= d <= n).
 * https://oeis.org/A123225
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,d) = (n!/d!) (n+1) C(2n-d+1,n+1)/(n-d+1) (exact)
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 44, u64 n <= 119, u128 n <= 324,
 *            big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-25)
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
    uint64_t N = (uint64_t)idx, r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t d = N - r * (r + 1) / 2;
    bn x = {0};
    binom(&x, 2 * r - d + 1, r + 1);
    for (uint64_t i = d + 1; i <= r; i++) bn_mul_u64(&x, i);
    bn_mul_u64(&x, r + 1);
    bn_divmod_u32(&x, (uint32_t)(r - d + 1));
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
