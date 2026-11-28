/*
 * A135333  Triangle read by rows: T(n,k) is the number of Dyck paths of
 *          semilength n having k DUDU's starting at level 1.
 * https://oeis.org/A135333
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   rows n = 0, 1: 1; row n >= 2, k = 0..n-2: T(n,k) = [k=0] Catalan(n-1) +
 *            Sum_{j=k..n-2} (-1)^(j-k) (j+3) C(j,k) C(2n-j-2,n) / (n+1) (exact)
 * Range:     u8 n <= 16, u16 n <= 56, u32 n <= 172, u64 n <= 631,
 *            u128 n <= 2347, big any n
 * Validated: full, pass, 11177 terms through n = 11176 (2026-11-25)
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
    uint64_t N = (uint64_t)idx;
    if (N <= 1) return 1;
    uint64_t n = 2, cum = 2;
    while (cum + n - 1 <= N) { cum += n - 1; n++; }
    uint64_t k = N - cum;
    bn pos = {0}, neg = {0}, t = {0}, u = {0};
    bn_set_u64(&pos, 0); bn_set_u64(&neg, 0);
    for (uint64_t j = k; j + 2 <= n; j++) {
        binom(&t, j, k); binom(&u, 2 * n - j - 2, n);
        bn_mul(&t, &t, &u); bn_mul_u64(&t, j + 3);
        if ((j - k) & 1) bn_add(&neg, &neg, &t); else bn_add(&pos, &pos, &t);
    }
    bn_sub(&pos, &pos, &neg);
    bn_divmod_u32(&pos, (uint32_t)(n + 1));
    if (k == 0) { binom(&t, 2 * n - 2, n - 1); bn_divmod_u32(&t, (uint32_t)n); bn_add(&pos, &pos, &t); }
    seq_t v = bn_to_seq(&pos);
    bn_free(&pos); bn_free(&neg); bn_free(&t); bn_free(&u);
    return v;
}
