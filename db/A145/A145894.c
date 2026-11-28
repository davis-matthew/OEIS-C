/*
 * A145894  Triangle read by rows: T(n,k) is the number of permutations p of
 *          {1,2,...,n} such that j and p(j) are of the same parity for k
 *          values of j (0<=k<=n).
 * https://oeis.org/A145894
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(2m,2k) = (m! C(m,k))^2; T(2m+1,2k+1) = ((m+1)! C(m,k))^2/(k+1); else 0 (exact)
 * Range:     u8 n <= 22, u16 n <= 47, u32 n <= 108, u64 n <= 258,
 *            u128 n <= 642, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-25)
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
    if ((n ^ k) & 1) return 0;
    uint64_t m = n / 2, kk = k / 2;
    bn x = {0};
    binom(&x, m, kk);
    for (uint64_t i = 2; i <= ((n & 1) ? m + 1 : m); i++) bn_mul_u64(&x, i);
    bn_mul(&x, &x, &x);
    if (n & 1) bn_divmod_u32(&x, (uint32_t)(kk + 1));
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
