/*
 * A157108  Triangle, read by rows, T(n, k) = binomial(n*binomial(n, k), k).
 * https://oeis.org/A157108
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n C(n,k), k) (exact)
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 40, u64 n <= 71, u128 n <= 129,
 *            big any n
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
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    bn M = {0}, x = {0}, t = {0};
    binom(&M, n, k);
    bn_mul_u64(&M, n);                                  /* top m = n C(n,k) */
    bn_set_u64(&x, 1);
    for (uint64_t i = 1; i <= k; i++) {                 /* x = C(m, i) after step i */
        bn_copy(&t, &M);
        bn_sub_u64(&t, k - i);                          /* m - k + i */
        bn_mul(&x, &x, &t);
        bn_divmod_u32(&x, (uint32_t)i);
    }
    if (k > 0 && bn_cmp_u64(&M, k) < 0) bn_set_u64(&x, 0);
    seq_t v = bn_to_seq(&x);
    bn_free(&M); bn_free(&x); bn_free(&t);
    return v;
}
