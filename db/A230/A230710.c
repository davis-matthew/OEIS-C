/*
 * A230710  Values of x such that x^2 + y^2 = 5^n with x and y coprime and 0 <
 *          x < y.
 * https://oeis.org/A230710
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   (2+i)^n = u + vi (Gaussian integers, primitive); a(n) = min(|u|, |v|) (exact)
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 28, u64 n <= 55, u128 n <= 112,
 *            big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

typedef struct { bn m; int neg; } sbn;

static void s_lin(sbn *r, const sbn *x, uint32_t cx, const sbn *y, int ysign)   /* r = cx x + ysign y */
{
    bn t = {0}, u = {0};
    bn_copy(&t, &x->m); bn_mul_u32(&t, cx);
    int tn = x->neg, yn = y->neg ^ (ysign < 0);
    if (tn == yn) { bn_add(&u, &t, &y->m); r->neg = tn; }
    else if (bn_cmp(&t, &y->m) >= 0) { bn_sub(&u, &t, &y->m); r->neg = tn; }
    else { bn_sub(&u, &y->m, &t); r->neg = yn; }
    bn_copy(&r->m, &u);
    if (bn_is_zero(&r->m)) r->neg = 0;
    bn_free(&t); bn_free(&u);
}

seq_t a(idx_t n)
{
    sbn u = {{0}, 0}, v = {{0}, 0}, nu = {{0}, 0}, nv = {{0}, 0};
    bn_set_u64(&u.m, 1); bn_set_u64(&v.m, 0);
    for (uint64_t i = 0; i < (uint64_t)n; i++) {        /* (u + vi)(2 + i) = (2u - v) + (u + 2v) i */
        s_lin(&nu, &u, 2, &v, -1);
        s_lin(&nv, &v, 2, &u, +1);
        bn_copy(&u.m, &nu.m); u.neg = nu.neg;
        bn_copy(&v.m, &nv.m); v.neg = nv.neg;
    }
    seq_t r = bn_to_seq(bn_cmp(&u.m, &v.m) < 0 ? &u.m : &v.m);
    bn_free(&u.m); bn_free(&v.m); bn_free(&nu.m); bn_free(&nv.m);
    return r;
}
