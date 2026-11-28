/*
 * A336574  Square array T(n,k), n >= 0, k >= 0, read by antidiagonals, where
 *          T(n,k) = Sum_{j=0..n} 2^j * binomial(n,j) *
 *          binomial(k*n+j+1,n)/(k*n+j+1).
 * https://oeis.org/A336574
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (1/(kn+1)) Sum_{j=0..n} 2^(n-j) C(kn+1, j) C((k+1)n-j, n-j); antidiagonal s lists
 *            T(n, s-n) (exact)
 * Range:     u8 n <= 18, u16 n <= 40, u32 n <= 85, u64 n <= 202,
 *            u128 n <= 518, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-26)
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
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    uint64_t n = N - s * (s + 1) / 2, k = s - n;
    bn tot = {0}, t = {0}, u = {0};
    bn_set_u64(&tot, 0);
    for (uint64_t j = 0; j <= n; j++) {
        binom(&t, k * n + 1, j); binom(&u, (k + 1) * n - j, n - j);
        bn_mul(&t, &t, &u); bn_shl(&t, (int)(n - j));
        bn_add(&tot, &tot, &t);
    }
    bn_divmod_u32(&tot, (uint32_t)(k * n + 1));
    seq_t v = bn_to_seq(&tot);
    bn_free(&tot); bn_free(&t); bn_free(&u);
    return v;
}
