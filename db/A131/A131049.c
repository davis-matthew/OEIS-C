/*
 * A131049  Triangle read by rows: (1/4) * (A007318^3 - A007318^(-1)) as
 *          infinite lower triangular matrices.
 * https://oeis.org/A131049
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(n,k) (3^(n-k) - (-1)^(n-k))/4, rows n >= 1, k = 0..n-1 (exact)
 * Range:     u8 n <= 16, u16 n <= 47, u32 n <= 173, u64 n <= 601,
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
    uint64_t k = N - n * (n - 1) / 2 - 1;          /* row n >= 1 holds k = 0..n-1 */
    bn x = {0}, p = {0};
    bn_pow_u64(&p, 3, n - k);
    if ((n - k) & 1) bn_add_u64(&p, 1); else bn_sub_u64(&p, 1);
    bn_shr(&p, 2);
    binom(&x, n, k);
    bn_mul(&x, &x, &p);
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&p);
    return v;
}
