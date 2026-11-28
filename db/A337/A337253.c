/*
 * A337253  a(2n) = b(a(n)^2), a(2n+1) = b(a(n) + a(n - 1)) where b(k) =
 *          abs(k)*(-1)^k; a(0) = 0, a(1) = 1.
 * https://oeis.org/A337253
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(0) = 0, a(1) = 1; a(2n) = b(a(n)^2), a(2n+1) = b(a(n) + a(n-1)), b(k) = |k| (-1)^k (exact)
 * Range:     i8 n <= 55, i16 n <= 111, i32 n <= 223, i64 n <= 447,
 *            i128 n <= 895, big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

typedef struct { bn m; int neg; } sbn;
static sbn *A = NULL;
static uint64_t cnt = 0, cap = 0;

static void bfix(sbn *x)                          /* x = |x| (-1)^|x| */
{
    x->neg = bn_is_odd(&x->m) ? 1 : 0;
    if (bn_is_zero(&x->m)) x->neg = 0;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (!A) { cap = 1024; A = (sbn *)calloc(cap, sizeof(sbn)); bn_set_u64(&A[0].m, 0); bn_set_u64(&A[1].m, 1); A[1].neg = 0; cnt = 2; }
    while (cnt <= N) {
        if (cnt == cap) { A = (sbn *)realloc(A, 2 * cap * sizeof(sbn)); for (uint64_t i = cap; i < 2 * cap; i++) { sbn z = {{0}, 0}; A[i] = z; } cap *= 2; }
        uint64_t m = cnt, h = m / 2;
        sbn *r = &A[m];
        if (m % 2 == 0) bn_mul(&r->m, &A[h].m, &A[h].m);
        else {                                     /* |a(h) + a(h-1)| */
            const sbn *x = &A[h], *y = &A[h - 1];
            if (x->neg == y->neg) bn_add(&r->m, &x->m, &y->m);
            else if (bn_cmp(&x->m, &y->m) >= 0) bn_sub(&r->m, &x->m, &y->m);
            else bn_sub(&r->m, &y->m, &x->m);
        }
        bfix(r);
        cnt++;
    }
    seq_t v = bn_to_seq(&A[N].m);
    return A[N].neg ? (seq_t)0 - v : v;
}
