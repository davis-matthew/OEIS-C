/*
 * A126445  Triangle, read by rows, where T(n,k) = C(C(n+2,3) - C(k+2,3), n-k)
 *          for n >= k >= 0.
 * https://oeis.org/A126445
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = C(C(n+2,3) - C(k+2,3), n-k), n >= k >= 0 (exact)
 * Range:     u8 n <= 9, u16 n <= 14, u32 n <= 27, u64 n <= 65, u128 n <= 170,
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
    uint64_t k = N - n * (n + 1) / 2;
    uint64_t top = (n + 2) * (n + 1) * n / 6 - (k + 2) * (k + 1) * k / 6;
    bn x = {0};
    binom(&x, top, n - k);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
