/*
 * A234950  Borel's triangle read by rows: T(n,k) = Sum_{s=k..n}
 *          binomial(s,k)*C(n,s), where C(n,s) is an entry in Catalan's
 *          triangle A009766.
 * https://oeis.org/A234950
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 2 C(2n+1,n) (n-k+1) C(n+1,k)/((k+n+1)(k+n+2)) (exact)
 * Range:     u8 n <= 15, u16 n <= 37, u32 n <= 108, u64 n <= 333,
 *            u128 n <= 1146, big any n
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
    bn x = {0}, y = {0}, d = {0}, q = {0};
    binom(&x, 2 * n + 1, n); binom(&y, n + 1, k);
    bn_mul(&x, &x, &y); bn_mul_u64(&x, 2 * (n - k + 1));
    bn_set_u64(&d, (k + n + 1) * (k + n + 2));
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&y); bn_free(&d); bn_free(&q);
    return v;
}
