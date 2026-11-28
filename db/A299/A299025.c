/*
 * A299025  a(n) = the fractional part of 1 / A003592(n) read backwards.
 * https://oeis.org/A299025
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   m = n-th 5-smooth-free number 2^i 5^j (A003592), L = max(i,j): the L decimal digits of
 *            10^L/m (with leading zeros) read backwards, as a number (exact)
 * Range:     u8 n <= 4, u16 n <= 12, u32 n <= 29, u64 n <= 101, u128 n <= 356,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"

/* A003592 in increasing order by merging exponent pairs (logs, exact when
   within 1e-9; distinct pairs never tie) */
static uint32_t *I = NULL, *J = NULL;
static uint64_t cnt = 0, cap = 0, p2 = 0, p5 = 0;

static int less(uint32_t i1, uint32_t j1, uint32_t i2, uint32_t j2)
{
    double d = (double)i1 * log(2.0) + j1 * log(5.0) - ((double)i2 * log(2.0) + j2 * log(5.0));
    if (d < -1e-9) return 1;
    if (d > 1e-9) return 0;
    bn x = {0}, y = {0}, t = {0};
    bn_pow_u64(&x, 2, i1); bn_pow_u64(&t, 5, j1); bn_mul(&x, &x, &t);
    bn_pow_u64(&y, 2, i2); bn_pow_u64(&t, 5, j2); bn_mul(&y, &y, &t);
    int r = bn_cmp(&x, &y) < 0;
    bn_free(&x); bn_free(&y); bn_free(&t);
    return r;
}

seq_t a(idx_t n)
{
    if (!cnt) { cap = 1024; I = (uint32_t *)malloc(cap * 4); J = (uint32_t *)malloc(cap * 4); I[0] = J[0] = 0; cnt = 1; }
    while (cnt < (uint64_t)n) {
        if (cnt == cap) { cap *= 2; I = (uint32_t *)realloc(I, cap * 4); J = (uint32_t *)realloc(J, cap * 4); }
        uint32_t ai = I[p2] + 1, aj = J[p2], bi = I[p5], bj = J[p5] + 1;
        if (less(ai, aj, bi, bj)) { I[cnt] = ai; J[cnt] = aj; p2++; }
        else if (less(bi, bj, ai, aj)) { I[cnt] = bi; J[cnt] = bj; p5++; }
        else { I[cnt] = ai; J[cnt] = aj; p2++; p5++; }
        cnt++;
    }
    uint32_t i = I[n - 1], j = J[n - 1], L = i > j ? i : j;
    if (L == 0) return 0;                                 /* 1/1: empty fraction */
    bn q = {0}, r = {0};
    bn_pow_u64(&q, 2, L - i); bn_pow_u64(&r, 5, L - j); bn_mul(&q, &q, &r);   /* 10^L / m */
    unsigned char *d;
    int len = bn_decimal(&q, &d);                         /* least significant first */
    bn_set_u64(&r, 0);
    for (uint32_t t = 0; t < L; t++) {                    /* reversed L-digit string: digit t first */
        bn_mul_u32(&r, 10);
        bn_add_u64(&r, (int)t < len ? d[t] : 0);
    }
    free(d);
    seq_t v = bn_to_seq(&r);
    bn_free(&q); bn_free(&r);
    return v;
}
