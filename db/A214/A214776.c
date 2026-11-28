/*
 * A214776  Number A(n,k) of standard Young tableaux of shape [n*k,n]; square
 *          array A(n,k), n>=0, k>=0, read by antidiagonals.
 * https://oeis.org/A214776
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(0,k) = 1; A(n,0) = 0 (n >= 2), A(1,0) = 0; for n, k >= 1:
 *            A(n,k) = (k+1) C((k+1)n-1, n-1) - C((k+1)n, n-1); antidiagonal d lists n = 0..d, k = d-n
 * Range:     u8 n <= 24, u16 n <= 50, u32 n <= 114, u64 n <= 290,
 *            u128 n <= 766, big any n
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
    uint64_t nn = k, kk = n - k;                   /* a[nn, d - nn] in the antidiagonal d = n */
    if (nn == 0) return 1;
    if (kk == 0) return 0;
    bn x = {0}, y = {0};
    binom(&x, (kk + 1) * nn - 1, nn - 1); bn_mul_u64(&x, kk + 1);
    binom(&y, (kk + 1) * nn, nn - 1);
    bn_sub(&x, &x, &y);
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return v;
}
