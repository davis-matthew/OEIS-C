/*
 * A215292  T(n,k)=Number of permutations of 0..floor((n*k-1)/2) on even
 *          squares of an nXk array such that each row and column of even
 *          squares is increasing.
 * https://oeis.org/A215292
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A060854(f1,f3) A060854(f2,f4) C(f1 f3 + f2 f4, f1 f3), f1 = floor((k+1)/2),
 *            f2 = floor(k/2), f3 = floor((n+1)/2), f4 = floor(n/2); A060854 by the hook formula (exact)
 * Range:     u8 n <= 24, u16 n <= 48, u32 n <= 71, u64 n <= 126,
 *            u128 n <= 218, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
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

/* T(m,n) = 0! 1! ... (n-1)! (mn)! / (m! (m+1)! ... (m+n-1)!), with T(0, .) = T(., 0) = 1 */
static void rect(bn *x, uint64_t m, uint64_t n)
{
    bn d = {0}, q = {0};
    bn_set_u64(x, 1); bn_set_u64(&d, 1);
    for (uint64_t i = 2; i <= m * n; i++) bn_mul_u64(x, i);
    for (uint64_t j = 0; j < n; j++) for (uint64_t i = 2; i <= j; i++) bn_mul_u64(x, i);
    for (uint64_t j = 0; j < n; j++) for (uint64_t i = 2; i <= m + j; i++) bn_mul_u64(&d, i);
    bn_divmod(&q, NULL, x, &d);
    bn_copy(x, &q);
    bn_free(&d); bn_free(&q);
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, d = 2, cum = 1;
    while (cum < N) { d++; cum = (d - 1) * d / 2; }
    uint64_t off = N - (d - 2) * (d - 1) / 2, row = off, col = d - off;
    uint64_t f1 = (col + 1) / 2, f2 = col / 2, f3 = (row + 1) / 2, f4 = row / 2;
    bn x = {0}, y = {0}, z = {0};
    rect(&x, f1, f3); rect(&y, f2, f4);
    binom(&z, f1 * f3 + f2 * f4, f1 * f3);
    bn_mul(&x, &x, &y); bn_mul(&x, &x, &z);
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y); bn_free(&z);
    return v;
}
