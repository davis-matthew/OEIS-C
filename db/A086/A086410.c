/*
 * A086410  Smallest prime factor of 3-smooth numbers, with a(1)=1.
 * https://oeis.org/A086410
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice
 * Formula:   a(1) = 1; a(n) = 2 if the n-th 3-smooth number is even, else 3
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"

/* 3-smooth numbers 2^i 3^j are merged in increasing order (Dijkstra) as
   exponent pairs; comparisons use logs, and the exact multi-limb values when
   two logs are within 1e-9 (distinct pairs never tie). */
static uint32_t *I = NULL, *J = NULL;
static uint64_t cnt = 0, cap = 0, p2 = 0, p3 = 0;

static int less(uint32_t i1, uint32_t j1, uint32_t i2, uint32_t j2)   /* 2^i1 3^j1 < 2^i2 3^j2 */
{
    double d = (double)i1 * log(2.0) + j1 * log(3.0) - ((double)i2 * log(2.0) + j2 * log(3.0));
    if (d < -1e-9) return 1;
    if (d > 1e-9) return 0;
    bn x = {0}, y = {0}, t = {0};
    bn_pow_u64(&x, 2, i1); bn_pow_u64(&t, 3, j1); bn_mul(&x, &x, &t);
    bn_pow_u64(&y, 2, i2); bn_pow_u64(&t, 3, j2); bn_mul(&y, &y, &t);
    int r = bn_cmp(&x, &y) < 0;
    bn_free(&x); bn_free(&y); bn_free(&t);
    return r;
}

seq_t a(idx_t n)
{
    if (!cnt) { cap = 1024; I = (uint32_t *)malloc(cap * 4); J = (uint32_t *)malloc(cap * 4); I[0] = J[0] = 0; cnt = 1; }
    while (cnt < (uint64_t)n) {
        if (cnt == cap) { cap *= 2; I = (uint32_t *)realloc(I, cap * 4); J = (uint32_t *)realloc(J, cap * 4); }
        uint32_t ai = I[p2] + 1, aj = J[p2], bi = I[p3], bj = J[p3] + 1;
        if (less(ai, aj, bi, bj)) { I[cnt] = ai; J[cnt] = aj; p2++; }
        else if (less(bi, bj, ai, aj)) { I[cnt] = bi; J[cnt] = bj; p3++; }
        else { I[cnt] = ai; J[cnt] = aj; p2++; p3++; }
        cnt++;
    }
    if (n == 1) return 1;
    return (seq_t)(I[n - 1] ? 2 : 3);
}
