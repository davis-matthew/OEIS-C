/* bigrat: exact signed rationals over bignum.h, always in lowest terms with a
 * positive denominator (zero is 0/1).
 * Shared helper of the OEIS-C database (db/utils). */
#ifndef OEISC_UTILS_BIGRAT_H
#define OEISC_UTILS_BIGRAT_H
#include <stdint.h>
#include <stdlib.h>
#include "bignum.h"

typedef struct { bn num, den; int neg; } br;   /* (-1)^neg * num / den */

static void br_free(br *x) { bn_free(&x->num); bn_free(&x->den); x->neg = 0; }
static void br_norm(br *x)
{
    bn g = {0}, q = {0};
    if (bn_is_zero(&x->num)) { bn_set_u64(&x->den, 1); x->neg = 0; return; }
    bn_gcd(&g, &x->num, &x->den);
    if (bn_cmp_u64(&g, 1) != 0) {
        bn_divmod(&q, NULL, &x->num, &g); bn_copy(&x->num, &q);
        bn_divmod(&q, NULL, &x->den, &g); bn_copy(&x->den, &q);
    }
    bn_free(&g); bn_free(&q);
}
/* x = s * p / q (q > 0) */
static void br_set_i64(br *x, int64_t p, uint64_t q)
{
    x->neg = p < 0;
    bn_set_u64(&x->num, p < 0 ? (uint64_t)0 - (uint64_t)p : (uint64_t)p);
    bn_set_u64(&x->den, q);
    br_norm(x);
}
static void br_copy(br *x, const br *y)
{
    if (x == y) return;
    bn_copy(&x->num, &y->num); bn_copy(&x->den, &y->den); x->neg = y->neg;
}
/* signed bn add: (an, a) + (bn, b) -> (rn, r); any aliasing */
static void brs_add(bn *r, int *rn, const bn *a, int an, const bn *b, int bnn)
{
    if (an == bnn) { bn_add(r, a, b); *rn = an; }
    else if (bn_cmp(a, b) >= 0) { bn_sub(r, a, b); *rn = an; }
    else { bn_sub(r, b, a); *rn = bnn; }
    if (bn_is_zero(r)) *rn = 0;
}
/* x = y + z (any aliasing) */
static void br_add(br *x, const br *y, const br *z)
{
    bn t1 = {0}, t2 = {0}, d = {0};
    int s;
    bn_mul(&t1, &y->num, &z->den);
    bn_mul(&t2, &z->num, &y->den);
    bn_mul(&d, &y->den, &z->den);
    brs_add(&x->num, &s, &t1, y->neg, &t2, z->neg);
    x->neg = s;
    bn_copy(&x->den, &d);
    br_norm(x);
    bn_free(&t1); bn_free(&t2); bn_free(&d);
}
static void br_neg(br *x) { if (!bn_is_zero(&x->num)) x->neg = !x->neg; }
/* x = y - z */
static void br_sub(br *x, const br *y, const br *z)
{
    br t = {{0}, {0}, 0};
    br_copy(&t, z);
    br_neg(&t);
    br_add(x, y, &t);
    br_free(&t);
}
/* x = y * z */
static void br_mul(br *x, const br *y, const br *z)
{
    int s = y->neg ^ z->neg;
    bn_mul(&x->num, &y->num, &z->num);
    bn_mul(&x->den, &y->den, &z->den);
    x->neg = s;
    br_norm(x);
}
/* x *= p / q (q > 0) */
static void br_mul_i64(br *x, int64_t p, uint64_t q)
{
    if (p < 0) { br_neg(x); p = -p; }
    bn_mul_u64(&x->num, (uint64_t)p);
    bn_mul_u64(&x->den, q);
    br_norm(x);
}
/* signed numerator / denominator folded into seq_t (exact in the big build) */
static seq_t br_num_seq(const br *x)
{
    seq_t v = bn_to_seq(&x->num);
    return x->neg ? (seq_t)0 - v : v;
}
static seq_t br_den_seq(const br *x) { return bn_to_seq(&x->den); }

#endif
