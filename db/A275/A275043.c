/*
 * A275043  Number A(n,k) of set partitions of [k*n] such that within each
 *          block the numbers of elements from all residue classes modulo k
 *          are equal for k>0, A(n,0)=1; square array A(n,k), n>=0, k>=0, read
 *          by antidiagonals.
 * https://oeis.org/A275043
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,0) = A(0,k) = 1; A(n,k) = (1/n) Sum_{j<n} C(n,j)^k (n-j) A(j,k); antidiagonal d lists
 *            n = 0..d with k = d-n (exact)
 * Range:     u8 n <= 30, u16 n <= 40, u32 n <= 70, u64 n <= 110,
 *            u128 n <= 161, big any n
 * Validated: full, pass, 1891 terms through n = 1890 (2026-11-25)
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
    uint64_t nn = k, kk = n - k;
    if (nn == 0 || kk == 0) return 1;
    bn *A = (bn *)calloc(nn + 1, sizeof(bn));
    bn t = {0}, b = {0}, p = {0};
    bn_set_u64(&A[0], 1);
    for (uint64_t m = 1; m <= nn; m++) {
        bn_set_u64(&A[m], 0);
        for (uint64_t j = 0; j < m; j++) {
            binom(&b, m, j);
            bn_set_u64(&p, 1);
            for (uint64_t e = 0; e < kk; e++) bn_mul(&p, &p, &b);
            bn_mul(&t, &p, &A[j]); bn_mul_u64(&t, m - j);
            bn_add(&A[m], &A[m], &t);
        }
        bn_divmod_u32(&A[m], (uint32_t)m);
    }
    seq_t v = bn_to_seq(&A[nn]);
    for (uint64_t m = 0; m <= nn; m++) bn_free(&A[m]);
    free(A); bn_free(&t); bn_free(&b); bn_free(&p);
    return v;
}
