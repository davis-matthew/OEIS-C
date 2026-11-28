/*
 * A209424  Triangle defined by g.f.: A(x,y) = exp( Sum_{n>=1} x^n/n *
 *          Sum_{k=0..n} binomial(n, k)^n * y^k ), as read by rows.
 * https://oeis.org/A209424
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(0,0) = 1, a(r,c) = (1/r) Sum_{m=1..r} Sum_{l=0..c} a(r-m,c-l) C(m,l)^m (exact)
 * Range:     u8 n <= 11, u16 n <= 22, u32 n <= 30, u64 n <= 57, u128 n <= 95,
 *            big any n
 * Validated: full, pass, 496 terms through n = 495 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* rows are computed once, as exact multi-limb values (the division by r is
   exact), and kept */
static bn **T = NULL;
static uint64_t rows = 0;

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
    bn t = {0}, b = {0}, s = {0};
    while (rows <= n) {
        uint64_t r = rows;
        T = (bn **)realloc(T, (r + 1) * sizeof(bn *));
        T[r] = (bn *)calloc(r + 1, sizeof(bn));
        if (r == 0) bn_set_u64(&T[0][0], 1);
        else
            for (uint64_t c = 0; c <= r; c++) {
                bn_set_u64(&s, 0);
                for (uint64_t m = 1; m <= r; m++)
                    for (uint64_t l = 0; l <= c && l <= m; l++) {
                        if (c - l > r - m) continue;           /* a(i,j) = 0 for j > i */
                        binom(&b, m, l);
                        bn_pow_u64(&t, 1, 0);
                        for (uint64_t e = 0; e < m; e++) bn_mul(&t, &t, &b);
                        bn_mul(&t, &t, &T[r - m][c - l]);
                        bn_add(&s, &s, &t);
                    }
                bn_divmod_u32(&s, (uint32_t)r);
                bn_copy(&T[r][c], &s);
            }
        rows++;
    }
    seq_t v = bn_to_seq(&T[n][k]);
    bn_free(&t); bn_free(&b); bn_free(&s);
    return v;
}
