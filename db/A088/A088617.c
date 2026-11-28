/*
 * A088617  Triangle read by rows: T(n,k) = C(n+k,n)*C(n,k)/(k+1), for n >= 0,
 *          k = 0..n.
 * https://oeis.org/A088617
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = C(n+k,n) C(n,k)/(k+1); rows n >= 0, k = 0..n (exact)
 * Range:     u8 n <= 23, u16 n <= 59, u32 n <= 146, u64 n <= 482,
 *            u128 n <= 1629, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-25)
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
    binom(&x, n + k, n); binom(&y, n, k);
    bn_mul(&x, &x, &y);
    bn_divmod_u32(&x, (uint32_t)(k + 1));
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return v;
}
