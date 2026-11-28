/*
 * A329058  2-parking triangle T(r, i, 2) read by rows: T(r, i, k) = (r +
 *          1)^(i-1)*binomial(k*(r + 1) + r - i - 1, r - i) with k = 2 and 0
 *          <= i <= r.
 * https://oeis.org/A329058
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,i) = (r+1)^(i-1) C(2(r+1)+r-i-1, r-i), 0 <= i <= r (exact)
 * Range:     u8 n <= 11, u16 n <= 29, u32 n <= 62, u64 n <= 164,
 *            u128 n <= 427, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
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

/* T(r,i) = (r+1)^(i-1) C(k(r+1)+r-i-1, r-i), k = 2; the i = 0 entry carries 1/(r+1) (exact) */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, r = 0;
    while ((r + 1) * (r + 2) / 2 <= N) r++;
    uint64_t i = N - r * (r + 1) / 2;
    bn x = {0};
    binom(&x, 2 * (r + 1) + r - i - 1, r - i);
    if (i == 0) bn_divmod_u32(&x, (uint32_t)(r + 1));
    else for (uint64_t e = 1; e < i; e++) bn_mul_u64(&x, r + 1);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
