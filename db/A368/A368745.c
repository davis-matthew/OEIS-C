/*
 * A368745  Triangular array read by rows: T(n, k) is the number of n X 2
 *          Young tableaux with k vertical walls.
 * https://oeis.org/A368745
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = C(n,k) C(2n,n)/(n+1-k) (exact)
 * Range:     u8 n <= 16, u16 n <= 38, u32 n <= 109, u64 n <= 334,
 *            u128 n <= 1146, big any n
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

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;
    bn x = {0}, y = {0};
    binom(&x, n, k); binom(&y, 2 * n, n);
    bn_mul(&x, &x, &y);
    bn_divmod_u32(&x, (uint32_t)(n + 1 - k));
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return v;
}
