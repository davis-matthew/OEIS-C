/*
 * A351385  Triangle read by rows: T(n,k) = Sum_{j=k..n} binomial(n + j,
 *          n)*binomial(n, j)/(j + 1).
 * https://oeis.org/A351385
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} C(n+j,n) C(n,j)/(j+1) = (1/(n+1)) Sum_{j=k..n} C(n+j,n) C(n+1,j+1) (exact)
 * Range:     u8 n <= 14, u16 n <= 44, u32 n <= 135, u64 n <= 434,
 *            u128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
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
    uint64_t k = N - n * (n + 1) / 2;
    bn s = {0}, t = {0}, u = {0};
    bn_set_u64(&s, 0);
    for (uint64_t j = k; j <= n; j++) { binom(&t, n + j, n); binom(&u, n + 1, j + 1); bn_mul(&t, &t, &u); bn_add(&s, &s, &t); }
    bn_divmod_u32(&s, (uint32_t)(n + 1));
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t); bn_free(&u);
    return v;
}
