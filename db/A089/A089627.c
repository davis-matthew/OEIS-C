/*
 * A089627  T(n,k) = binomial(n,2*k)*binomial(2*k,k) for 0 <= k <= n, triangle
 *          read by rows.
 * https://oeis.org/A089627
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = C(n,2k) C(2k,k), triangle rows n >= 0, k = 0..n (exact)
 * Range:     u8 n <= 37, u16 n <= 94, u32 n <= 306, u64 n <= 1047,
 *            u128 n <= 3682, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-25)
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
    uint64_t k = N - r * (r + 1) / 2;
    bn x = {0}, y = {0};
    binom(&x, r, 2 * k); binom(&y, 2 * k, k);
    bn_mul(&x, &x, &y);
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return v;
}
