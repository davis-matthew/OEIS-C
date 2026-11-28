/*
 * A173332  a(n) = a(n-2) + a(n-3) - floor(a(n-4)/2) - floor(a(n-6)/2).
 * https://oeis.org/A173332
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy
 * Formula:   f(0) = f(1) = 1, f(m) = f(m-2) + f(m-3) - floor(f(m-4)/2) - floor(f(m-6)/2),
 *            f(negative) = 0; values are signed (exact, floor toward -infinity)
 * Range:     i8 n <= 52, i16 n <= 132, i32 n <= 254, i64 n <= 493,
 *            i128 n <= 975, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

typedef struct { bn m; int neg; } sbn;     /* (-1)^neg * m, zero has neg = 0 */

static void s_add(sbn *r, const sbn *x, const sbn *y, int ysub)   /* r = x + (-1)^ysub y */
{
    int yn = y->neg ^ ysub;
    bn t = {0};
    if (x->neg == yn) { bn_add(&t, &x->m, &y->m); r->neg = x->neg; }
    else if (bn_cmp(&x->m, &y->m) >= 0) { bn_sub(&t, &x->m, &y->m); r->neg = x->neg; }
    else { bn_sub(&t, &y->m, &x->m); r->neg = yn; }
    bn_copy(&r->m, &t);
    if (bn_is_zero(&r->m)) r->neg = 0;
    bn_free(&t);
}

static void s_halffloor(sbn *r, const sbn *x)                     /* r = floor(x/2) */
{
    bn_copy(&r->m, &x->m);
    r->neg = x->neg;
    if (x->neg && bn_is_odd(&r->m)) bn_add_u64(&r->m, 1);           /* -ceil(|x|/2) */
    bn_shr(&r->m, 1);
    if (bn_is_zero(&r->m)) r->neg = 0;
}

seq_t a(idx_t n)
{
    static sbn w[7];                       /* f(at-6..at) */
    static uint64_t at = 0;
    static int started = 0;
    if (!started || (uint64_t)n < at) {
        for (int i = 0; i < 7; i++) { bn_set_u64(&w[i].m, 0); w[i].neg = 0; }
        bn_set_u64(&w[6].m, 1);            /* f(0) */
        at = 0; started = 1;
    }
    while (at < (uint64_t)n) {
        sbn s = {{0}, 0}, h = {{0}, 0};
        if (at + 1 == 1) { bn_set_u64(&s.m, 1); s.neg = 0; }
        else {
            s_add(&s, &w[5], &w[4], 0);
            s_halffloor(&h, &w[3]); s_add(&s, &s, &h, 1);
            s_halffloor(&h, &w[1]); s_add(&s, &s, &h, 1);
        }
        for (int i = 0; i < 6; i++) { bn_copy(&w[i].m, &w[i + 1].m); w[i].neg = w[i + 1].neg; }
        bn_copy(&w[6].m, &s.m); w[6].neg = s.neg;
        bn_free(&s.m); bn_free(&h.m);
        at++;
    }
    seq_t v = bn_to_seq(&w[6].m);
    return w[6].neg ? (seq_t)0 - v : v;
}
