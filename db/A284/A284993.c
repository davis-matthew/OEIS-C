/*
 * A284993  Square array A(n,k), n>=0, k>=0, read by antidiagonals, where
 *          column k is the expansion of Product_{j>=1} 1/(1+x^j)^(j^k) in
 *          powers of x.
 * https://oeis.org/A284993
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   column k: Prod_{j>=1} (1 + x^j)^(-j^k) = Prod_j Sum_t (-1)^t C(j^k+t-1, t) x^(jt);
 *            antidiagonal s lists A(i, s-i), i = 0..s (exact columns, cached)
 * Range:     i8 n <= 38, i16 n <= 71, i32 n <= 141, i64 n <= 284,
 *            i128 n <= 542, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

typedef struct { bn m; int neg; } sbn;

static void sacc(sbn *r, const bn *x, int neg)        /* r += (-1)^neg x */
{
    bn t = {0};
    if (bn_is_zero(x)) return;
    if (bn_is_zero(&r->m)) { bn_copy(&r->m, x); r->neg = neg; }
    else if (r->neg == neg) bn_add(&r->m, &r->m, x);
    else if (bn_cmp(&r->m, x) >= 0) bn_sub(&r->m, &r->m, x);
    else { bn_sub(&t, x, &r->m); bn_copy(&r->m, &t); r->neg = neg; }
    if (bn_is_zero(&r->m)) r->neg = 0;
    bn_free(&t);
}

static sbn **col = NULL;        /* col[k][0..L] */
static uint64_t ncol = 0, L = 0;

static void build_col(uint64_t k, sbn *c)
{
    for (uint64_t i = 0; i <= L; i++) { bn_set_u64(&c[i].m, 0); c[i].neg = 0; }
    bn_set_u64(&c[0].m, 1);
    sbn *nx = (sbn *)calloc(L + 1, sizeof(sbn));
    bn E = {0}, b = {0}, u = {0}, t = {0};
    for (uint64_t j = 1; j <= L; j++) {
        bn_pow_u64(&E, j, k);                              /* exponent j^k */
        for (uint64_t i = 0; i <= L; i++) { bn_copy(&nx[i].m, &c[i].m); nx[i].neg = c[i].neg; }
        bn_set_u64(&b, 1);                                 /* b = C(E+t-1, t) */
        for (uint64_t tt = 1; j * tt <= L; tt++) {
            bn_copy(&u, &E); bn_add_u64(&u, tt - 1);
            bn_mul(&b, &b, &u); bn_divmod_u32(&b, (uint32_t)tt);
            for (uint64_t i = j * tt; i <= L; i++) {
                const sbn *src = &c[i - j * tt];
                if (bn_is_zero(&src->m)) continue;
                bn_mul(&t, &b, &src->m);
                sacc(&nx[i], &t, src->neg ^ (int)(tt & 1));
            }
        }
        for (uint64_t i = 0; i <= L; i++) { bn_copy(&c[i].m, &nx[i].m); c[i].neg = nx[i].neg; }
    }
    for (uint64_t i = 0; i <= L; i++) bn_free(&nx[i].m);
    free(nx); bn_free(&E); bn_free(&b); bn_free(&u); bn_free(&t);
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    uint64_t i = N - s * (s + 1) / 2, k = s - i;
    if (s > L) {                                          /* rebuild all columns for a larger L */
        for (uint64_t q = 0; q < ncol; q++) if (col[q]) { for (uint64_t r = 0; r <= L; r++) bn_free(&col[q][r].m); free(col[q]); col[q] = NULL; }
        L = s < 2 * L ? 2 * L : (s < 32 ? 32 : s);
    }
    if (k >= ncol) {
        uint64_t nc = ncol ? 2 * ncol : 32;
        while (nc <= k) nc *= 2;
        col = (sbn **)realloc(col, nc * sizeof(sbn *));
        for (uint64_t q = ncol; q < nc; q++) col[q] = NULL;
        ncol = nc;
    }
    if (!col[k]) { col[k] = (sbn *)calloc(L + 1, sizeof(sbn)); build_col(k, col[k]); }
    seq_t v = bn_to_seq(&col[k][i].m);
    return col[k][i].neg ? (seq_t)0 - v : v;
}
