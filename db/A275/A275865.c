/*
 * A275865  Floor(r*a(n-1)) - floor(r*a(n-2)), where r = 3/2, a(0) = 1, a(1) =
 *          1.
 * https://oeis.org/A275865
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(0) = a(1) = 1, a(n) = floor(3 a(n-1)/2) - floor(3 a(n-2)/2) (signed; exact)
 * Range:     i8 n <= 27, i16 n <= 54, i32 n <= 109, i64 n <= 217,
 *            i128 n <= 437, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

typedef struct { bn m; int neg; } sbn;

/* floor(3x/2) of a signed value */
static void f32(sbn *r, const sbn *x)
{
    bn_copy(&r->m, &x->m); bn_mul_u32(&r->m, 3);
    r->neg = x->neg;
    if (r->neg && bn_is_odd(&r->m)) bn_add_u64(&r->m, 1);      /* toward -infinity */
    bn_shr(&r->m, 1);
    if (bn_is_zero(&r->m)) r->neg = 0;
}

static void ssub(sbn *r, const sbn *x, const sbn *y)        /* r = x - y */
{
    bn t = {0};
    int yn = !y->neg;
    if (bn_is_zero(&y->m)) yn = 0;
    if (x->neg == yn) { bn_add(&t, &x->m, &y->m); r->neg = x->neg; }
    else if (bn_cmp(&x->m, &y->m) >= 0) { bn_sub(&t, &x->m, &y->m); r->neg = x->neg; }
    else { bn_sub(&t, &y->m, &x->m); r->neg = yn; }
    bn_copy(&r->m, &t);
    if (bn_is_zero(&r->m)) r->neg = 0;
    bn_free(&t);
}

seq_t a(idx_t n)
{
    static sbn x, y;                       /* a(at-1), a(at) */
    static uint64_t at = 0;
    if (!at || (uint64_t)n < at) { bn_set_u64(&x.m, 1); x.neg = 0; bn_set_u64(&y.m, 1); y.neg = 0; at = 1; }
    if (n == 0) return 1;
    while (at < (uint64_t)n) {
        sbn p = {{0}, 0}, q = {{0}, 0}, z = {{0}, 0};
        f32(&p, &y); f32(&q, &x);
        ssub(&z, &p, &q);
        bn_copy(&x.m, &y.m); x.neg = y.neg;
        bn_copy(&y.m, &z.m); y.neg = z.neg;
        bn_free(&p.m); bn_free(&q.m); bn_free(&z.m);
        at++;
    }
    seq_t v = bn_to_seq(&y.m);
    return y.neg ? (seq_t)0 - v : v;
}
