/*
 * A048999  Triangle giving coefficients of (n+1)!*B_n(x), where B_n(x) is a
 *          Bernoulli polynomial, ordered by falling powers of x.
 * https://oeis.org/A048999
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy, nice, tabl
 * Formula:   row n: (n+1)! C(n,i) B_i for i = 0..n (falling powers of x), B_1 = -1/2,
 *            B_m = -1/(m+1) Sum_{j<m} C(m+1,j) B_j (exact rationals)
 * Range:     i8 n <= 10, i16 n <= 27, i32 n <= 66, i64 n <= 162,
 *            i128 n <= 419, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

static br *B = NULL;       /* B[0..nb-1] */
static uint64_t nb = 0;

static void need(uint64_t m)
{
    if (m < nb) return;
    uint64_t nn = nb ? nb : 16;
    while (nn <= m) nn *= 2;
    B = (br *)realloc(B, nn * sizeof(br));
    for (uint64_t i = nb; i < nn; i++) { br z = {{0}, {0}, 0}; B[i] = z; }
    br t = {{0}, {0}, 0}, s = {{0}, {0}, 0};
    for (uint64_t q = nb; q < nn; q++) {
        if (q == 0) { br_set_i64(&B[0], 1, 1); continue; }
        br_set_i64(&s, 0, 1);
        bn c = {0};                                /* C(q+1, j) */
        bn_set_u64(&c, 1);
        for (uint64_t j = 0; j < q; j++) {
            br_copy(&t, &B[j]);
            bn_mul(&t.num, &t.num, &c);
            br_norm(&t);
            br_add(&s, &s, &t);
            bn_mul_u64(&c, q + 1 - j);
            bn_divmod_u32(&c, (uint32_t)(j + 1));
        }
        bn_free(&c);
        br_copy(&B[q], &s);
        br_mul_i64(&B[q], -1, q + 1);
    }
    br_free(&t); br_free(&s);
    nb = nn;
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t i = N - n * (n + 1) / 2;
    need(n);
    br v = {{0}, {0}, 0};
    br_copy(&v, &B[i]);
    bn f = {0};
    bn_set_u64(&f, 1);
    for (uint64_t j = 2; j <= n + 1; j++) bn_mul_u64(&f, j);        /* (n+1)! */
    for (uint64_t j = 0; j < i; j++) { bn_mul_u64(&f, n - j); }       /* * n!/(n-i)! */
    for (uint64_t j = 2; j <= i; j++) bn_divmod_u32(&f, (uint32_t)j);/* / i!: exact, j! divides (n+1)! */
    bn_mul(&v.num, &v.num, &f);
    br_norm(&v);
    seq_t r = br_num_seq(&v);                     /* the denominator is 1 */
    br_free(&v); bn_free(&f);
    return r;
}
