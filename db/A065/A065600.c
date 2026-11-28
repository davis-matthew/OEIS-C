/*
 * A065600  Triangle T(n,k) giving number of Dyck paths of length 2n with
 *          exactly k hills (0 <= k <= n).
 * https://oeis.org/A065600
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy, nice
 * Formula:   T(n,k) = (1/(n+1)) Sum_{i=0..n-k} (-1)^i (k+i+1) C(k+i,i) C(2n-k-i,n) (exact)
 * Range:     u8 n <= 35, u16 n <= 77, u32 n <= 230, u64 n <= 702,
 *            u128 n <= 2484, big any n
 * Validated: full, pass, 20301 terms through n = 20300 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void binom(bn *x, uint64_t m, uint64_t k)     /* C(m, k), exact */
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
    bn pos = {0}, neg = {0}, t = {0}, b = {0};
    bn_set_u64(&pos, 0); bn_set_u64(&neg, 0);
    for (uint64_t i = 0; i <= r - k; i++) {
        binom(&t, k + i, i);
        binom(&b, 2 * r - k - i, r);
        bn_mul(&t, &t, &b);
        bn_mul_u64(&t, k + i + 1);
        if (i & 1) bn_add(&neg, &neg, &t); else bn_add(&pos, &pos, &t);
    }
    bn_sub(&pos, &pos, &neg);                     /* the sum is (n+1) T >= 0 */
    bn_set_u64(&b, r + 1);
    bn_divmod(&t, NULL, &pos, &b);
    seq_t v = bn_to_seq(&t);
    bn_free(&pos); bn_free(&neg); bn_free(&t); bn_free(&b);
    return v;
}
