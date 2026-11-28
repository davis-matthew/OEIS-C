/*
 * A102892  Triangle read by rows: T(n,k) is the number of noncrossing trees
 *          with n edges in which the number of edges from the root to the
 *          first branch point is k.
 * https://oeis.org/A102892
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(0,0) = 1; T(n,0) = 5 C(3n-1,n-2)/(3n-1); T(n,n) = 2^(n-1); for 0 < k < n,
 *            T(n,k) = 2^(k-1) C(3m+1,m)/(m+1) - 2^k C(3m-2,m-1)/m with m = n-k (exact)
 * Range:     u8 n <= 20, u16 n <= 44, u32 n <= 119, u64 n <= 377,
 *            u128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-25)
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
    bn x = {0}, y = {0};
    seq_t v;
    if (n == 0) return 1;
    if (k == n) { bn_pow_u64(&x, 2, n - 1); v = bn_to_seq(&x); bn_free(&x); return v; }
    if (k == 0) {
        if (n < 2) return 0;
        binom(&x, 3 * n - 1, n - 2);
        bn_mul_u32(&x, 5);
        bn_divmod_u32(&x, (uint32_t)(3 * n - 1));
    } else {
        uint64_t m = n - k;
        binom(&x, 3 * m + 1, m); bn_divmod_u32(&x, (uint32_t)(m + 1)); bn_shl(&x, (int)(k - 1));
        binom(&y, 3 * m - 2, m - 1); bn_divmod_u32(&y, (uint32_t)m); bn_shl(&y, (int)k);
        bn_sub(&x, &x, &y);
    }
    v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return v;
}
