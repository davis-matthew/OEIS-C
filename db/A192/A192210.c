/*
 * A192210  a(n) = sum of unsigned coefficients in (1+x+x^2-x^3)^n.
 * https://oeis.org/A192210
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum of |coefficients| of (1 + x + x^2 - x^3)^n (exact signed coefficients)
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 22, u64 n <= 44, u128 n <= 90,
 *            big any n
 * Validated: full, pass, 301 terms through n = 300 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* coefficients kept as magnitude + sign; the power is built incrementally */
typedef struct { bn m; int neg; } sbn;

static void s_addto(sbn *r, const sbn *x, int sub)       /* r += (-1)^sub x */
{
    int xn = x->neg ^ sub;
    bn t = {0};
    if (r->neg == xn) bn_add(&r->m, &r->m, &x->m);
    else if (bn_cmp(&r->m, &x->m) >= 0) bn_sub(&r->m, &r->m, &x->m);
    else { bn_sub(&t, &x->m, &r->m); bn_copy(&r->m, &t); r->neg = xn; }
    if (bn_is_zero(&r->m)) r->neg = 0;
    bn_free(&t);
}

seq_t a(idx_t n)
{
    static sbn *P = NULL;
    static uint64_t deg = 0, at = 0;
    if (!P || (uint64_t)n < at) {
        free(P);
        P = (sbn *)calloc(1, sizeof(sbn));
        bn_set_u64(&P[0].m, 1); P[0].neg = 0; deg = 0; at = 0;
    }
    while (at < (uint64_t)n) {
        sbn *Q = (sbn *)calloc(deg + 4, sizeof(sbn));
        for (uint64_t i = 0; i < deg + 4; i++) bn_set_u64(&Q[i].m, 0);
        for (uint64_t i = 0; i <= deg; i++) {
            s_addto(&Q[i], &P[i], 0);
            s_addto(&Q[i + 1], &P[i], 0);
            s_addto(&Q[i + 2], &P[i], 0);
            s_addto(&Q[i + 3], &P[i], 1);
        }
        for (uint64_t i = 0; i <= deg; i++) bn_free(&P[i].m);
        free(P);
        P = Q; deg += 3; at++;
    }
    bn s = {0};
    bn_set_u64(&s, 0);
    for (uint64_t i = 0; i <= deg; i++) bn_add(&s, &s, &P[i].m);
    seq_t v = bn_to_seq(&s);
    bn_free(&s);
    return v;
}
