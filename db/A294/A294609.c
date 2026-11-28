/*
 * A294609  Square array A(n,k), n >= 0, k >= 0, read by antidiagonals, where
 *          column k is the expansion of Product_{j>=1} 1/(1-j*x^j)^(j^(k*j))
 *          in powers of x.
 * https://oeis.org/A294609
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(0,k) = 1, A(n,k) = (1/n) Sum_{j=1..n} (Sum_{d|j} d^(kd+1+j/d)) A(n-j,k); antidiagonal s
 *            lists A(i, s-i), i = 0..s (exact columns, cached)
 * Range:     u8 n <= 17, u16 n <= 24, u32 n <= 39, u64 n <= 60, u128 n <= 111,
 *            big any n
 * Validated: full, pass, 1431 terms through n = 1430 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static bn **col = NULL;
static uint64_t ncol = 0, L = 0;

static void build_col(uint64_t k, bn *c)
{
    bn *w = (bn *)calloc(L + 1, sizeof(bn));
    bn t = {0};
    for (uint64_t j = 1; j <= L; j++) {                     /* w[j] = Sum_{d|j} d^(kd+1+j/d) */
        bn_set_u64(&w[j], 0);
        for (uint64_t d = 1; d <= j; d++) if (j % d == 0) { bn_pow_u64(&t, d, k * d + 1 + j / d); bn_add(&w[j], &w[j], &t); }
    }
    bn_set_u64(&c[0], 1);
    for (uint64_t n = 1; n <= L; n++) {
        bn_set_u64(&c[n], 0);
        for (uint64_t j = 1; j <= n; j++) { bn_mul(&t, &w[j], &c[n - j]); bn_add(&c[n], &c[n], &t); }
        bn_divmod_u32(&c[n], (uint32_t)n);
    }
    for (uint64_t j = 0; j <= L; j++) bn_free(&w[j]);
    free(w); bn_free(&t);
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    uint64_t i = N - s * (s + 1) / 2, k = s - i;
    if (s > L) {
        for (uint64_t q = 0; q < ncol; q++) if (col[q]) { for (uint64_t r = 0; r <= L; r++) bn_free(&col[q][r]); free(col[q]); col[q] = NULL; }
        L = s < 2 * L ? 2 * L : (s < 32 ? 32 : s);
    }
    if (k >= ncol) {
        uint64_t nc = ncol ? 2 * ncol : 32;
        while (nc <= k) nc *= 2;
        col = (bn **)realloc(col, nc * sizeof(bn *));
        for (uint64_t q = ncol; q < nc; q++) col[q] = NULL;
        ncol = nc;
    }
    if (!col[k]) { col[k] = (bn *)calloc(L + 1, sizeof(bn)); build_col(k, col[k]); }
    return bn_to_seq(&col[k][i]);
}
