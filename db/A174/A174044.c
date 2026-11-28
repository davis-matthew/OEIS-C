/*
 * A174044  Triangle T(n, k, q) = Sum_{j=0..10} q^j * floor(
 *          binomial(n+1,k)*binomial(n-1,k-1)/(2^j*(n+1)) ) for q = 2, read by
 *          rows.
 * https://oeis.org/A174044
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy, less
 * Formula:   T(n,k) = Sum_{j=0..10} 2^j floor(Q/2^j), Q = floor(C(n+1,k) C(n-1,k-1)/(n+1)); rows n >= 1 (exact)
 * Range:     u8 n <= 17, u16 n <= 59, u32 n <= 180, u64 n <= 646,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-25)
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
    bn x = {0}, y = {0}, s = {0};
    binom(&x, n + 1, k); binom(&y, n - 1, k - 1);
    bn_mul(&x, &x, &y);
    bn_divmod_u32(&x, (uint32_t)(n + 1));
    bn_set_u64(&s, 0);
    for (int j = 0; j <= 10; j++) {
        bn_copy(&y, &x); bn_shr(&y, j); bn_shl(&y, j);
        bn_add(&s, &s, &y);
    }
    seq_t v = bn_to_seq(&s);
    bn_free(&x); bn_free(&y); bn_free(&s);
    return v;
}
