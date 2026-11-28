/*
 * A174102  Triangle read by rows: T(n, m) = floor(binomial(n+1, m)*
 *          binomial(n+2, m)/(2*m+2)), 1 <= m <= n.
 * https://oeis.org/A174102
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = floor(C(n+1,k) C(n+2,k)/(2(k+1))), rows n >= 1, k = 1..n (exact)
 * Range:     u8 n <= 23, u16 n <= 59, u32 n <= 198, u64 n <= 681,
 *            u128 n <= 2380, big any n
 * Validated: full, pass, 4851 terms through n = 4851 (2026-11-25)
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
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* row n >= 1, k = 1..n */
    bn x = {0}, y = {0};
    binom(&x, n + 1, k); binom(&y, n + 2, k);
    bn_mul(&x, &x, &y);
    bn_divmod_u32(&x, (uint32_t)(2 * (k + 1)));
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return v;
}
