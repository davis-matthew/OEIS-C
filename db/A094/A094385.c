/*
 * A094385  Triangle read by rows: T(n, k) = binomial(2*n,
 *          k-1)*binomial(2*n-k-1, n-k)/n for n, k >= 1, and T(n, 0) = 0^n.
 * https://oeis.org/A094385
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = C(2n,k-1) C(2n-k-1,n-k)/n for n, k >= 1; T(n,0) = 0^n (exact)
 * Range:     u8 n <= 23, u16 n <= 48, u32 n <= 125, u64 n <= 361,
 *            u128 n <= 1195, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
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
    uint64_t c = N - r * (r + 1) / 2;
    if (r == 0) return 1;
    if (c == 0) return 0;
    bn x = {0}, y = {0};
    binom(&x, 2 * r, c - 1);
    if (2 * r < c + 1) bn_set_u64(&y, 0); else binom(&y, 2 * r - c - 1, r - c);
    bn_mul(&x, &x, &y);
    bn_divmod_u32(&x, (uint32_t)r);
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return v;
}
