/*
 * A245049  Number A(n,k) of hybrid k-ary trees with n internal nodes; square
 *          array A(n,k), n>=0, k>=1, read by antidiagonals.
 * https://oeis.org/A245049
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = Sum_{i=0..n} C((k-1)n+i, i) C((k-1)n+i+1, n-i) / ((k-1)n+1); antidiagonal d lists
 *            n = 0..d with k = 1+d-n (exact)
 * Range:     u8 n <= 24, u16 n <= 49, u32 n <= 99, u64 n <= 244,
 *            u128 n <= 619, big any n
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
    uint64_t nn = k, kk = 1 + n - nn, b = (kk - 1) * nn;
    bn s = {0}, t = {0}, u = {0};
    bn_set_u64(&s, 0);
    for (uint64_t i = 0; i <= nn; i++) {
        binom(&t, b + i, i); binom(&u, b + i + 1, nn - i);
        bn_mul(&t, &t, &u); bn_add(&s, &s, &t);
    }
    bn_divmod_u32(&s, (uint32_t)(b + 1));
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t); bn_free(&u);
    return v;
}
