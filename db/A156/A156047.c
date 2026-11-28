/*
 * A156047  Triangle read by rows: T(n, k) = (n+1)!*(1/k + 1/(n-k+1)).
 * https://oeis.org/A156047
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = (n+1) (n+1)!/(k (n-k+1)), rows n >= 1, k = 1..n (exact)
 * Range:     u8 n <= 10, u16 n <= 28, u32 n <= 66, u64 n <= 190,
 *            u128 n <= 561, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-25)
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
    bn x = {0}, d = {0}, q = {0};
    bn_set_u64(&x, n + 1);
    for (uint64_t i = 2; i <= n + 1; i++) bn_mul_u64(&x, i);
    bn_set_u64(&d, k); bn_mul_u64(&d, n - k + 1);
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&d); bn_free(&q);
    return v;
}
