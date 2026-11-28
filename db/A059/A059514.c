/*
 * A059514  For a rational number p/q let f(p/q) = p*q divided by (the sum of
 *          digits of p and of q) minus 1; a(n) is obtained by iterating f,
 *          starting at n/1, until an integer is reached, or if no integer is
 *          ever reached then a(n) = 0.
 * https://oeis.org/A059514
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   iterate x = p/q -> p q / (digsum(p) + digsum(q) - 1) (lowest terms) from n;
 *            a(n) = the first integer reached, 0 if the orbit cycles first (exact)
 * Range:     u8 n <= 14, u16 n <= 30, u32 n <= 262, u64 n <= 1318,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

static uint64_t digsum(const bn *x)
{
    unsigned char *d;
    int k = bn_decimal(x, &d);
    uint64_t s = 0;
    for (int i = 0; i < k; i++) s += d[i];
    free(d);
    return s;
}

static void f(br *x)
{
    uint64_t s = digsum(&x->num) + digsum(&x->den) - 1;
    bn_mul(&x->num, &x->num, &x->den);
    bn_set_u64(&x->den, s);
    br_norm(x);
}

static int same(const br *x, const br *y)
{
    return bn_cmp(&x->num, &y->num) == 0 && bn_cmp(&x->den, &y->den) == 0;
}

/* Floyd: the hare checks every value it passes for an integer; a meeting of
   tortoise and hare before any integer means the orbit cycles: 0 */
seq_t a(idx_t n)
{
    br t = {{0}, {0}, 0}, h = {{0}, {0}, 0};
    br_set_i64(&t, (int64_t)n, 1);
    br_copy(&h, &t);
    seq_t res = 0;
    for (;;) {
        f(&h); if (bn_cmp_u64(&h.den, 1) == 0) { res = br_num_seq(&h); break; }
        f(&h); if (bn_cmp_u64(&h.den, 1) == 0) { res = br_num_seq(&h); break; }
        f(&t);
        if (same(&t, &h)) { res = 0; break; }
    }
    br_free(&t); br_free(&h);
    return res;
}
