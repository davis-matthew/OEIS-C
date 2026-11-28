/*
 * A271879  Triangle T(n,t) by rows: The number of rooted forests with n
 *          3-colored nodes and t rooted trees.
 * https://oeis.org/A271879
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   g(1) = 3, g(n) = (1/(n-1)) Sum_{j<n} (Sum_{d|j} d g(d)) g(n-j) (3-coloured rooted trees);
 *            T(n,t) = [x^n y^t] Prod_i (1 - y x^i)^(-g(i)); rows n >= 1, t = 1..n (exact)
 * Range:     u8 n <= 10, u16 n <= 28, u32 n <= 78, u64 n <= 276,
 *            u128 n <= 990, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* the whole table up to row R is built once (exact multi-limb values) */
static bn *F = NULL;            /* F[n*(R+1)+t] */
static uint64_t R = 0;

static void build(uint64_t NR)
{
    bn *g = (bn *)calloc(NR + 1, sizeof(bn)), *S = (bn *)calloc(NR + 1, sizeof(bn));
    bn t = {0}, c = {0}, u = {0};
    bn_set_u64(&g[0], 0); bn_set_u64(&g[1], 3); bn_set_u64(&S[1], 3);
    for (uint64_t n = 2; n <= NR; n++) {
        bn_set_u64(&g[n], 0);
        for (uint64_t j = 1; j < n; j++) { bn_mul(&t, &S[j], &g[n - j]); bn_add(&g[n], &g[n], &t); }
        bn_divmod_u32(&g[n], (uint32_t)(n - 1));
        bn_set_u64(&S[n], 0);
        for (uint64_t d = 1; d <= n; d++) if (n % d == 0) { bn_copy(&t, &g[d]); bn_mul_u64(&t, d); bn_add(&S[n], &S[n], &t); }
    }
    if (F) { for (uint64_t i = 0; i < (R + 1) * (R + 1); i++) bn_free(&F[i]); free(F); }
    F = (bn *)calloc((NR + 1) * (NR + 1), sizeof(bn));
    for (uint64_t i = 0; i < (NR + 1) * (NR + 1); i++) bn_set_u64(&F[i], 0);
    bn_set_u64(&F[0], 1);
    bn *G = (bn *)calloc((NR + 1) * (NR + 1), sizeof(bn));
    for (uint64_t i = 1; i <= NR; i++) {                  /* multiply by (1 - y x^i)^(-g(i)) */
        for (uint64_t q = 0; q < (NR + 1) * (NR + 1); q++) bn_copy(&G[q], &F[q]);
        bn_set_u64(&c, 1);                                /* c = C(g(i)+j-1, j) */
        for (uint64_t j = 1; i * j <= NR; j++) {
            bn_copy(&u, &g[i]); bn_add_u64(&u, j - 1);
            bn_mul(&c, &c, &u); bn_divmod_u32(&c, (uint32_t)j);
            for (uint64_t n = i * j; n <= NR; n++)
                for (uint64_t tt = j; tt <= n; tt++) {
                    bn_mul(&t, &c, &F[(n - i * j) * (NR + 1) + tt - j]);
                    bn_add(&G[n * (NR + 1) + tt], &G[n * (NR + 1) + tt], &t);
                }
        }
        for (uint64_t q = 0; q < (NR + 1) * (NR + 1); q++) bn_copy(&F[q], &G[q]);
    }
    for (uint64_t q = 0; q < (NR + 1) * (NR + 1); q++) bn_free(&G[q]);
    free(G);
    for (uint64_t n = 0; n <= NR; n++) { bn_free(&g[n]); bn_free(&S[n]); }
    free(g); free(S); bn_free(&t); bn_free(&c); bn_free(&u);
    R = NR;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t t = N - n * (n - 1) / 2;
    if (n > R) build(n < 2 * R ? 2 * R : (n < 16 ? 16 : n));
    return bn_to_seq(&F[n * (R + 1) + t]);
}
