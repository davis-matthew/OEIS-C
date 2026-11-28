/*
 * A134434  Triangle read by rows: T(n,k) is the number of permutations of
 *          {1,2,...,n} having k even entries that are followed by a smaller
 *          entry (n>=0, k>=0).
 * https://oeis.org/A134434
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(2m,k) = (m! C(m,k))^2; T(2m+1,k) = ((m+1)! C(m,k))^2/(k+1); row n has
 *            k = 0..floor(n/2) (exact)
 * Range:     u8 n <= 12, u16 n <= 25, u32 n <= 57, u64 n <= 134,
 *            u128 n <= 329, big any n
 * Validated: full, pass, 10201 terms through n = 10200 (2026-11-25)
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
    uint64_t N = (uint64_t)idx, r = 0, cum = 0;
    while (cum + r / 2 + 1 <= N) { cum += r / 2 + 1; r++; }
    uint64_t k = N - cum, m = r / 2;
    bn x = {0};
    binom(&x, m, k);
    for (uint64_t i = 2; i <= (r & 1 ? m + 1 : m); i++) bn_mul_u64(&x, i);
    bn_mul(&x, &x, &x);
    if (r & 1) bn_divmod_u32(&x, (uint32_t)(k + 1));
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
